// Copyright 2021 The Tint Authors
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "compile.h"
#include "socket.h"

#include <stdio.h>
#include <fstream>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

namespace {

#define DEBUG(msg, ...) printf(msg "\n", ##__VA_ARGS__)

void ShowUsage() {
  printf("   tint-remote-compile [flags] [address] [file]\n");
}

constexpr uint32_t kProtocolVersion = 1;

enum SourceLanguage {
  MSL,
};

struct Stream {
  Socket* const socket;
  std::string error;

  Stream operator<<(uint32_t v) const {
    if (error.empty()) {
      socket->Write(&v, sizeof(v));
    }
    return *this;
  }
  Stream operator>>(uint32_t& v) const {
    if (error.empty()) {
      socket->Read(&v, sizeof(v));
    }
    return *this;
  }

  Stream operator<<(const std::string& v) const {
    if (error.empty()) {
      uint32_t count = static_cast<uint32_t>(v.size());
      *this << count;
      if (count) {
        socket->Write(v.data(), count);
      }
    }
    return *this;
  }
  Stream operator>>(std::string& v) const {
    if (error.empty()) {
      uint32_t count = 0;
      *this >> count;
      if (count) {
        std::vector<char> buf(count);
        socket->Read(buf.data(), count);
        v = std::string(buf.data(), buf.size());
      } else {
        v.clear();
      }
    }
    return *this;
  }

  template <typename T>
  std::enable_if_t<std::is_enum<T>::value, Stream> operator<<(T e) const {
    return *this << static_cast<uint32_t>(e);
  }
  template <typename T>
  std::enable_if_t<std::is_enum<T>::value, Stream> operator>>(T& e) const {
    uint32_t v;
    *this >> v;
    e = static_cast<T>(v);
    return *this;
  }
};

struct Message {
  enum class Type {
    ConnectionRequest,
    ConnectionResponse,
    CompileRequest,
    CompileResponse,
  };

  Message(Type ty) : type(ty) {}

  Type const type;
};

struct ConnectionResponse : Message {  // Server -> Client
  ConnectionResponse() : Message(Type::ConnectionResponse) {}

  template <typename T>
  void Serialize(T&& f) {
    f(error);
  }

  std::string error;
};

struct ConnectionRequest : Message {  // Client -> Server
  using Response = ConnectionResponse;

  ConnectionRequest(uint32_t proto_ver = kProtocolVersion)
      : Message(Type::ConnectionRequest), protocol_version(proto_ver) {}

  template <typename T>
  void Serialize(T&& f) {
    f(protocol_version);
  }

  uint32_t protocol_version;
};

struct CompileResponse : Message {  //  Server -> Client
  CompileResponse() : Message(Type::CompileResponse) {}

  template <typename T>
  void Serialize(T&& f) {
    f(error);
  }

  std::string error;
};

struct CompileRequest : Message {  // Client -> Server
  using Response = CompileResponse;

  CompileRequest() : Message(Type::CompileRequest) {}
  CompileRequest(SourceLanguage lang, std::string src)
      : Message(Type::CompileRequest), language(lang), source(src) {}

  template <typename T>
  void Serialize(T&& f) {
    f(language);
    f(source);
  }

  SourceLanguage language;
  std::string source;
};

template <typename MESSAGE>
std::enable_if_t<std::is_base_of<Message, MESSAGE>::value, Stream>& operator<<(
    Stream& s,
    const MESSAGE& m) {
  s << m.type;
  const_cast<MESSAGE&>(m).Serialize([&s](const auto& value) { s << value; });
  return s;
}

template <typename MESSAGE>
std::enable_if_t<std::is_base_of<Message, MESSAGE>::value, Stream>& operator>>(
    Stream& s,
    MESSAGE& m) {
  Message::Type ty;
  s >> ty;
  if (ty == m.type) {
    m.Serialize([&s](auto& value) { s >> value; });
  } else {
    std::stringstream ss;
    ss << "expected message type " << static_cast<int>(m.type) << ", got "
       << static_cast<int>(ty);
    s.error = ss.str();
  }
  return s;
}

template <typename REQUEST, typename RESPONSE = typename REQUEST::Response>
RESPONSE Send(Stream& s, const REQUEST& req) {
  s << req;
  if (s.error.empty()) {
    RESPONSE resp;
    s >> resp;
    if (s.error.empty()) {
      return resp;
    }
  }
  return {};
}

}  // namespace

bool RunServer(std::string port);
bool RunClient(std::string address, std::string port, std::string file);

int main(int argc, char* argv[]) {
  bool run_server = false;
  std::string port = "19000";

  std::vector<std::string> args;
  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];
    if (arg == "-s" || arg == "--server") {
      run_server = true;
      continue;
    }
    if (arg == "-p" || arg == "--port") {
      if (i < argc - 1) {
        i++;
        port = argv[i];
      } else {
        printf("expected port number");
        exit(1);
      }
      continue;
    }
    args.emplace_back(arg);
  }

  bool success = false;

  if (run_server) {
    success = RunServer(port);
  } else {
    if (args.size() == 2) {
      success = RunClient(args[0], port, args[1]);
    } else {
      ShowUsage();
    }
  }

  if (!success) {
    exit(1);
  }

  return 0;
}

bool RunServer(std::string port) {
  auto server_socket = Socket::Listen("", port.c_str());
  if (!server_socket) {
    printf("Failed to listen on port %s\n", port.c_str());
    return false;
  }
  printf("Listening on port %s...\n", port.c_str());
  while (auto conn = server_socket->Accept()) {
    DEBUG("Client connected...");
    Stream stream{conn.get()};

    {
      ConnectionRequest req;
      stream >> req;
      if (!stream.error.empty()) {
        printf("%s\n", stream.error.c_str());
        continue;
      }
      ConnectionResponse resp;
      if (req.protocol_version != kProtocolVersion) {
        DEBUG("Protocol version mismatch");
        resp.error = "Protocol version mismatch";
        stream << resp;
        continue;
      }
      stream << resp;
    }
    DEBUG("Connection established");
    {
      CompileRequest req;
      stream >> req;
      if (!stream.error.empty()) {
        printf("%s\n", stream.error.c_str());
        continue;
      }
#ifdef TINT_ENABLE_MSL_COMPILATION_USING_METAL_API
      if (req.language == SourceLanguage::MSL) {
        auto result = CompileMslUsingMetalAPI(req.source);
        CompileResponse resp;
        if (!result.success) {
          resp.error = result.output;
        }
        stream << resp;
        continue;
      }
#endif
      CompileResponse resp;
      resp.error = "server cannot compile this type of shader";
      stream << resp;
    }
  }
  return true;
}

bool RunClient(std::string address, std::string port, std::string file) {
  // Read the file
  std::ifstream input(file, std::ios::binary);
  if (!input) {
    printf("Couldn't open '%s'\n", file.c_str());
    return false;
  }
  std::string source((std::istreambuf_iterator<char>(input)),
                     std::istreambuf_iterator<char>());

  constexpr const int timeout_ms = 10000;
  DEBUG("Connecting to %s:%s...", address.c_str(), port.c_str());
  auto conn = Socket::Connect(address.c_str(), port.c_str(), timeout_ms);
  if (!conn) {
    printf("Connection failed\n");
    return false;
  }

  Stream stream{conn.get()};

  DEBUG("Sending connection request...");
  auto conn_resp = Send(stream, ConnectionRequest{kProtocolVersion});
  if (!stream.error.empty()) {
    printf("%s\n", stream.error.c_str());
    return false;
  }
  if (!conn_resp.error.empty()) {
    printf("%s\n", conn_resp.error.c_str());
    return false;
  }
  DEBUG("Connection established. Requesting compile...");
  auto comp_resp = Send(stream, CompileRequest{SourceLanguage::MSL, source});
  if (!stream.error.empty()) {
    printf("%s\n", stream.error.c_str());
    return false;
  }
  if (!comp_resp.error.empty()) {
    printf("%s\n", comp_resp.error.c_str());
    return false;
  }
  DEBUG("Compilation successful");
  return true;
}

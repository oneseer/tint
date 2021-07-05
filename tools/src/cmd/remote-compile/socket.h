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

#ifndef SOCKET_H
#define SOCKET_H

#include <atomic>
#include <memory>

class Socket {
 public:
  // Connect() connects to the given TCP address and port.
  // If timeoutMillis is non-zero and no connection was made before
  // timeoutMillis milliseconds, then nullptr is returned.
  static std::shared_ptr<Socket> Connect(const char* address,
                                         const char* port,
                                         uint32_t timeoutMillis);

  // Listen() starts listening for connections on the given TCP address and
  // port. Call Accept() on the returned Socket to block and wait for a
  // connection.
  static std::shared_ptr<Socket> Listen(const char* address, const char* port);

  // Read() attempts to read at most n bytes into buffer, returning the number
  // of bytes read.
  // read() will block until the stream is closed or at least one byte is read.
  virtual size_t Read(void* buffer, size_t n) = 0;

  // Write() writes n bytes from buffer into the stream.
  // Returns true on success, or false if there was an error or the stream was
  // closed.
  virtual bool Write(const void* buffer, size_t n) = 0;

  // IsOpen() returns true if the stream has not been closed.
  virtual bool IsOpen() = 0;

  // Close() closes the stream.
  virtual void Close() = 0;

  virtual std::shared_ptr<Socket> Accept() = 0;
};

#endif  // SOCKET_H
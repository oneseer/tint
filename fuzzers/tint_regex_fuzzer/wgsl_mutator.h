#include <vector>
#include <string>
#include <utility>
#include <random>

std::vector<std::pair<int,int>> wgsl_regex(std::string, std::string);
int fuzz_enclosed_regions(uint8_t* s_init, size_t Size, std::vector<std::string>delimiters, std::mt19937);
std::vector<std::string> fuzz_identifiers(uint8_t* s_init, size_t Size);
std::vector<std::string> fuzz_literals(uint8_t* s_init, size_t Size);
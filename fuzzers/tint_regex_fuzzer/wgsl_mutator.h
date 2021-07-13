#include <vector>
#include <string>
#include <utility>
#include <random>

std::vector<std::pair<int,int>> wgsl_regex(std::string delims, std::string s_init);
size_t fuzz_enclosed_regions(uint8_t* s_init, size_t Size, std::vector<std::string>delimiters, std::mt19937);
size_t fuzz_identifiers(uint8_t* s_init, size_t Size, std::mt19937 generator);
size_t fuzz_literals(uint8_t* s_init, size_t Size, std::mt19937 generator);

#ifndef HEADER_H
#define HEADER_H

#include <string>
#include <cstdint>
#include <iomanip>
#include <sstream>

void sha256(const std::string& input, uint32_t state[8]);
std::string sha256_hex(const std::string& input);
uint16_t sha256_to16(const std::string& input);
uint16_t sha256_trun32(const std::string& input);

#endif
#ifndef HEADER_H
#define HEADER_H

#include <string>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <random>
#include <vector>

void sha256(const std::string& input, uint32_t state[8]);
std::string sha256_hex(const std::string& input);
uint16_t sha256_to16(const std::string& input);
uint32_t sha256_trun32(const std::string& input);

uint32_t trunc(const std::string& mess, int bits);
std::string whole_hash(const std::string& mess, int bits);
static void log_line(std::ostream* log, long long n, const std::string& mess, int bits, const char* note);
std::string modify(const std::string& base, std::mt19937_64& range);
std::string random_mess(const std::string& pib, std::mt19937_64& range);
long long preim_seq(const std::string& base, int bits, int max_log, std::ostream* log);
long long preim_rand(const std::string& base, int bits, std::mt19937_64& range, int max_log, std::ostream* log) ;
long long bday_seq(const std::string& base, int bits, int max_log, std::ostream* log);
long long bday_rand(const std::string& base, int bits, std::mt19937_64& range, int max_log, std::ostream* log);

double mean(const std::vector<long long>& v);
double variance(const std::vector<long long>& v);
double interval(const std::vector<long long>& v);

#endif
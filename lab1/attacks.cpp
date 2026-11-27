#include "Header.h"
#include <unordered_map>

uint32_t trunc(const std::string& mess, int bits) {
    uint32_t state[8];
    sha256(mess, state);
    if (bits >= 32) return state[7];
    return state[7] & ((1u << bits) - 1);
}

std::string whole_hash(const std::string& mess, int bits) {
    std::string full = sha256_hex(mess);
    size_t split = full.size() - bits / 4;
    return full.substr(0, split) + "[" + full.substr(split) + "]";
}

static void log_line(std::ostream* log, long long n, const std::string& mess, int bits, const char* note) {
    if (!log) return;
    *log << n << "    " << mess << "    " << whole_hash(mess, bits) << note << "\n";
}

std::string random_mess(const std::string& pib, std::mt19937_64& range) {
    static const std::string letters = "abcdefghijklmnopqrstuvwxyz";
    std::string s = pib + " ";
    for (int i = 0; i < 8; i++) s += letters[range() % letters.size()];
    return s;
}

std::string modify(const std::string& base, std::mt19937_64& range) {
    static const std::string alph = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*";
    std::string s = base;
    int mods = int(range() % 8) + 1;
    for (int i = 0; i < mods; i++) {
        char c = alph[range() % alph.size()];
        if (s.empty() || range() % 2 == 0) {
            size_t pos = range() % (s.size() + 1);
            s.insert(s.begin() + pos, c);
        } else {
            s[range() % s.size()] = c;
        }
    }
    return s;
}

long long preim_seq(const std::string& base, int bits, int max_log, std::ostream* log) {
    uint32_t target = trunc(base, bits);
    for (long long n = 1; ; n++) {
        std::string mess = base + std::to_string(n);
        bool found = (trunc(mess, bits) == target);
        if (n <= max_log || found) log_line(log, n, mess, bits, found ? "  => identical" : "");
        if (found) return n;
    }
}

long long preim_rand(const std::string& base, int bits, std::mt19937_64& range, int max_log, std::ostream* log) {
    uint32_t target = trunc(base, bits);
    long long n = 0;
    while (true) {
        std::string mess = modify(base, range);
        if (mess == base) continue;
        n++;
        bool found = (trunc(mess, bits) == target);
        if (n <= max_log || found) log_line(log, n, mess, bits, found ? "  => identical" : "");
        if (found) return n;
    }
}

long long bday_seq(const std::string& base, int bits, int max_log, std::ostream* log) {
    std::unordered_map<uint32_t, long long> seen;
    for (long long n = 1; ; n++) {
        std::string mess = base + std::to_string(n);
        uint32_t t = trunc(mess, bits);
        std::unordered_map<uint32_t, long long>::iterator it = seen.find(t);
        if (it == seen.end()) {
            if (n <= max_log) log_line(log, n, mess, bits, "");
            seen[t] = n;
        } else {
            long long first = it->second;
            if (first > max_log) log_line(log, first, base + std::to_string(first), bits, "  => collision");
            log_line(log, n, mess, bits, "  => collision");
            return n;
        }
    }
}

long long bday_rand(const std::string& base, int bits, std::mt19937_64& range, int max_log, std::ostream* log) {
    std::unordered_map<uint32_t, long long> seen_num;
    std::unordered_map<uint32_t, std::string> seen_mess;
    long long n = 0;
    while (true) {
        std::string mess = modify(base, range);
        uint32_t t = trunc(mess, bits);
        std::unordered_map<uint32_t, std::string>::iterator it = seen_mess.find(t);
        if (it != seen_mess.end() && it->second == mess) continue;
        n++;
        if (it == seen_mess.end()) {
            if (n <= max_log) log_line(log, n, mess, bits, "");
            seen_mess[t] = mess;
            seen_num[t] = n;
        } else {
            long long first = seen_num[t];
            if (first > max_log) log_line(log, first, it->second, bits, "  => collision");
            log_line(log, n, mess, bits, "  => collision");
            return n;
        }
    }
}
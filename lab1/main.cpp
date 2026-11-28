#include "Header.h"
#include <iostream>
#include <fstream>
#include <chrono>

const int runs = 100;
const int preimg_bit = 16;
const int bday_bit = 32;
const int max_log = 30;

void write_stat(std::ofstream& out, const std::string& title, const std::vector<long long>& counts) {
    double m = mean(counts);
    double d = variance(counts);
    double half = interval(counts);
    out << title << "\n";
    out << std::fixed << std::setprecision(2);
    out << "Mean: " << m << "\n";
    out << "Variance: " << d << "\n";
    out << "Confidence interval: [" << (m - half) << "; " << (m + half) << "]\n\n";
}

void write_cvs(const std::string& filename, const std::vector<long long>& counts) {
    std::ofstream f(filename.c_str());
    f << "run, count\n";
    for (size_t i = 0; i < counts.size(); i++)
        f << (i + 1) << ", " << counts[i] << "\n";
}

int main() {
    const std::string preimg_mess = "Haranian Sofiia Robertivna";
    const std::string bday_mess = "Haranian Sofia Robertivna";

    std::mt19937_64 range((unsigned long long)std::chrono::steady_clock::now().time_since_epoch().count());

    std::vector<long long> preimg_seq, preimg_rand, brthd_seq, brthd_rand;
    std::ofstream log("log.txt");

    log << "Preimage attack, " << preimg_bit << " bit\n";
    log << "Message: " << preimg_mess << "\n";
    log << "Hash: " << whole_hash(preimg_mess, preimg_bit) << "\n\n";

    for (int run = 0; run < runs; run++) {
        std::string base_pr = (run == 0) ? preimg_mess : random_mess(preimg_mess, range);
        std::ostream* l = (run == 0) ? &log : 0;

        if (run == 0) log << "--- Preimage sequential ---\n";
        long long a = preim_seq(base_pr, preimg_bit, max_log, l);
        if (run == 0) log << "Total: " << a << "\n\n--- Preimage random ---\n";
        long long b = preim_rand(base_pr, preimg_bit, range, max_log, l);
        if (run == 0) log << "Total: " << b << "\n\n";

        preimg_seq.push_back(a);
        preimg_rand.push_back(b);
        std::cout << "Preimage: " << (run + 1) << "/" << runs << "\r" << std::flush;
    }
    std::cout << "\n";

    log << "Birthday attack, " << bday_bit << " bit\n";
    log << "Message: " << bday_mess << "\n";
    log << "Hash: " << whole_hash(bday_mess, bday_bit) << "\n\n";

    for (int run = 0; run < runs; run++) {
        std::string base_bd = (run == 0) ? bday_mess : random_mess(bday_mess, range);
        std::ostream* l = (run == 0) ? &log : 0;

        if (run == 0) log << "--- Birthday sequential ---\n";
        long long a = bday_seq(base_bd, bday_bit, max_log, l);
        if (run == 0) log << "Total: " << a << "\n\n--- Birthday random ---\n";
        long long b = bday_rand(base_bd, bday_bit, range, max_log, l);
        if (run == 0) log << "Total: " << b << "\n\n";

        brthd_seq.push_back(a);
        brthd_rand.push_back(b);
        std::cout << "Birthday: " << (run + 1) << "/" << runs << "\r" << std::flush;
    }
    std::cout << "\n";

    std::ofstream stat("stats.txt");
    write_stat(stat, "Preimage, sequential", preimg_seq);
    write_stat(stat, "Preimage, random", preimg_rand);
    write_stat(stat, "Birthday, sequential", brthd_seq);
    write_stat(stat, "Birthday, random", brthd_rand);

    write_cvs("preimage_seq.csv", preimg_seq);
    write_cvs("preimage_rand.csv", preimg_rand);
    write_cvs("birthday_seq.csv", brthd_seq);
    write_cvs("birthday_rand.csv", brthd_rand);

    std::cout << "Done!\n";
    return 0;
}
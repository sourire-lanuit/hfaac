#include "Header.h"
#include <cmath>

double mean(const std::vector<long long>& v) {
    if (v.empty()) return 0.0;
    double sum = 0;
    for (size_t i = 0; i < v.size(); i++) sum += double(v[i]);
    return sum / double(v.size());
}

double variance(const std::vector<long long>& v) {
    if (v.size() < 2) return 0.0;
    double m = mean(v);
    double sum = 0;
    for (size_t i = 0; i < v.size(); i++) {
        double d = double(v[i]) - m;
        sum += d * d;
    }
    return sum / double(v.size() - 1);
}

double interval(const std::vector<long long>& v) {
    if (v.size() < 2) return 0.0;
    double t = (v.size() >= 100) ? 1.984 : 2.0;
    double s = std::sqrt(variance(v));
    return t * s / std::sqrt(double(v.size()));
}
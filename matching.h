#ifndef MATCHING_H
#define MATCHING_H
#include <chrono>
#include <iostream>
#include <string>
#include <vector>

// Count overlapping matches. The program always supplies a nonempty pattern.
inline int naive(const std::string& text, const std::string& pattern) {
    if (pattern.empty()) return 0;
    int matches = 0;
    for (size_t i = 0; i + pattern.size() <= text.size(); i++)
        if (text.compare(i, pattern.size(), pattern) == 0) matches++;
    return matches;
}

inline int kmp(const std::string& text, const std::string& pattern) {
    if (pattern.empty()) return 0;
    std::vector<size_t> prefix(pattern.size(), 0);
    for (size_t i = 1, j = 0; i < pattern.size(); i++) {
        while (j > 0 && pattern[i] != pattern[j]) j = prefix[j - 1];
        if (pattern[i] == pattern[j]) j++;
        prefix[i] = j;
    }
    int matches = 0;
    for (size_t i = 0, j = 0; i < text.size(); i++) {
        while (j > 0 && text[i] != pattern[j]) j = prefix[j - 1];
        if (text[i] == pattern[j]) j++;
        if (j == pattern.size()) {
            matches++;
            j = prefix[j - 1];
        }
    }
    return matches;
}

inline int rabinKarp(const std::string& text, const std::string& pattern) {
    size_t length = pattern.size();
    if (length == 0 || length > text.size()) return 0;
    const long long base = 256, mod = 1000000007;
    long long power = 1, wanted = 0, window = 0;
    for (size_t i = 1; i < length; i++) power = power * base % mod;
    for (size_t i = 0; i < length; i++) {
        wanted = (wanted * base + static_cast<unsigned char>(pattern[i])) % mod;
        window = (window * base + static_cast<unsigned char>(text[i])) % mod;
    }
    int matches = 0;
    for (size_t i = 0; i + length <= text.size(); i++) {
        // Verify equal hashes to avoid counting collisions as matches.
        if (wanted == window && text.compare(i, length, pattern) == 0) matches++;
        if (i + length < text.size()) {
            window = (window - static_cast<unsigned char>(text[i]) * power % mod + mod) % mod;
            window = (window * base + static_cast<unsigned char>(text[i + length])) % mod;
        }
    }
    return matches;
}

inline void benchmarkMatching(const std::vector<std::string>& texts, const std::string& phrase) {
    using Matcher = int (*)(const std::string&, const std::string&);
    Matcher algorithms[] = {naive, kmp, rabinKarp};
    const char* names[] = {"Naive", "KMP", "Rabin-Karp"};
    for (int i = 0; i < 3; i++) {
        auto start = std::chrono::steady_clock::now();
        int matches = 0;
        for (const std::string& text : texts) matches += algorithms[i](text, phrase);
        double time = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count();
        std::cout << names[i] << ": " << matches << " occurrences | " << time << " us\n";
    }
}
#endif

#include "../matching.h"
#include <cassert>
#include <random>

int main() {
    assert(naive("aaaa", "aa") == 3);
    assert(kmp("aaaa", "aa") == 3);
    assert(rabinKarp("aaaa", "aa") == 3);
    std::mt19937 random(42);
    for (int trial = 0; trial < 3000; trial++) {
        std::string text, pattern;
        for (unsigned i = 0, n = random() % 100; i < n; i++)
            text += static_cast<char>('a' + random() % 4);
        for (unsigned i = 0, n = random() % 15; i < n; i++)
            pattern += static_cast<char>('a' + random() % 4);
        assert(kmp(text, pattern) == naive(text, pattern));
        assert(rabinKarp(text, pattern) == naive(text, pattern));
    }
}

#include <algorithm>
#include <chrono>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <sstream>
#include <string>
#include <vector>
#include "matching.h"
using namespace std;
namespace fs = std::filesystem;
using Clock = chrono::steady_clock;

// Convert punctuation to spaces and capitals to lowercase.
vector<string> words(string text) {
    for (char& c : text) {
        unsigned char letter = static_cast<unsigned char>(c);
        c = isalnum(letter) ? static_cast<char>(tolower(letter)) : ' ';
    }
    stringstream input(text);
    vector<string> result;
    string word;
    while (input >> word) result.push_back(word);
    return result;
}

// Padding lets phrase searches match whole words only.
string normalize(const vector<string>& tokens) {
    string text = " ";
    for (const string& word : tokens) text += word + " ";
    return text;
}

bool readFile(const string& path, string& text) {
    ifstream file(path);
    if (!file) return false;
    stringstream buffer;
    buffer << file.rdbuf();
    text = buffer.str();
    return !file.bad();
}

// AND needs every word; OR needs at least one. Score = total occurrences.
int wordScore(const vector<int>& counts, int mode) {
    int total = 0;
    for (int count : counts) {
        if (mode == 1 && count == 0) return 0;
        total += count;
    }
    return total;
}

string preview(const string& text, const string& needle) {
    size_t position = text.find(needle);
    if (position == string::npos) return text.substr(0, 100);
    size_t start = position > 35 ? position - 35 : 0;
    string snippet = text.substr(start, position - start);
    snippet += " [" + needle.substr(1, needle.size() - 2) + "] ";
    snippet += text.substr(position + needle.size(), 65);
    return (start > 0 ? "..." : "") + snippet;
}

int main(int argc, char* argv[]) {
    cout << "\n=== TEXT FILE SEARCH ENGINE ===\n";
    string folder = argc > 1 ? argv[1] : "data";
    vector<string> paths, texts;
    // index[word][document number] stores that word's frequency.
    unordered_map<string, unordered_map<int, int>> index;
    try {
        for (const auto& entry : fs::directory_iterator(folder)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt")
                paths.push_back(entry.path().string());
        }
        sort(paths.begin(), paths.end());
    } catch (const fs::filesystem_error&) {
        cerr << "Cannot open folder: " << folder << "\n";
        cerr << "Put data beside the project or pass a folder as an argument.\n";
        return 1;
    }
    vector<string> loadedPaths;
    for (const string& path : paths) {
        string text;
        if (!readFile(path, text)) {
            cerr << "Skipped unreadable file: " << path << "\n";
            continue;
        }
        int id = static_cast<int>(texts.size());
        vector<string> tokens = words(text);
        for (const string& word : tokens) index[word][id]++;
        texts.push_back(normalize(tokens));
        loadedPaths.push_back(path);
    }
    paths = loadedPaths;
    cout << "Indexed " << texts.size() << " documents and " << index.size()
         << " unique terms.\n";
    if (texts.empty()) {
        cout << "Add .txt files to the folder and run again.\n";
        return 0;
    }

    string choice;
    while (true) {
        cout << "\n1. AND search  2. OR search  3. Phrase search\n";
        cout << "4. Compare phrase algorithms  0. Exit\nChoice: ";
        if (!getline(cin, choice) || choice == "0") break;
        if (choice != "1" && choice != "2" && choice != "3" && choice != "4") {
            cout << "Choose 0, 1, 2, 3, or 4.\n";
            continue;
        }
        int mode = choice[0] - '0';
        cout << "Search: ";
        string query;
        if (!getline(cin, query)) break;
        vector<string> terms = words(query);
        if (terms.empty()) {
            cout << "Enter at least one word.\n";
            continue;
        }
        string phrase = normalize(terms);
        if (mode == 4) {
            benchmarkMatching(texts, phrase);
            continue;
        }
        // Repeated words should not inflate AND/OR scores.
        if (mode != 3) {
            sort(terms.begin(), terms.end());
            terms.erase(unique(terms.begin(), terms.end()), terms.end());
        }
        vector<pair<int, int>> results;
        auto start = Clock::now();
        for (int id = 0; id < static_cast<int>(texts.size()); id++) {
            vector<int> counts;
            for (const string& term : terms) {
                int count = 0;
                auto posting = index.find(term);
                if (posting != index.end()) {
                    auto document = posting->second.find(id);
                    if (document != posting->second.end()) count = document->second;
                }
                counts.push_back(count);
            }
            int score = wordScore(counts, mode == 2 ? 2 : 1);
            // Only check a phrase in documents containing all its words.
            if (mode == 3 && score > 0) score = naive(texts[id], phrase);
            if (score > 0) results.push_back({score, id});
        }
        double indexedTime = chrono::duration<double, micro>(Clock::now() - start).count();
        sort(results.begin(), results.end(), [](auto a, auto b) {
            return a.first != b.first ? a.first > b.first : a.second < b.second;
        });
        cout << "\n" << results.size() << " matching documents\n";
        for (auto result : results) {
            int id = result.second;
            string needle = phrase.substr(1, phrase.size() - 2);
            if (mode != 3) {
                for (const string& term : terms) {
                    auto posting = index.find(term);
                    if (posting != index.end() && posting->second.count(id)) {
                        needle = term;
                        break;
                    }
                }
            }
            cout << fs::path(paths[id]).filename().string() << " | score: "
                 << result.first << "\n  " << preview(texts[id], " " + needle + " ") << "\n";
        }
        // Baseline: reopen and tokenize every file for the same query.
        start = Clock::now();
        vector<pair<int, int>> scanned;
        for (int id = 0; id < static_cast<int>(paths.size()); id++) {
            string raw;
            if (!readFile(paths[id], raw)) continue;
            vector<string> tokens = words(raw);
            int score = 0;
            if (mode == 3) score = naive(normalize(tokens), phrase);
            else {
                vector<int> counts;
                for (const string& term : terms)
                    counts.push_back(static_cast<int>(count(tokens.begin(), tokens.end(), term)));
                score = wordScore(counts, mode);
            }
            if (score > 0) scanned.push_back({score, id});
        }
        double scanTime = chrono::duration<double, micro>(Clock::now() - start).count();
        // Compare scores as well as document counts.
        sort(scanned.begin(), scanned.end());
        auto orderedResults = results;
        sort(orderedResults.begin(), orderedResults.end());
        cout << "Indexed query: " << indexedTime << " us | File scan: " << scanTime << " us\n";
        if (indexedTime > 0) cout << "Measured speed-up: " << scanTime / indexedTime << "x\n";
        cout << "Results agree: " << (scanned == orderedResults ? "yes" : "NO") << "\n";
    }
    return 0;
}

# Text File Search Engine

A small C++ console project: search a folder of text files, rank the results, and see why an inverted index helps. Designed for learning in Code::Blocks.

**Start here:** [Code::Blocks setup](docs/CODEBLOCKS.md) · [Every line explained](docs/LINE_BY_LINE.md)

## Features

- Index a folder once; show document and unique-word counts.
- Search one word, multiple words with **AND** or **OR**, or a whole-word phrase.
- Rank by occurrence count and show a preview with the first match in `[brackets]`.
- Compare indexed query time against reopening and scanning the files.
- Compare **naïve**, **KMP**, and **Rabin–Karp** phrase matching.
- Five sample documents and an optional reproducible 100-document demo.

The application is **196 lines in `main.cpp`**, plus **71 lines in `matching.h`** for the matching algorithms. Blank lines and comments are included in those counts. There are no external C++ libraries, classes to design, or database services. The algorithm comparison is the advanced part: learn the main program first.

## Run in Code::Blocks

1. Download this repository using **Code → Download ZIP** and extract it.
2. Open `Text_File_Search_Engine.cbp` in Code::Blocks.
3. Use a compiler with C++17 support and `<filesystem>` (GCC/MinGW **9 or newer** recommended).
4. Press **F9** to build and run. The supplied project uses its own folder as the working directory.
5. Choose **3**, enter `search engine`, then press Enter.

Expected results with the supplied `data` folder:

```text
3 matching documents
02_search.txt | score: 2
   a [search engine] finds documents quickly ...
01_cpp.txt | score: 1
03_algorithms.txt | score: 1
```

This is an abbreviated example; the program prints a preview for every result. Timing values depend on your computer.

## Compile in a terminal

From the extracted project folder:

```sh
g++ -std=c++17 -Wall -Wextra -O2 main.cpp -o search_engine
./search_engine
```

On Windows, use `-o search_engine.exe`, then run `search_engine.exe`. To choose another folder:

```sh
./search_engine "path/to/text files"
```

## Search rules

| Choice | Example input | Meaning |
| --- | --- | --- |
| 1 — AND | `data structures` | Both words must occur, in any order |
| 2 — OR | `music space` | At least one word must occur |
| 3 — Phrase | `search engine` | These words must occur consecutively |
| 4 — Compare algorithms | `search engine` | Print occurrences and time for each matcher |
| 0 — Exit | | Close the program |

Enter phrases directly, without quotes. Input is case-insensitive. Punctuation becomes spaces, so `Search-engine` matches `search engine`. Phrase matching uses normalized words, not exact original punctuation. Repeated spaces and newlines are also normalized. Previews show normalized lowercase text.

AND/OR scores sum the frequencies of distinct query words. Phrase scores count phrase occurrences, including overlaps. Ties use alphabetical file order. The engine reads only `.txt` files directly inside the selected folder; it does not enter subfolders. Empty files count as documents. It indexes a snapshot at startup: restart after editing files. If files change during the scan benchmark, the two result sets can disagree.

## The idea in one example

Suppose document 0 contains `cat dog cat` and document 1 contains `dog fish`:

```text
index["cat"]  -> {0: 2}
index["dog"]  -> {0: 1, 1: 1}
index["fish"] -> {1: 1}
```

The outer hash map finds a word; the inner hash map finds its frequency in a document. A missing word has frequency zero. AND accepts documents with every frequency above zero; OR accepts documents with any positive frequency. Phrase search first filters by those word lookups, then checks the normalized text of the candidate documents.

## Demonstrate 100 documents

Python is needed only to generate the demo and run developer tests; the C++ application runs without it.

```sh
python tools/generate_demo.py
./search_engine demo100
```

On a freshly generated demo, choose **3** and search `search engine`: expect **60 matching documents**. Choose **4** with the same phrase: all three algorithms should report **70 occurrences**. The extra occurrences are in documents divisible by both 2 and 5. To use this folder in Code::Blocks, set **Project → Set programs' arguments** to `demo100` for the selected target.

## What the timings mean

The indexed timing measures candidate lookup and phrase verification in memory, excluding startup indexing, result sorting, and printing. This simple implementation visits every document ID and checks its postings; it does not yet merge posting lists to avoid that loop. The scan baseline reopens, reads, and tokenizes every document and counts the same query. The program checks that document IDs **and scores** agree.

Option 4 compares the three matchers on the same normalized in-memory texts. Each algorithm gets one pass, including its preprocessing. These tiny timings are educational, not rigorous benchmarks; file caching and timer noise matter. Neither KMP nor an indexed query is guaranteed to be fastest on every input. KMP is O(n + m); naïve matching is O(nm) in the worst case. Rabin–Karp uses rolling hashes and verifies collisions, so its worst case is also O(nm).

## Learn and verify

Read [the line-by-line guide](docs/LINE_BY_LINE.md) in this order: tokenization → index → AND/OR → phrases → ranking → timing → optional algorithms. It includes a short presentation script and practice questions.

Developer checks, from the project folder:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 main.cpp -o search_engine
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 tests/test_matching.cpp -o tests/test_matching
./tests/test_matching
python tests/test_search.py
```

The tests cover overlapping matches, 3,000 randomized algorithm comparisons, and 70 end-to-end queries checked against a separate expected-results calculation, plus input and folder edge cases.

## Scope

This is the compact version of the assignment: term-frequency ranking, hash-map frequencies, and phrase verification over normalized text. Stop-word removal, stemming, TF-IDF, stored word positions, fuzzy search, autocomplete, and saving the index are possible extensions. Keeping stop words makes phrases such as `a search engine` behave naturally. Tokenization is intended for basic English text; it does not implement Unicode word segmentation. `C++` becomes the token `c` because punctuation is removed.

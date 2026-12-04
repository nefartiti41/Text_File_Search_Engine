# Every line explained

Learn `main.cpp` first. The extra algorithms in `matching.h` are a second lesson. These tables cover every nonblank source line; blank lines only separate ideas. Click a line number to see that exact source line.

## Six ideas to know first

- `string` holds text; `int` holds a whole number; `bool` is true or false.
- `vector<T>` is a growable list of values of type `T`.
- `unordered_map<Key, Value>` is a hash-based dictionary. A word points to a dictionary of document counts.
- `const T&` reads an existing value without copying it. `T&` permits changing the original value.
- `if` chooses a path; `for` repeats over values; `while` repeats until its condition becomes false.
- A function is a named task with inputs and a return value. `{` and `}` surround its body.

Read in short sessions: words/normalize → readFile/wordScore → index construction → search → results/timing → the extra algorithms. You do not need to memorize everything at once.

`index["cat"][0] = 2` means document 0 contains the word cat twice. The index stores **frequencies**, not character positions. Phrase verification reads the normalized texts already stored in memory.

## main.cpp

| Line | Explanation |
| --- | --- |
| [1](../main.cpp#L1) | Import sorting, deduplication, and counting tools. |
| [2](../main.cpp#L2) | Import the clock and duration tools used for timings. |
| [3](../main.cpp#L3) | Import character checks and lowercase conversion. |
| [4](../main.cpp#L4) | Import folder iteration and path handling (C++17). |
| [5](../main.cpp#L5) | Import file input. |
| [6](../main.cpp#L6) | Import terminal input and output. |
| [7](../main.cpp#L7) | Import hash maps: fast lookup by a key such as a word. |
| [8](../main.cpp#L8) | Import streams that read or assemble strings. |
| [9](../main.cpp#L9) | Import the string type. |
| [10](../main.cpp#L10) | Import vector: a growable list. |
| [11](../main.cpp#L11) | Include our separate matching functions. Quotes mean a local header. |
| [12](../main.cpp#L12) | Allow names such as string instead of std::string in this file. |
| [13](../main.cpp#L13) | Give std::filesystem the shorter name fs. |
| [14](../main.cpp#L14) | Give the monotonic clock a short name; it does not jump when the wall clock changes. |
| [16](../main.cpp#L16) | Comment for the reader: Convert punctuation to spaces and capitals to lowercase. |
| [17](../main.cpp#L17) | Define words: it takes a copy of some text and returns a list of words. |
| [18](../main.cpp#L18) | Visit each character by reference (&), so changing c changes the copied text. |
| [19](../main.cpp#L19) | Convert the character to unsigned char before passing it to the character functions. |
| [20](../main.cpp#L20) | Keep letters and digits, making them lowercase; replace everything else with a space. The ?: operator chooses between two values. |
| [21](../main.cpp#L21) | Close the current function, loop, or conditional block. |
| [22](../main.cpp#L22) | Create a string stream so we can read words separated by whitespace. |
| [23](../main.cpp#L23) | Create an initially empty list for the words. |
| [24](../main.cpp#L24) | Create a temporary variable for the next word. |
| [25](../main.cpp#L25) | Read one word at a time and append it. The loop stops when there are no more words. |
| [26](../main.cpp#L26) | Return the completed list to the caller. |
| [27](../main.cpp#L27) | Close the current function, loop, or conditional block. |
| [29](../main.cpp#L29) | Comment for the reader: Padding lets phrase searches match whole words only. |
| [30](../main.cpp#L30) | Define normalize: take a read-only reference to the word list and return one string. |
| [31](../main.cpp#L31) | Start with a space, which creates a left word boundary. |
| [32](../main.cpp#L32) | Append each word followed by one space. The last space creates the right boundary. |
| [33](../main.cpp#L33) | Return the normalized, space-padded text. |
| [34](../main.cpp#L34) | Close the current function, loop, or conditional block. |
| [36](../main.cpp#L36) | Define readFile: path is read-only, while text is an output reference the function can change. |
| [37](../main.cpp#L37) | Open the given path for reading. |
| [38](../main.cpp#L38) | Return false immediately if opening failed. |
| [39](../main.cpp#L39) | Create a stream to collect the file contents. |
| [40](../main.cpp#L40) | Copy the file stream's buffer into that collecting stream. |
| [41](../main.cpp#L41) | Store the collected string in the caller's text variable. |
| [42](../main.cpp#L42) | Return true unless the file stream reports a serious read error. |
| [43](../main.cpp#L43) | Close the current function, loop, or conditional block. |
| [45](../main.cpp#L45) | Comment for the reader: AND needs every word; OR needs at least one. Score = total occurrences. |
| [46](../main.cpp#L46) | Define the scoring helper. counts contains one frequency per query word; mode selects AND or OR. |
| [47](../main.cpp#L47) | Start the score at zero. |
| [48](../main.cpp#L48) | Visit each query word's count in this document. |
| [49](../main.cpp#L49) | For AND (mode 1), one missing word disqualifies the entire document. |
| [50](../main.cpp#L50) | Add this count to the score. |
| [51](../main.cpp#L51) | Close the current function, loop, or conditional block. |
| [52](../main.cpp#L52) | Return the sum. In OR mode it is positive if at least one word was found. |
| [53](../main.cpp#L53) | Close the current function, loop, or conditional block. |
| [55](../main.cpp#L55) | Define preview: return a short piece of text around the requested match. |
| [56](../main.cpp#L56) | Find the first match's character position. size_t is the unsigned size type used by strings. |
| [57](../main.cpp#L57) | If there is no match, return up to the first 100 characters as a fallback. |
| [58](../main.cpp#L58) | Start up to 35 characters before the match; avoid subtracting below zero. |
| [59](../main.cpp#L59) | Copy the text between that starting position and the match. |
| [60](../main.cpp#L60) | Add the matching text inside square brackets. |
| [61](../main.cpp#L61) | Append up to 65 characters after the match. |
| [62](../main.cpp#L62) | Add an ellipsis when earlier text was skipped, then return the preview. |
| [63](../main.cpp#L63) | Close the current function, loop, or conditional block. |
| [65](../main.cpp#L65) | Start the application. argc counts command-line arguments; argv holds their text. |
| [66](../main.cpp#L66) | Print the title. The escape sequence backslash-n creates a new line. |
| [67](../main.cpp#L67) | Use the first extra argument as the folder, or use data when none was supplied. |
| [68](../main.cpp#L68) | Create parallel lists: paths[id] is the filename and texts[id] is its normalized text. |
| [69](../main.cpp#L69) | Comment for the reader: index[word][document number] stores that word's frequency. |
| [70](../main.cpp#L70) | Create the inverted index: word → document ID → frequency. Both levels are hash maps. |
| [71](../main.cpp#L71) | Begin a block that can catch a folder-access exception. |
| [72](../main.cpp#L72) | Visit each immediate entry in the chosen folder. auto lets C++ infer its type. |
| [73](../main.cpp#L73) | Accept only regular files with the exact lowercase extension .txt. |
| [74](../main.cpp#L74) | Append that file's path to our list. |
| [75](../main.cpp#L75) | Close the current function, loop, or conditional block. |
| [76](../main.cpp#L76) | Sort paths alphabetically to make IDs and tie-breaking reproducible. |
| [77](../main.cpp#L77) | Handle errors thrown while inspecting the folder or its entries. |
| [78](../main.cpp#L78) | Print the folder that could not be opened on the error stream. |
| [79](../main.cpp#L79) | Print a practical suggestion for fixing the folder location. |
| [80](../main.cpp#L80) | Exit with a nonzero status to indicate failure. |
| [81](../main.cpp#L81) | Close the current function, loop, or conditional block. |
| [82](../main.cpp#L82) | Prepare a list containing only paths that we actually load successfully. |
| [83](../main.cpp#L83) | Visit each discovered text file. |
| [84](../main.cpp#L84) | Create a variable for its original text. |
| [85](../main.cpp#L85) | Try to load this file; enter the block if loading fails. |
| [86](../main.cpp#L86) | Report the skipped file. |
| [87](../main.cpp#L87) | Skip the rest of this iteration and move to the next file. |
| [88](../main.cpp#L88) | Close the current function, loop, or conditional block. |
| [89](../main.cpp#L89) | Use the current number of loaded texts as the next document ID (starting at zero). |
| [90](../main.cpp#L90) | Convert this file's original text into lowercase words. |
| [91](../main.cpp#L91) | For every token, increment its count in this document. Missing hash-map entries start at zero. |
| [92](../main.cpp#L92) | Save the normalized text, so future phrase searches do not need to reopen the file. |
| [93](../main.cpp#L93) | Remember the matching path at the same ID. |
| [94](../main.cpp#L94) | Close the current function, loop, or conditional block. |
| [95](../main.cpp#L95) | Replace the discovered paths with successfully loaded paths, keeping IDs aligned. |
| [96](../main.cpp#L96) | Start printing the document count and the number of distinct keys in the word index. |
| [97](../main.cpp#L97) | Finish that output statement with the label unique terms. |
| [98](../main.cpp#L98) | Check whether no files were loaded. |
| [99](../main.cpp#L99) | Tell the user how to add documents. |
| [100](../main.cpp#L100) | Exit normally; an empty folder is valid, but there is nothing to search. |
| [101](../main.cpp#L101) | Close the current function, loop, or conditional block. |
| [103](../main.cpp#L103) | Create a string to hold a menu choice. |
| [104](../main.cpp#L104) | Repeat the menu until an explicit break. |
| [105](../main.cpp#L105) | Print the three search modes. |
| [106](../main.cpp#L106) | Print the algorithm-comparison option, exit option, and input prompt. |
| [107](../main.cpp#L107) | Read an entire input line; exit the loop on end-of-input or choice 0. The || operator means OR. |
| [108](../main.cpp#L108) | Reject any input that is not exactly one of the four valid non-exit choices. |
| [109](../main.cpp#L109) | Print the allowed choices. |
| [110](../main.cpp#L110) | Restart the menu loop after invalid input. |
| [111](../main.cpp#L111) | Close the current function, loop, or conditional block. |
| [112](../main.cpp#L112) | Turn the digit character into its numeric value by subtracting the character '0'. |
| [113](../main.cpp#L113) | Prompt for the search query. |
| [114](../main.cpp#L114) | Create a string for the query. |
| [115](../main.cpp#L115) | Read the whole query, including spaces; exit on end-of-input. |
| [116](../main.cpp#L116) | Normalize the query into words using exactly the same rules as the documents. |
| [117](../main.cpp#L117) | Check whether the query had no letters or digits. |
| [118](../main.cpp#L118) | Explain that at least one word is required. |
| [119](../main.cpp#L119) | Return to the menu without performing an empty search. |
| [120](../main.cpp#L120) | Close the current function, loop, or conditional block. |
| [121](../main.cpp#L121) | Join the words into a padded phrase before any sorting changes their order. |
| [122](../main.cpp#L122) | Check whether the user requested only an algorithm comparison. |
| [123](../main.cpp#L123) | Run all three matchers against the normalized texts with this phrase. |
| [124](../main.cpp#L124) | Return to the menu after the comparison. |
| [125](../main.cpp#L125) | Close the current function, loop, or conditional block. |
| [126](../main.cpp#L126) | Comment for the reader: Repeated words should not inflate AND/OR scores. |
| [127](../main.cpp#L127) | For word searches only, prepare to remove duplicate query words. Phrases retain word order and repeats. |
| [128](../main.cpp#L128) | Sort the query words so identical words become adjacent. |
| [129](../main.cpp#L129) | unique moves the distinct words to the front; erase removes the leftover tail of the vector. |
| [130](../main.cpp#L130) | Close the current function, loop, or conditional block. |
| [131](../main.cpp#L131) | Create a result list. Each pair stores score first, then document ID. |
| [132](../main.cpp#L132) | Record the start of the indexed query. |
| [133](../main.cpp#L133) | Visit each loaded document ID. This simple version still loops over IDs, but does not reread the files. |
| [134](../main.cpp#L134) | Create a list of frequencies for this document and this query. |
| [135](../main.cpp#L135) | Look up each query word in turn. |
| [136](../main.cpp#L136) | Assume the word is absent until a lookup proves otherwise. |
| [137](../main.cpp#L137) | Find the word's posting map without inserting a new key for an unknown word. |
| [138](../main.cpp#L138) | Check that the word exists in the index. |
| [139](../main.cpp#L139) | Find this document ID inside the word's posting map. An iterator's ->second accesses its stored value. |
| [140](../main.cpp#L140) | If this document has the word, copy its frequency into count. |
| [141](../main.cpp#L141) | Close the current function, loop, or conditional block. |
| [142](../main.cpp#L142) | Save the frequency, including zero for missing words. |
| [143](../main.cpp#L143) | Close the current function, loop, or conditional block. |
| [144](../main.cpp#L144) | Calculate the document score. OR uses mode 2; AND and phrase candidates require mode 1. |
| [145](../main.cpp#L145) | Comment for the reader: Only check a phrase in documents containing all its words. |
| [146](../main.cpp#L146) | For a phrase candidate, replace the word-frequency score with the number of consecutive phrase occurrences. |
| [147](../main.cpp#L147) | Save only documents with a positive score. |
| [148](../main.cpp#L148) | Close the current function, loop, or conditional block. |
| [149](../main.cpp#L149) | Subtract the start time from now and convert the elapsed duration into floating-point microseconds. |
| [150](../main.cpp#L150) | Sort results using a small unnamed comparison function (a lambda). |
| [151](../main.cpp#L151) | Higher scores come first; equal scores use smaller document IDs (alphabetical filenames). |
| [152](../main.cpp#L152) | Finish the comparison function and the sort call. |
| [153](../main.cpp#L153) | Print the number of matching documents. |
| [154](../main.cpp#L154) | Visit the ranked results to display them. |
| [155](../main.cpp#L155) | Retrieve the document ID from the second part of the result pair. |
| [156](../main.cpp#L156) | Remove the phrase's outer spaces to choose the display match. |
| [157](../main.cpp#L157) | For a word search, choose a matching query word instead of the entire query phrase. |
| [158](../main.cpp#L158) | Visit the distinct query words to find one present in the result. |
| [159](../main.cpp#L159) | Look for this word in the index without creating an entry. |
| [160](../main.cpp#L160) | Check that the word exists and has a posting for this document. && means both conditions must hold. |
| [161](../main.cpp#L161) | Use this word as the text to highlight. |
| [162](../main.cpp#L162) | Stop looking once a present query word has been found. |
| [163](../main.cpp#L163) | Close the current function, loop, or conditional block. |
| [164](../main.cpp#L164) | Close the current function, loop, or conditional block. |
| [165](../main.cpp#L165) | Close the current function, loop, or conditional block. |
| [166](../main.cpp#L166) | Print just the filename (without its folder), followed by the score label. |
| [167](../main.cpp#L167) | Print the score and a normalized preview. Padding the needle prevents matching part of another word. |
| [168](../main.cpp#L168) | Close the current function, loop, or conditional block. |
| [169](../main.cpp#L169) | Comment for the reader: Baseline: reopen and tokenize every file for the same query. |
| [170](../main.cpp#L170) | Restart the timer for a separate file-scan baseline. |
| [171](../main.cpp#L171) | Create a result list for the baseline. |
| [172](../main.cpp#L172) | Visit the same set of document IDs. |
| [173](../main.cpp#L173) | Prepare to hold the file's current original text. |
| [174](../main.cpp#L174) | Reopen the file; skip it if reading fails. |
| [175](../main.cpp#L175) | Tokenize the newly read file, deliberately repeating work the index avoids. |
| [176](../main.cpp#L176) | Start this baseline document's score at zero. |
| [177](../main.cpp#L177) | For a phrase, normalize the file and count matches directly without candidate filtering. |
| [178](../main.cpp#L178) | Otherwise calculate the AND/OR score from the freshly read tokens. |
| [179](../main.cpp#L179) | Prepare the query-word counts for the baseline. |
| [180](../main.cpp#L180) | Visit each distinct query word. |
| [181](../main.cpp#L181) | Use the standard count function to count that word in the file's token list and append the frequency. |
| [182](../main.cpp#L182) | Apply the same AND/OR scoring rule. |
| [183](../main.cpp#L183) | Close the current function, loop, or conditional block. |
| [184](../main.cpp#L184) | Save baseline matches with their scores and document IDs. |
| [185](../main.cpp#L185) | Close the current function, loop, or conditional block. |
| [186](../main.cpp#L186) | Measure file-scan time in microseconds, before sorting or output. |
| [187](../main.cpp#L187) | Comment for the reader: Compare scores as well as document counts. |
| [188](../main.cpp#L188) | Sort the baseline pairs into their default score-then-ID order for comparison. |
| [189](../main.cpp#L189) | Copy the displayed result list so its ranking does not need to be changed. |
| [190](../main.cpp#L190) | Sort that copy in the same default order as the baseline list. |
| [191](../main.cpp#L191) | Print the measured indexed and file-scan query times. us means microseconds. |
| [192](../main.cpp#L192) | Print scan time divided by indexed time; guard against a zero-duration division. |
| [193](../main.cpp#L193) | Report whether both methods produced exactly the same scores and document IDs. |
| [194](../main.cpp#L194) | Close the current function, loop, or conditional block. |
| [195](../main.cpp#L195) | Return zero to signal successful program completion. |
| [196](../main.cpp#L196) | Close the current function, loop, or conditional block. |

## matching.h

| Line | Explanation |
| --- | --- |
| [1](../matching.h#L1) | Start an include guard: only compile this header's contents once per source file. |
| [2](../matching.h#L2) | Define the guard name so repeated includes are ignored. |
| [3](../matching.h#L3) | Import timing tools for the comparison. |
| [4](../matching.h#L4) | Import terminal output. |
| [5](../matching.h#L5) | Import strings. |
| [6](../matching.h#L6) | Import growable lists. |
| [8](../matching.h#L8) | Comment for the reader: Count overlapping matches. The program always supplies a nonempty pattern. |
| [9](../matching.h#L9) | Define naïve matching on two read-only strings. inline permits this definition to live in a header included by multiple source files. |
| [10](../matching.h#L10) | Treat an empty pattern as zero matches, consistently across the three algorithms. |
| [11](../matching.h#L11) | Start the occurrence counter at zero. |
| [12](../matching.h#L12) | Try every starting character at which the whole pattern fits, moving one character at a time to include overlaps. |
| [13](../matching.h#L13) | Compare the text window with the pattern; increment the counter when they are equal. |
| [14](../matching.h#L14) | Return the total occurrences. |
| [15](../matching.h#L15) | Close the current function, loop, or conditional block. |
| [17](../matching.h#L17) | Define KMP: search using information about prefixes to avoid restarting the pattern after every mismatch. |
| [18](../matching.h#L18) | Return zero for an empty pattern before indexing any pattern characters. |
| [19](../matching.h#L19) | Make a zero-filled prefix table with one entry per pattern character. |
| [20](../matching.h#L20) | Build the table from its second character; j tracks the length of the current matching prefix. |
| [21](../matching.h#L21) | On a mismatch, try the next shorter prefix already recorded in the table. |
| [22](../matching.h#L22) | Extend the prefix length if the current characters match. |
| [23](../matching.h#L23) | Record the longest proper prefix that is also a suffix for the pattern up to this position. |
| [24](../matching.h#L24) | Close the current function, loop, or conditional block. |
| [25](../matching.h#L25) | Start KMP's occurrence counter. |
| [26](../matching.h#L26) | Scan the text once; j tracks how many consecutive pattern characters have matched. |
| [27](../matching.h#L27) | Use the prefix table to shorten a partial match when characters disagree, without moving i backwards. |
| [28](../matching.h#L28) | Advance the pattern position if the next character matches. |
| [29](../matching.h#L29) | Check whether the complete pattern has matched. |
| [30](../matching.h#L30) | Count this occurrence. |
| [31](../matching.h#L31) | Keep the longest reusable prefix so overlapping occurrences can still be found. |
| [32](../matching.h#L32) | Close the current function, loop, or conditional block. |
| [33](../matching.h#L33) | Close the current function, loop, or conditional block. |
| [34](../matching.h#L34) | Return the number of KMP matches. |
| [35](../matching.h#L35) | Close the current function, loop, or conditional block. |
| [37](../matching.h#L37) | Define Rabin–Karp matching, which compares numerical fingerprints of moving text windows. |
| [38](../matching.h#L38) | Store the pattern length for repeated use. |
| [39](../matching.h#L39) | Return zero when a match is impossible or the pattern is empty. |
| [40](../matching.h#L40) | Choose a hash base and a prime modulus. long long makes the intermediate multiplications large enough. |
| [41](../matching.h#L41) | Prepare the highest place value, the wanted pattern hash, and the text-window hash. |
| [42](../matching.h#L42) | Compute base to the power length minus one, reducing modulo mod after each multiplication. |
| [43](../matching.h#L43) | Visit the characters in the first complete window and the pattern. |
| [44](../matching.h#L44) | Extend the pattern hash by multiplying its old value by the base and adding the next unsigned byte. |
| [45](../matching.h#L45) | Build the first text-window hash in exactly the same way. |
| [46](../matching.h#L46) | Close the current function, loop, or conditional block. |
| [47](../matching.h#L47) | Start the occurrence counter. |
| [48](../matching.h#L48) | Move the window across every valid starting position, including overlapping ones. |
| [49](../matching.h#L49) | Comment for the reader: Verify equal hashes to avoid counting collisions as matches. |
| [50](../matching.h#L50) | If the hashes agree, also compare the actual characters. This prevents false matches from hash collisions. |
| [51](../matching.h#L51) | Update the rolling hash only if there is another complete window. |
| [52](../matching.h#L52) | Remove the outgoing character's highest-place contribution. Adding mod keeps the modular result nonnegative. |
| [53](../matching.h#L53) | Shift the remaining hash left by one base position and add the incoming character. |
| [54](../matching.h#L54) | Close the current function, loop, or conditional block. |
| [55](../matching.h#L55) | Close the current function, loop, or conditional block. |
| [56](../matching.h#L56) | Return the verified occurrence count. |
| [57](../matching.h#L57) | Close the current function, loop, or conditional block. |
| [59](../matching.h#L59) | Define the comparison function, taking the already-normalized documents and a padded phrase. |
| [60](../matching.h#L60) | Name a function-pointer type: each matcher takes two strings and returns an integer count. |
| [61](../matching.h#L61) | Store the three compatible matching functions in an array. |
| [62](../matching.h#L62) | Store their display names in the same order. |
| [63](../matching.h#L63) | Run one timed pass for each algorithm. |
| [64](../matching.h#L64) | Record this algorithm's starting time. |
| [65](../matching.h#L65) | Start a total occurrence counter across all documents. |
| [66](../matching.h#L66) | Call the selected matching function on each document and sum the occurrences. |
| [67](../matching.h#L67) | Measure the elapsed time, including each matcher's preprocessing, in microseconds. |
| [68](../matching.h#L68) | Print the algorithm name, total occurrences, and measured time. |
| [69](../matching.h#L69) | Close the current function, loop, or conditional block. |
| [70](../matching.h#L70) | Close the current function, loop, or conditional block. |
| [71](../matching.h#L71) | Close the include guard. |

## Explain the project in a presentation

“My program reads the text files once. It changes their text to lowercase words and builds an inverted index: each word points to the documents that contain it and its frequency in each document. AND search requires every word; OR search requires any word. Phrase search first finds candidate documents, then checks whether the words occur consecutively. Results are ranked by frequency. I also compare the query against rereading every file and compare three string-matching algorithms.”

## Check your understanding

1. Why does the index store a count instead of just true or false? **Counts let us rank results.**
2. Why normalize queries as well as documents? **Both must use the same spelling and punctuation rules.**
3. Why is an OR query with one unknown word still useful? **The other query words can still match.**
4. Why keep spaces around the phrase? **To avoid matching `cat` inside `catalog`.**
5. Why does AND `cat cat` have the same score as `cat`? **Duplicate query words are removed.**
6. Why does phrase `cat cat` retain both words? **Their consecutive repetition is part of the phrase.**
7. Why can the scan and index disagree after editing a file? **The index is a startup snapshot; the scan rereads the current file.**
8. Why verify a Rabin–Karp hash match? **Different strings can share a hash.**
9. Why might naïve matching win on tiny inputs? **Its setup costs are small; asymptotic complexity is not a timing guarantee.**
10. What part could be faster for huge document collections? **Intersect or union posting lists directly instead of visiting every document ID.**

Try changing one sample document and predicting its new score before running the program again.

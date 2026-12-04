# Code::Blocks setup

## First run

1. Download and extract the entire GitHub ZIP. Keep `data`, `main.cpp`, `matching.h`, and the `.cbp` file together.
2. Open Code::Blocks. Choose **File → Open**, then open `Text_File_Search_Engine.cbp`.
3. Select **Debug** at the top of the window.
4. Press **F9** (Build and Run).
5. Choose `1`, enter `search engine`, and press Enter. Three files should match.
6. Choose `2`, enter `music space`. Two files should match.
7. Choose `3`, enter `search engine`. The search document ranks first with two occurrences.
8. Choose `4`, enter `search engine`. Each algorithm should report four occurrences.
9. Choose `0` to exit.

The project sets `-std=c++17` and its execution directory to `.`. Use GCC/MinGW 9 or newer. Code::Blocks is the editor; the configured GCC/MinGW installation determines language support.

## If the compiler cannot be found

Open **Settings → Compiler → Toolchain executables** and select the compiler installation directory. On Windows, a Code::Blocks installer that includes MinGW is usually easier for a beginner. Check the compiler version: an old bundled compiler may not support this project.

## If `<filesystem>` is missing

Check that the compiler supports C++17 and that `-std=c++17` appears in the build log. Upgrade older GCC/MinGW installations to version 9 or newer. Some GCC 8 setups need extra filesystem linking, so a newer compiler is preferable for this project.

## If the `data` folder cannot be opened

Keep the `data` folder beside the `.cbp` file. In **Project → Properties → Build targets**, set the execution working directory for the selected target to the extracted project folder. Alternatively, pass an absolute folder path in **Project → Set programs' arguments**; put quotes around paths containing spaces.

## Add your own documents

Save plain English text as `.txt` files in `data`. Restart the program to rebuild the index. Avoid PDFs, Word documents, and nested folders: this program reads plain text directly from one folder.

## A short classroom demo

- Start the program and point out the number of documents and unique terms.
- Search `SEARCH ENGINE` to demonstrate case normalization.
- Compare AND `music space` (zero documents) with OR `music space` (two documents).
- Search the phrase `search engine` and explain why `02_search.txt` ranks first.
- Show the measured scan time, indexed time, and agreement check.
- Compare the three algorithms and explain that equal match counts are essential.
- For the 100-document demonstration, follow the generator steps in the README.

This project was compiled and tested with GCC in a Linux terminal. The `.cbp` file is provided for Code::Blocks, but its GUI and a Windows compiler were not available for validation here.

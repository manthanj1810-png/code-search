# Code Search Engine

A command-line tool that indexes a directory of source files and lets you search across them by keyword, ranked by relevance using TF-IDF scoring — similar in spirit to how a search engine ranks web pages, but built for a codebase.

## Features

- **Fast indexing** — recursively scans a directory, tokenizes every source file, and builds an in-memory inverted index in milliseconds.
- **Relevance ranking (TF-IDF)** — results are scored so that files where a term appears often (and isn't a generic/common word across the whole codebase) rank higher.
- **Line-level matches** — search results show which lines in each file matched your query.
- **Sub-100ms queries** — designed so both indexing and search stay fast even on larger codebases.

## How it works

1. **Tokenizer** — reads each line of each file and splits it into lowercase alphanumeric words in a single linear pass.
2. **InvertedIndex** — maps each term to the documents (and lines) it appears in, using nested hash maps for O(1) average lookup/insert.
3. **Ranker** — scores documents against a query using `termFrequency * log(N / (1 + documentFrequency))`, so rare, distinctive terms count more than common ones like `return` or `self`.

## Project structure

```
code_search/
├── CMakeLists.txt
├── include/
│   ├── Document.h
│   ├── Tokenizer.h
│   ├── InvertedIndex.h
│   └── Ranker.h
└── src/
    ├── main.cpp
    ├── Tokenizer.cpp
    ├── InvertedIndex.cpp
    └── Ranker.cpp
```

## Build

Requires CMake 3.16+ and a C++17 compiler.

```bash
mkdir build && cd build
cmake ..
make
```

## Usage

```bash
./code_search <directory-to-index>
```

Example:

```bash
$ ./code_search ./my-project
Indexed 42 files in 12.4 ms
Type a query and press enter (empty line to quit).

search> sort list
(0.31 ms)
  src/sorting.py  (score 4.82, lines: 1,11,20)
  src/utils.py    (score 1.15, lines: 33)

```

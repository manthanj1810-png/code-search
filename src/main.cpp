#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Document.h"
#include "InvertedIndex.h"
#include "Ranker.h"
#include "Tokenizer.h"

namespace fs = std::filesystem;

static bool isCodeFile(const fs::path& p) {
    static const std::vector<std::string> exts = {
        ".cpp", ".h", ".hpp", ".cc", ".c", ".py", ".js", ".ts",
        ".java", ".go", ".rs", ".md", ".txt"};
    auto ext = p.extension().string();
    return std::find(exts.begin(), exts.end(), ext) != exts.end();
}

static std::vector<std::string> readLines(const fs::path& path) {
    std::vector<std::string> lines;
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <directory-to-index>\n";
        return 1;
    }

    fs::path root = argv[1];
    if (!fs::exists(root) || !fs::is_directory(root)) {
        std::cerr << "Not a directory: " << root << "\n";
        return 1;
    }

    InvertedIndex index;
    int nextId = 0;

    auto indexStart = std::chrono::steady_clock::now();

    for (const auto& entry : fs::recursive_directory_iterator(root)) {
        if (!entry.is_regular_file()) continue;
        if (!isCodeFile(entry.path())) continue;

        auto lines = readLines(entry.path());
        std::string relPath = fs::relative(entry.path(), root).string();
        Document doc(nextId++, relPath, std::move(lines));
        index.addDocument(doc);
    }

    auto indexEnd = std::chrono::steady_clock::now();
    double indexMs = std::chrono::duration<double, std::milli>(indexEnd - indexStart).count();

    std::cout << "Indexed " << index.numDocuments() << " files in "
              << indexMs << " ms\n";
    std::cout << "Type a query and press enter (empty line to quit).\n";

    Ranker ranker(index);
    std::string queryLine;

    while (true) {
        std::cout << "\nsearch> ";
        if (!std::getline(std::cin, queryLine) || queryLine.empty()) break;

        std::vector<std::string> queryTerms = Tokenizer::tokenizeLine(queryLine);

        auto searchStart = std::chrono::steady_clock::now();
        auto results = ranker.search(queryTerms, 10);
        auto searchEnd = std::chrono::steady_clock::now();
        double searchMs = std::chrono::duration<double, std::milli>(searchEnd - searchStart).count();

        std::cout << "(" << searchMs << " ms)\n";
        if (results.empty()) {
            std::cout << "  no results\n";
        }
        for (const auto& r : results) {
            const Document* doc = index.getDocument(r.docId);
            std::cout << "  " << doc->path << "  (score " << r.score << ", lines: ";
            std::vector<int> sortedLines = r.matchedLines;
            std::sort(sortedLines.begin(), sortedLines.end());
            for (size_t i = 0; i < sortedLines.size() && i < 5; ++i) {
                std::cout << sortedLines[i] << (i + 1 < sortedLines.size() ? "," : "");
            }
            std::cout << ")\n";
        }
    }
    return 0;
}
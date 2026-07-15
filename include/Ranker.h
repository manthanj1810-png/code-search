#pragma once
#include <string>
#include <vector>
#include "InvertedIndex.h"


struct SearchResult {
    int docId;
    double score;
    std::vector<int> matchedLines;  
};

class Ranker {
public:
    explicit Ranker(const InvertedIndex& index) : index_(index) {}

    std::vector<SearchResult> search(const std::vector<std::string>& queryTerms,
                                      int limit = 10) const;

private:
    const InvertedIndex& index_;
};

#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include "Document.h"

struct Posting {
    int docId;
    int termFrequency = 0;
    std::vector<int> lines;
};

class InvertedIndex {
public:
    
    void addDocument(const Document& doc);

    std::vector<Posting> getPostings(const std::string& term) const;

    
    int documentFrequency(const std::string& term) const;

    int numDocuments() const { return static_cast<int>(documents_.size()); }
    const Document* getDocument(int docId) const;

private:
    std::unordered_map<std::string, std::unordered_map<int, Posting>> index_;
    std::unordered_map<int, Document> documents_;
};

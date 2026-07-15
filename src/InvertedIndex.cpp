#include "InvertedIndex.h"
#include "Tokenizer.h"

void InvertedIndex::addDocument(const Document& doc) {
    auto tokens = Tokenizer::tokenizeDocument(doc.lines);

    for (const Token& tok : tokens) {
        auto& postingsForTerm = index_[tok.text];
        auto& posting = postingsForTerm[doc.id];

        posting.docId = doc.id;
        posting.termFrequency += 1;
        posting.lines.push_back(tok.line);
    }

    documents_.emplace(doc.id, doc);
}

std::vector<Posting> InvertedIndex::getPostings(const std::string& term) const {
    std::vector<Posting> result;
    auto it = index_.find(term);
    if (it == index_.end()) return result;

    result.reserve(it->second.size());
    for (const auto& [docId, posting] : it->second) {
        result.push_back(posting);
    }
    return result;
}

int InvertedIndex::documentFrequency(const std::string& term) const {
    auto it = index_.find(term);
    return it == index_.end() ? 0 : static_cast<int>(it->second.size());
}

const Document* InvertedIndex::getDocument(int docId) const {
    auto it = documents_.find(docId);
    return it == documents_.end() ? nullptr : &it->second;
}
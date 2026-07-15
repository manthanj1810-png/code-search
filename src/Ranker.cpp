#include "Ranker.h"
#include <algorithm>
#include <cmath>
#include <unordered_map>

std::vector<SearchResult> Ranker::search(const std::vector<std::string>& queryTerms,
                                          int limit) const {
    std::unordered_map<int, SearchResult> scoreByDoc;

    for (const std::string& term : queryTerms) {
        int df = index_.documentFrequency(term);
        if (df == 0) continue;

        double idf = std::log(static_cast<double>(index_.numDocuments()) / (1.0 + df));

        for (const Posting& p : index_.getPostings(term)) {
            auto& result = scoreByDoc[p.docId];
            result.docId = p.docId;
            result.score += p.termFrequency * idf;
            result.matchedLines.insert(result.matchedLines.end(),
                                        p.lines.begin(), p.lines.end());
        }
    }

    std::vector<SearchResult> results;
    results.reserve(scoreByDoc.size());
    for (auto& [docId, r] : scoreByDoc) {
        results.push_back(std::move(r));
    }

    std::sort(results.begin(), results.end(),
              [](const SearchResult& a, const SearchResult& b) {
                  return a.score > b.score;
              });

    if (static_cast<int>(results.size()) > limit) {
        results.resize(limit);
    }
    return results;
}
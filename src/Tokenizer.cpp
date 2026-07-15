#include "Tokenizer.h"
#include <cctype>

std::vector<std::string> Tokenizer::tokenizeLine(const std::string& line) {
    std::vector<std::string> tokens;
    std::string buffer;

    for (char c : line) {
        if (std::isalnum(static_cast<unsigned char>(c))) {
            buffer += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        } else {
            if (!buffer.empty()) {
                tokens.push_back(buffer);
                buffer.clear();
            }
        }
    }
    // flush whatever's left at end of line (line might not end in punctuation)
    if (!buffer.empty()) {
        tokens.push_back(buffer);
    }

    return tokens;
}

std::vector<Token> Tokenizer::tokenizeDocument(const std::vector<std::string>& lines) {
    std::vector<Token> result;
    for (size_t i = 0; i < lines.size(); ++i) {
        int lineNumber = static_cast<int>(i) + 1;
        for (auto& text : tokenizeLine(lines[i])) {
            result.push_back(Token{std::move(text), lineNumber});
        }
    }
    return result;
}
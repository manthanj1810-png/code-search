#pragma once
#include <string>
#include <vector>


struct Token {
    std::string text;   
    int line;            
};

class Tokenizer {
public:
    
    static std::vector<std::string> tokenizeLine(const std::string& line);
    static std::vector<Token> tokenizeDocument(const std::vector<std::string>& lines);
};

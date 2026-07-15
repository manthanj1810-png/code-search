#pragma once
#include <string>
#include <vector>


struct Document {
    int id;                          
    std::string path;                
    std::vector<std::string> lines;  

    Document(int id_, std::string path_, std::vector<std::string> lines_)
        : id(id_), path(std::move(path_)), lines(std::move(lines_)) {}
};
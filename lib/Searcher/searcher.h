#pragma once

#include <iostream>
#include <filesystem>
#include <unordered_set>
#include <unordered_map>
#include <map>
#include <sstream>
#include <set>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <cmath>
#include <stack>

class Searcher {
private:
    struct FileInfo {
        unsigned long long count_word{};
        std::set<unsigned long long> lines{};
    };
    std::unordered_map<std::string, std::unordered_map<std::string, FileInfo>> words;
    std::unordered_map<std::string, unsigned long long> words_in_files;
    unsigned long long all_files_length{};
    std::string directory{};

    std::unordered_set<std::string> GetPossibleFiles(const std::string& expression);

    std::pair<std::string, std::vector<std::string>> ReformatExpression(const std::string& expression);

    bool CheckRequest(const std::string& word);

    std::multimap<double, std::string, std::greater<double>> RangingFiles(const std::vector<std::string>& words_in_expression, const std::unordered_set<std::string>& possible_files);

    double GetScore(const std::string& file_name, const FileInfo& file_info, unsigned long long dft);
public:

    void ReadFromFile(const std::string& path);

    void SendRequest(const std::string& word);
    
};
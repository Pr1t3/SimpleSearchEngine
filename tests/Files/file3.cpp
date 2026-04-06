#pragma once

#include <iostream>
#include <filesystem>
#include <unordered_set>
#include <unordered_map>
#include <sstream>
#include <set>
#include <string>
#include <algorithm>
#include <fstream>

class Indexer {
private:
    struct FileInfo {
        unsigned long long count_word{};
        std::set<unsigned long long> lines{};
    };
    std::unordered_set<std::string> extensions;
    std::unordered_map<std::string, std::unordered_map<std::string, FileInfo>> words;
    std::unordered_map<std::string, unsigned long long> words_in_files;
    std::string directory;
    unsigned long long count_files{};
    
    void AnalyzeFile(std::fstream& file, const std::string& file_name);
    
    void GetExtensions(const std::string& path_to_extensions);

    std::string WriteInFile(const std::filesystem::path& dir);
public:

    std::string IndexFiles(const std::filesystem::path& dir, const std::string& path_to_extensions);

};
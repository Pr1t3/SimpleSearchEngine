#include "indexer.h"

void Indexer::AnalyzeFile(std::fstream& file, const std::string& file_name) {
    unsigned long long line_num = 1;
    std::string line;
    unsigned long long count_words = 0;
    while(std::getline(file, line)) {
        std::istringstream line_stream(line);
        std::string word;
        while(line_stream >> word){
            std::transform(word.begin(), word.end(), word.begin(), ::tolower);
            ++words[word][file_name].count_word;
            words[word][file_name].lines.insert(line_num);
            ++count_words;
        }
        ++line_num;
    }
    words_in_files[file_name] = count_words;
}

std::string Indexer::IndexFiles(const std::filesystem::path& dir, const std::string& path_to_extensions) {
    GetExtensions(path_to_extensions);
    directory = dir;
    if (!std::filesystem::exists(directory) || !std::filesystem::is_directory(directory)) {
        std::cerr << "Directory does not exist";
        exit(EXIT_FAILURE);
    }

    for (const auto& entry : std::filesystem::recursive_directory_iterator(directory)) {
        if (std::filesystem::is_regular_file(entry.status())) {
            std::string extension = entry.path().extension().string();

            if (extensions.contains(extension)) {
                std::fstream file(entry.path());
                AnalyzeFile(file, std::filesystem::relative(entry.path(), directory));
            }
        }
    }
    return WriteInFile(directory);
}

void Indexer::GetExtensions(const std::string& path_to_extensions) {
    std::fstream file(path_to_extensions);
    if(!file.is_open()) {
        std::cerr << "Something went wrong with extensions";
        exit(EXIT_FAILURE);
    }
    std::string ext;
    while(file >> ext) {
        extensions.insert(ext);
    }
}

std::string Indexer::WriteInFile(const std::filesystem::path& dir) {
    std::string file_name = std::filesystem::current_path().parent_path().parent_path().string() + "indexed_dir.txt";
    std::ofstream file(file_name);
    if(!file.is_open()) {
        std::cerr << "Something went wrong with opening file";
        exit(EXIT_FAILURE);
    }
    file << words.size() << '\n';
    file << dir.string() << '\n';
    for(auto& [word, other] : words) {
        std::string temp = word;
        std::replace(temp.begin(), temp.end(), ' ', '_');
        file << temp << " ";
        for(auto& [x, y] : other) {
            temp = x;
            std::replace(temp.begin(), temp.end(), ' ', '_');
            file << "( "<< temp << " " << y.count_word << " ";
            for(auto& z : y.lines) {
                file << z << " ";
            }
            file << ") ";
        }
        file << '\n';
    }
    for(auto& [x, y] : words_in_files) {
        std::string temp = x;
        std::replace(temp.begin(), temp.end(), ' ', '_');
        file << temp << ' ' << y << '\n';
    }
    return file_name;
}
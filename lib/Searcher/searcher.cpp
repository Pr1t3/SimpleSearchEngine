#include "searcher.h"

std::unordered_set<std::string> Searcher::GetPossibleFiles(const std::string& expression) {
    std::unordered_map<std::string, std::unordered_set<std::string>> result;
    std::istringstream expression_stream(expression);
    std::string cur;
    std::stack<std::string> s;
    while(expression_stream >> cur) {
        if (cur == "AND") {
            std::unordered_set<std::string> temp;
            std::string word1 = s.top();
            s.pop();
            std::string word2 = s.top();
            s.pop();
            for(auto& x : result[word1]) {
                if(words[word2].contains(x)) {
                    temp.insert(x);
                }
            }
            for(auto& x : result[word2]) {
                if(words[word1].contains(x)) {
                    temp.insert(x);
                }
            }
            result[word1+word2] = temp;
            s.push(word1+word2);
        } else if (cur == "OR") {
            std::unordered_set<std::string> temp;
            std::string word1 = s.top();
            s.pop();
            std::string word2 = s.top();
            s.pop();
            for(auto& x : result[word1]) {
                temp.insert(x);
            }
            for(auto& x : result[word2]) {
                temp.insert(x);
            }
            int index = 0;
            while(result.contains(word1+word2 + std::to_string(index))) {
                ++index;
            }
            result[word1+word2+std::to_string(index)] = temp;
            s.push(word1+word2+std::to_string(index));
        } else {
            std::unordered_set<std::string> temp;
            for (auto& [x, y] : words[cur]) {
                temp.insert(x);
            }
            result[cur] = temp;
            s.push(cur);
        }
    }
    return result[s.top()];
}

std::pair<std::string, std::vector<std::string>> Searcher::ReformatExpression(const std::string& expression) {
    std::string new_expression;
    for(unsigned long long i = 0; i < expression.size(); ++i) {
        if(expression[i] == '(') {
            new_expression += "( ";
        } else if (expression[i] == ')') {
            new_expression += " )";
        } else {
            new_expression += expression[i];
        }
    }
    std::stack<std::string> s;
    std::istringstream expression_stream(new_expression);
    std::string result;
    std::string cur;
    std::unordered_map<std::string, unsigned long long> priority;
    priority["AND"] = 2;
    priority["OR"] = 1;
    std::vector<std::string> words_in_expression;
    while(expression_stream >> cur) {
        if(cur != "(" && cur != ")" && cur != "OR" && cur != "AND") {
            std::transform(cur.begin(), cur.end(), cur.begin(), ::tolower);
            result += cur + " ";
            words_in_expression.push_back(cur);
        } else if (cur == "AND" || cur == "OR") {
            while (!s.empty() && priority[s.top()] >= priority[cur]) {
                result += s.top() + " ";
                s.pop();
            }
            s.push(cur);
        } else if (cur == "(") {
            s.push(cur);
        } else if (cur == ")") {
            while(s.top() != "(") {
                result += s.top() + ' ';
                s.pop();
            }
            s.pop();
        }
    }
    while (!s.empty()) {
        result += s.top() + " ";
        s.pop();
    }
    return {result, words_in_expression};
}

bool Searcher::CheckRequest(const std::string& word) {
    unsigned long long cnt_brackets = 0;
    for (unsigned long long i = 0; i < word.size(); ++i) {
        if (word[i] == '(') {
            ++cnt_brackets;
        } else if (word[i] == ')') {
            --cnt_brackets;
            if(cnt_brackets < 0) {
                return false;
            }
        }
    }
    if(cnt_brackets != 0) {
        return false;
    }
    std::istringstream word_stream(word);
    std::string cur;
    std::string prev = "OR";
    while(word_stream >> cur) {
        if (prev == "OR" || prev == "AND") {
            if (cur == "OR" || cur == "AND") {
                return false;
            }
        } else {
            if (cur != "OR" && cur != "AND") {
                return false;
            }
        }
        prev = cur;
    }
    if(cur == "OR" || cur == "AND") {
        return false;
    }
    return true;
}

std::multimap<double, std::string, std::greater<double>> Searcher::RangingFiles(const std::vector<std::string>& words_in_expression, const std::unordered_set<std::string>& possible_files) {
    std::multimap<double, std::string, std::greater<double>> ranked_files;
    std::unordered_map<std::string, double> scores;
    for(auto& word : words_in_expression) {
        for(auto& [x, y] : words[word]) {
            if(!possible_files.contains(x)) {
                continue;
            } 
            scores[x] += GetScore(x, y, words[word].size());
        }
    }
    for(auto& x : possible_files) {
        ranked_files.insert({scores[x], x});
    }
    return ranked_files;
}

double Searcher::GetScore(const std::string& file_name, const FileInfo& file_info, unsigned long long dft) {
    double k = 2.0;
    double b = 0.75;
    double freq = static_cast<double>(file_info.count_word) / words_in_files[file_name];
    double dl_avg = static_cast<double>(all_files_length) / words_in_files.size();
    double idf = log2(static_cast<double>(words_in_files.size() - dft + 0.5) / (dft + 0.5));
    return idf * ((freq * (k + 1)) / (freq + k * (1 - b  + b * (words_in_files[file_name] / dl_avg))));
}

void Searcher::ReadFromFile(const std::string &path)
{
    std::ifstream file(path);
    if(!file.is_open()) {
        std::cerr << "Something went wrong with opening file";
        exit(EXIT_FAILURE);
    }
    unsigned long long size;
    file >> size;
    file >> directory;
    for(unsigned long long i = 0; i < size+1; ++i) {
        std::string line;
        std::getline(file, line);
        std::istringstream line_stream(line);
        std::string new_word;
        bool is_start = true;
        std::string cur_word;
        line_stream >> cur_word;
        std::string cur_file;
        unsigned long long index = 0;
        while(line_stream >> new_word) {
            if(new_word == "(" || new_word == ")") {
                index = 0;
            } else {
                if(index == 0) {
                    cur_file = new_word;
                } else if (index == 1) {
                    words[cur_word][cur_file].count_word = std::stoull(new_word);
                } else {
                    words[cur_word][cur_file].lines.insert(std::stoull(new_word));
                }
                ++index;
            }
        }
    }
    std::string line{};
    while(std::getline(file, line)) {
        std::istringstream line_stream(line);
        std::string file_name;
        std::string count;
        line_stream >> file_name;
        line_stream >> count;
        all_files_length += std::stoull(count);
        words_in_files[file_name] = std::stoull(count);
    }
}

void Searcher::SendRequest(const std::string& expression) {
    std::vector<std::string> list_of_words;
    if (!CheckRequest(expression)) {
        std::cout << "Request is incorrect\n";
    }
    std::pair<std::string, std::vector<std::string>> pair = ReformatExpression(expression);
    auto formated_expression = pair.first;
    auto words_in_expression = pair.second;
    auto possible_files = GetPossibleFiles(formated_expression);
    std::multimap<double, std::string, std::greater<double>> ranked_files = RangingFiles(words_in_expression, possible_files);
    std::cout << "Responses for " << expression << ":\n";
    for(auto& [x, y] : ranked_files) {
        std::cout << directory + '/' + y << '\n' << "You can find it on lines: \n";
        for(auto& word : words_in_expression) {
            if(words[word][y].lines.size() != 0) {
                std::cout << word << ": ";
                for(auto& z : words[word][y].lines) {
                    std::cout << z << ' ';
                }
                std::cout << '\n';
            }
        }
        std::cout << "\n\n";
    }
}
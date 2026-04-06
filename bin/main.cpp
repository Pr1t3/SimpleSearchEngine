#include "../lib/Searcher/searcher.h"
#include "../lib/Indexer/indexer.h"
#include "../lib/ArgParser/ArgParser.h"

int main(int argc, char** argv) {
    ArgumentParser::ArgParser parser("parser");
    parser.AddFlag('i', "indexer").Default(false);
    parser.AddFlag('s', "searcher").Default(false);
    parser.AddStringArgument('d', "dir").Default("");
    parser.AddStringArgument('p', "path").Default("");
    parser.AddStringArgument('r', "request").Default("");
    std::string temp = (std::filesystem::current_path().parent_path().parent_path() / std::filesystem::path("utility/")).string() + "extensions.txt";
    parser.AddStringArgument('e', "extensions").Default(temp.data());
    if(!parser.Parse(argc, argv)){
        std::cerr << "Something went wrong with parsing";
        exit(EXIT_FAILURE);
    }

    if (parser.GetFlag('i')) {
        Indexer indexer;
        std::string path = indexer.IndexFiles(parser.GetStringValue('d'), parser.GetStringValue('e'));
        if (parser.GetFlag('s')) {
            Searcher searcher;
            searcher.ReadFromFile(parser.GetStringValue('p').empty() ? path : parser.GetStringValue('p'));
            searcher.SendRequest(parser.GetStringValue('r'));
        }
    } else if (parser.GetFlag('s')) {
        Searcher searcher;
        searcher.ReadFromFile(parser.GetStringValue('p'));
        searcher.SendRequest(parser.GetStringValue('r'));
    }
}
#include <lib/Searcher/searcher.h>
#include <lib/Indexer/indexer.h>
#include <gtest/gtest.h>

TEST(SearcherEngineTestSuite, IndexDirectoryTest) {
    Indexer indexer;
    EXPECT_NO_THROW(indexer.IndexFiles("/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/tests/Files", "/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/utility/extensions.txt"));
}

TEST(SearcherEngineTestSuite, SearcherTest) {
    Indexer indexer;
    auto p = indexer.IndexFiles("/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/tests/Files", "/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/utility/extensions.txt");
    Searcher searcher;
    searcher.ReadFromFile(p);
    std::ostringstream output;
    std::streambuf* original_cout = std::cout.rdbuf(output.rdbuf());
    searcher.SendRequest("Sudoku");
    std::cout.rdbuf(original_cout);
    std::string answer = "Responses for Sudoku:\n/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/tests/Files/file2.py\nYou can find it on lines: \nsudoku: 1 19 \n\n\n";
    ASSERT_EQ(answer, output.str());
}

TEST(SearcherEngineTestSuite, SearcherTestAND) {
    Indexer indexer;
    auto p = indexer.IndexFiles("/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/tests/Files", "/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/utility/extensions.txt");
    Searcher searcher;
    searcher.ReadFromFile(p);
    std::ostringstream output;
    std::streambuf* original_cout = std::cout.rdbuf(output.rdbuf());
    searcher.SendRequest("#include AND word");
    std::cout.rdbuf(original_cout);
    std::string answer = "Responses for #include AND word:\n/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/tests/Files/file2.py\nYou can find it on lines: \n#include: 2 \nword: 71 \n\n\n";
    ASSERT_EQ(answer, output.str());
}

TEST(SearcherEngineTestSuite, SearcherTestOR) {
    Indexer indexer;
    auto p = indexer.IndexFiles("/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/tests/Files", "/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/utility/extensions.txt");
    Searcher searcher;
    searcher.ReadFromFile(p);
    std::ostringstream output;
    std::streambuf* original_cout = std::cout.rdbuf(output.rdbuf());
    searcher.SendRequest("#include OR Лиана");
    std::cout.rdbuf(original_cout);
    std::string answer = "Responses for #include OR \xD0\x9B\xD0\xB8\xD0\xB0\xD0\xBD\xD0\xB0:\n/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/tests/Files/file1.txt\nYou can find it on lines: \n\xD0\x9B\xD0\xB8\xD0\xB0\xD0\xBD\xD0\xB0: 7 \n\n\n/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/tests/Files/file2.py\nYou can find it on lines: \n#include: 2 \n\n\n/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/tests/Files/file3.cpp\nYou can find it on lines: \n#include: 3 4 5 6 7 8 9 10 11 \n\n\n";
    ASSERT_EQ(answer, output.str());       
}

TEST(SearcherEngineTestSuite, SearcherTestBrackets) {
    Indexer indexer;
    auto p = indexer.IndexFiles("/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/tests/Files", "/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/utility/extensions.txt");
    Searcher searcher;
    searcher.ReadFromFile(p);
    std::ostringstream output;
    std::streambuf* original_cout = std::cout.rdbuf(output.rdbuf());
    searcher.SendRequest("(#include OR Лиана) AND sudoku");
    std::cout.rdbuf(original_cout);
    std::string answer = "Responses for (#include OR \xD0\x9B\xD0\xB8\xD0\xB0\xD0\xBD\xD0\xB0) AND sudoku:\n/home/romap/MainFolder/University/Sem2/Programming/labwork11-Pr1t3/tests/Files/file2.py\nYou can find it on lines: \n#include: 2 \nsudoku: 1 19 \n\n\n";
    ASSERT_EQ(answer, output.str());       
}
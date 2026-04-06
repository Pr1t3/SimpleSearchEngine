cmake_minimum_required(VERSION 3.12)

project(simple_search_engine)


set(CMAKE_CXX_STANDARD 20)
add_subdirectory(lib/ArgParser)
add_subdirectory(lib/Indexer)
add_subdirectory(lib/Searcher)
add_subdirectory(bin)

enable_testing()
add_subdirectory(tests)
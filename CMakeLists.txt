cmake_minimum_required(VERSION 3.10)
project(lib)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_subdirectory(external/xcurses)
find_package(CURL REQUIRED)
find_package(pugixml REQUIRED)

add_executable(lib)
target_sources(lib PRIVATE
  src/arxiv_provider.cc
  src/http_client.cc
  src/notes.cc
  src/search.cc
  src/settings.cc
  src/main.cc
  src/edit.cc
  src/home.cc
  src/shelf.cc
  src/library.cc
  src/interface.cc
)

target_include_directories(lib PRIVATE include)
target_link_libraries(lib PRIVATE CURL::libcurl xcurses::xcurses pugixml::pugixml)

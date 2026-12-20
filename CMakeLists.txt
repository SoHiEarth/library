cmake_minimum_required(VERSION 3.10)
project(lib)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(CURL REQUIRED)
find_package(Curses REQUIRED)
if(Curses_FOUND AND NOT TARGET Curses::Curses)
  add_library(Curses::Curses INTERFACE IMPORTED)
  set_target_properties(
    Curses::Curses
    PROPERTIES
      INTERFACE_LINK_LIBRARIES "${CURSES_LIBRARIES}"
      INTERFACE_INCLUDE_DIRECTORIES "${CURSES_INCLUDE_DIRS}"
  )
endif()

find_package(pugixml REQUIRED)

add_executable(lib)
target_sources(lib PRIVATE
  src/arxiv_provider.cc
  src/jstage_provider.cc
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
target_link_libraries(lib PRIVATE CURL::libcurl Curses::Curses pugixml::pugixml)

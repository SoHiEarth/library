#ifndef LIBRARY_NOTE_H
#define LIBRARY_NOTE_H

#include <chrono>
#include <string>

struct Note {
  std::chrono::system_clock::time_point created;
  std::chrono::system_clock::time_point updated;
  std::string title;
  std::string content;
};

struct PaperNote : public Note {
  std::shared_ptr<struct Paper> paper;
};

#endif // LIBRARY_NOTE_H

#include "library/tabs/notes.h"
#include "library/interface.h"
#include "xcurses.h"

namespace {
std::string TimeFormat(std::chrono::system_clock::time_point time) {
  std::time_t time_t = std::chrono::system_clock::to_time_t(time);
  std::tm tm = *std::localtime(&time_t);
  char buffer[20];
  std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &tm);
  return std::string(buffer);
}
} // namespace

void DrawNotes(Interface &interface, Library &library) {
  auto &global_notes = library.GetNotes();

  std::vector<PaperNote *> paper_notes;
  for (auto &paper : library.GetPapers()) {
    for (auto &note : paper->notes) {
      paper_notes.push_back(&note);
    }
  }

  int line = 0;
  interface.AddText({0, line++}, "Global");
  for (auto &note : global_notes) {
    interface.AddText({0, line}, TimeFormat(note.created));
    interface.AddInput({20, line++}, &note.title, A_BOLD, kTruncate);
    interface.AddInput({4, line++}, &note.content);
  }

  line++;
  interface.AddText({0, line++}, "Paper Notes");
  for (auto &paper : library.GetPapers()) {
    if (paper->notes.empty()) {
      continue;
    }
    interface.AddText({0, line++}, paper->metadata.title);
    for (auto &note : paper->notes) {
      interface.AddText({0, line}, TimeFormat(note.created));
      interface.AddInput({20, line++}, &note.title, A_BOLD, kTruncate);
      interface.AddInput({4, line++}, &note.content);
    }
  }
}

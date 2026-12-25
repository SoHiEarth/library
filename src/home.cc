#include "library/tabs/home.h"
#include "library/interface.h"
#include "library/tabs/edit.h"
#include <ncurses.h>

namespace {
std::shared_ptr<Paper> selected_paper = nullptr;
bool quit_edit = true;

void SetPaper(std::shared_ptr<Paper> paper) {
  selected_paper = paper;
  quit_edit = false;
}

std::string TruncateString(const std::string &str, size_t max_length) {
  if (str.length() <= max_length) {
    return str;
  }
  return str.substr(0, max_length - 3) + "...";
}

std::string FormatAuthors(const std::vector<std::string> &authors) {
  std::string result;
  for (size_t i = 0; i < authors.size(); ++i) {
    result += authors[i];
    if (i < authors.size() - 1) {
      result += ", ";
    }
  }
  return result;
}
} // namespace

void DrawHome(Interface &interface, Library &library, Tab &current_tab) {
  if (selected_paper && !quit_edit) {
    DrawEdit(interface, library, selected_paper, quit_edit);
    return;
  }

  int line = 0;
  interface.AddText({0, line++}, "Welcome Back.", 0);
  interface.AddSeparator(line);
  line++;
  int paper_count = 0;
  for (auto paper : library.GetPapers()) {
    if (paper_count >= 10) {
      interface.AddText({0, line++}, "...", A_DIM);
      break;
    }
    bool open_edit = false;
    interface.AddButton({0, line}, TruncateString(paper->metadata.title, 29),
                        A_BOLD, [paper]() { SetPaper(paper); });
    interface.AddText({30, line++}, FormatAuthors(paper->metadata.authors),
                      A_ITALIC, kTruncate);
    paper_count++;
  }
  interface.AddButton({0, line++}, "[ View All Papers ]", A_BOLD,
                      [&current_tab]() { current_tab = Tab::kShelf; });

  interface.AddSeparator(line++);
  interface.AddText({0, line++}, "Recent Notes", A_BOLD);
  int note_count = 0;
  for (auto &note : library.GetNotes()) {
    if (note_count >= 10) {
      interface.AddText({0, line++}, "...", A_DIM);
      break;
    }
    interface.AddText({0, line++}, TruncateString(note.title, 29), A_BOLD);
    interface.AddText({30, line++}, TruncateString(note.content, 29), A_ITALIC,
                      kTruncate);
    note_count++;
  }
  if (note_count == 0) {
    interface.AddText({0, line++}, "No notes in the global library.", A_DIM);
  }
  interface.AddButton({0, line++}, "[ View All Notes ]", A_BOLD,
                      [&current_tab]() { current_tab = Tab::kNotes; });
}

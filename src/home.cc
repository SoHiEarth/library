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

void DrawHome(Interface &interface, Library &library) {
  if (selected_paper && !quit_edit) {
    DrawEdit(interface, library, selected_paper, quit_edit);
    return;
  }

  int line = 0;
  interface.AddText({0, line}, "Welcome Back.", 0);
  line += 2;
  interface.AddText({0, line}, "Your Shelf", A_BOLD | A_ITALIC);
  interface.AddButton({15, line++}, "[ Add New Paper ]", 0, [&library]() {
    library.AddPaper({});
    SetPaper(library.GetPapers().back());
    quit_edit = false;
  });
  interface.AddSeparator(line);
  line++;
  for (auto paper : library.GetPapers()) {
    bool open_edit = false;
    interface.AddButton({0, line}, TruncateString(paper->metadata.title, 29),
                        A_BOLD, [paper]() { SetPaper(paper); });
    interface.AddText({30, line++}, FormatAuthors(paper->metadata.authors),
                      A_ITALIC);
  }
}

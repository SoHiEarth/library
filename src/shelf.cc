#include "library/tabs/shelf.h"
#include "library/tabs/edit.h"
#include <ncurses.h>

namespace {
std::shared_ptr<Paper> selected_Paper = nullptr;
bool quit_edit = true;

void SetPaper(std::shared_ptr<Paper> Paper) {
  selected_Paper = Paper;
  quit_edit = false;
}

std::string TruncateString(const std::string &str, size_t max_length) {
  if (str.length() <= max_length) {
    return str;
  }
  return str.substr(0, max_length - 3) + "...";
}
} // namespace

std::string FormatToString(PaperFormat format) {
  switch (format) {
  case PaperFormat::Physical:
    return "PHYSICAL";
  case PaperFormat::Local:
    return "LOCAL (PDF)";
  default:
    return "UNKNOWN";
  }
}

void DrawShelf(Interface &interface, Library &library) {
  if (selected_Paper && !quit_edit) {
    DrawEdit(interface, library, selected_Paper, quit_edit);
    return;
  }

  int line = 0;
  interface.AddButton({0, line++}, "[ Add New Paper ]", A_BOLD, [&library]() {
    library.NewPaper("Title Not Set", "Author Not Set");
    SetPaper(library.GetPapers().back());
    quit_edit = false;
  });

  interface.AddSeparator(line++);

  for (auto Paper : library.GetPapers()) {
    interface.AddText({0, line}, "[ " + FormatToString(Paper->format) + " ]");
    interface.AddButton({15, line}, TruncateString(Paper->title, 29), A_BOLD,
                        [Paper]() { SetPaper(Paper); });
    interface.AddText({45, line++}, Paper->author, A_ITALIC);
  }
}

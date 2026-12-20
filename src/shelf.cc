#include "library/tabs/shelf.h"
#include "library/tabs/edit.h"
#include <ncurses.h>

namespace {
std::shared_ptr<Book> selected_book = nullptr;
bool quit_edit = true;

void SetBook(std::shared_ptr<Book> book) {
  selected_book = book;
  quit_edit = false;
}

std::string TruncateString(const std::string &str, size_t max_length) {
  if (str.length() <= max_length) {
    return str;
  }
  return str.substr(0, max_length - 3) + "...";
}
} // namespace

std::string FormatToString(BookFormat format) {
  switch (format) {
  case BookFormat::Physical:
    return "PHYS";
  case BookFormat::Digital:
    return "DIGI";
  default:
    return "UNKNOWN";
  }
}

void DrawShelf(Interface &interface, Library &library) {
  if (selected_book && !quit_edit) {
    DrawEdit(interface, library, selected_book, quit_edit);
    return;
  }

  int line = 0;
  interface.AddButton({0, line++}, "[ Add New Book ]", A_BOLD, [&library]() {
    library.NewBook("Title Not Set", "Author Not Set");
    SetBook(library.GetBooks().back());
    quit_edit = false;
  });

  interface.AddSeparator(line++);

  for (auto book : library.GetBooks()) {
    interface.AddText({0, line}, "[ " + FormatToString(book->format) + " ]");
    interface.AddButton({15, line}, TruncateString(book->title, 29), A_BOLD,
                        [book]() { SetBook(book); });
    interface.AddText({45, line++}, book->author, A_ITALIC);
  }
}

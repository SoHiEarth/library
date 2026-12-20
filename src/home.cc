#include "library/tabs/home.h"
#include "library/interface.h"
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

void DrawHome(Interface &interface, Library &library) {
  if (selected_book && !quit_edit) {
    DrawEdit(interface, library, selected_book, quit_edit);
    return;
  }

  int line = 0;
  interface.AddText({0, line}, "Welcome Back.", 0);
  line += 2;
  interface.AddText({0, line}, "Your Shelf", A_BOLD | A_ITALIC);
  interface.AddButton({15, line++}, "[ Add New Book ]", 0, [&library]() {
    library.NewBook("Title Not Set", "Author Not Set");
    SetBook(library.GetBooks().back());
    quit_edit = false;
  });
  interface.AddSeparator(line);
  line++;
  for (auto book : library.GetBooks()) {
    bool open_edit = false;
    interface.AddButton({0, line}, TruncateString(book->title, 29), A_BOLD,
                        [book]() { SetBook(book); });
    interface.AddText({30, line++}, book->author, A_ITALIC);
  }
}

#include "library/tabs/home.h"
#include "library/interface.h"
#include "library/tabs/edit.h"
#include <ncurses.h>

std::shared_ptr<Book> selected_book = nullptr;
bool quit_edit = true;

void SetBook(std::shared_ptr<Book> book) {
  selected_book = book;
  quit_edit = false;
}

void DrawHome(Interface &interface, Library &library) {
  if (selected_book && !quit_edit) {
    DrawEdit(interface, selected_book, quit_edit);
    return;
  }

  int line = 0;
  interface.AddText({0, line}, "Welcome Back.", 0);
  line += 2;
  interface.AddText({0, line}, "Your Shelf", A_BOLD | A_ITALIC);
  interface.AddButton({15, line++}, "[ Add New Book ]", 0, [&library]() {
    library.NewBook("NewTitle", "NewAuthor");
  });
  interface.AddSeparator(line);
  line++;
  for (auto book : library.GetBooks()) {
    bool open_edit = false;
    interface.AddButton({0, line}, book->title, A_BOLD,
                        [book]() { SetBook(book); });
    interface.AddText({20, line++}, book->author, A_ITALIC);
  }
}

#include "library/tabs/edit.h"
#include <ncurses.h>

void DrawEdit(Interface &interface, Library &library,
              std::shared_ptr<Book> book, bool &quit_edit) {
  int line = 0;
  interface.AddText({0, line}, "Edit Book", A_BOLD);
  line += 2;
  interface.AddText({0, line}, "Title", A_BOLD);
  interface.AddInput({8, line++}, &book->title);
  interface.AddText({0, line}, "Author", A_BOLD);
  interface.AddInput({8, line}, &book->author);
  line += 2;
  interface.AddSeparator(line++);
  interface.AddButton({0, line}, "Quit", A_BOLD, [book, &quit_edit]() {
    book->book_node.attribute("title").set_value(book->title.c_str());
    book->book_node.attribute("author").set_value(book->author.c_str());
    quit_edit = true;
  });
  interface.AddButton({10, line}, "Delete", A_BOLD,
                      [&library, book, &quit_edit]() {
                        library.RemoveBook(book);
                        quit_edit = true;
                      });
}

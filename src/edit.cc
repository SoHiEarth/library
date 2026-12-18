#include "library/tabs/edit.h"
#include <ncurses.h>

void DrawEdit(Interface &interface, std::shared_ptr<Book> book,
              bool &quit_edit) {
  int line = 0;
  interface.AddText({0, line++}, "Edit Book", A_BOLD);
  interface.AddText({0, line}, "Title", A_BOLD);
  interface.AddInput({0, line++}, &book->title);
  interface.AddText({0, line}, "Author", A_BOLD);
  interface.AddInput({0, line++}, &book->author);
  interface.AddSeparator(line++);
  interface.AddButton({0, line}, "Quit", A_BOLD,
                      [&quit_edit]() { quit_edit = true; });
}

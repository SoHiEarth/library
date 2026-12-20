#include "library/tabs/edit.h"
#include <ncurses.h>

void DrawEdit(Interface &interface, Library &library,
              std::shared_ptr<Paper> paper, bool &quit_edit) {
  int line = 0;
  interface.AddText({0, line}, "Edit paper", A_BOLD);
  line += 2;
  interface.AddText({0, line}, "Title", A_BOLD);
  interface.AddInput({8, line++}, &paper->title);
  interface.AddText({0, line}, "Author", A_BOLD);
  interface.AddInput({8, line}, &paper->author);
  line += 2;
  interface.AddSeparator(line++);
  interface.AddButton({0, line}, "Finish", A_BOLD, [paper, &quit_edit]() {
    paper->paper_node.attribute("title").set_value(paper->title.c_str());
    paper->paper_node.attribute("author").set_value(paper->author.c_str());
    quit_edit = true;
  });
  interface.AddButton({10, line}, "Remove", A_BOLD,
                      [&library, paper, &quit_edit]() {
                        library.RemovePaper(paper);
                        quit_edit = true;
                      });
}

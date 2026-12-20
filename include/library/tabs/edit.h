#ifndef LIBRARY_TABS_EDIT_H
#define LIBRARY_TABS_EDIT_H

#include "library/interface.h"
#include "library/library.h"

void DrawEdit(Interface &interface, Library &library,
              std::shared_ptr<Book> book, bool &quit_edit);

#endif // LIBRARY_TABS_EDIT_H

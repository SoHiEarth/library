#include "library/tabs/settings.h"
#include "library/interface.h"
#include <ncurses.h>

void DrawSettings(Interface &interface, InterfaceSettings &interface_settings) {
  int line = 0;
  interface.AddText({0, line++}, "Settings", A_BOLD);
  interface.AddSeparator(line);
  interface.AddText({0, line++}, "Interface Settings", A_BOLD);
  interface.AddText({0, line++}, "Left Padding:");
  interface.AddInput({15, line++}, &interface_settings.left_padding);
  interface.AddText({0, line++}, "Right Padding:");
  interface.AddInput({15, line++}, &interface_settings.right_padding);
  interface.AddText({0, line++}, "Top Padding:");
  interface.AddInput({15, line++}, &interface_settings.top_padding);
}

#include "library/interface.h"
#include "ncurses.h"
#include <format>

namespace {
std::string TruncateString(const std::string &str, size_t max_length) {
  if (str.length() <= max_length) {
    return str;
  }
  return str.substr(0, max_length - 3) + "...";
}
} // namespace

void InputText(Button *button, std::string *text,
               const std::function<void()> &callback) {
  if (button) {
    if (button->flags & kReplaceDefaultText) {
      *text = "";
    }
  }
  while (true) {
    auto ch = getch();
    if (ch == '\n')
      return;
    else if (ch == KEY_BACKSPACE) {
      if (!text->empty()) {
        text->pop_back();
      }
    } else if (ch >= 0 && ch <= 255 &&
               std::isprint(static_cast<unsigned char>(ch))) {
      *text += static_cast<char>(ch);
    }
    button->text = *text;
    if (callback) {
      callback();
    }
  }
}

void Interface::AddText(Position position, std::string text, int style,
                        int flags) {
  content_.push_back(std::make_shared<Text>(position, text, style, flags));
}

void Interface::AddButton(Position position, std::string text, int style,
                          const std::function<void()> &func, int flags,
                          const std::function<std::string()> &set_func) {
  auto button_object =
      std::make_shared<Button>(position, text, style, func, flags, set_func);
  content_.push_back(button_object);
  buttons_.push_back(button_object);
}

void Interface::AddInput(Position position, std::string *text, int style,
                         int flags) {
  auto button =
      std::make_shared<Button>(position, *text, style, nullptr, flags);
  button->func = [button, text, this]() {
    InputText(button.get(), text, [this]() { this->Draw(); });
  };
  content_.push_back(button);
  buttons_.push_back(button);
}

void Interface::AddInput(Position position, int *value, int style, int flags) {
  auto button = std::make_shared<Button>(position, std::to_string(*value),
                                         style, nullptr, flags);
  button->func = [button, value, this]() {
    std::string input_str = button->text;
    InputText(button.get(), &input_str, [this]() { this->Draw(); });
    try {
      *value = std::stoi(input_str);
    } catch (const std::invalid_argument &) {
      button->text = std::to_string(*value); // Reset to previous value
    } catch (const std::out_of_range &) {
      button->text = std::to_string(*value); // Reset to previous value
    }
  };
  content_.push_back(button);
  buttons_.push_back(button);
}

void Interface::AddSeparator(int y, std::string separator, int flags) {
  for (int i = 0; i < COLS; i++) {
    content_.push_back(
        std::make_shared<Text>(Position(i, y), separator, 0, flags));
  }
}

void Interface::HandleInput(int ch) {
  if (ch == KEY_UP) {
    selected--;
  } else if (ch == KEY_DOWN) {
    selected++;
  } else if (ch == KEY_LEFT) {
    selected--;
  } else if (ch == KEY_RIGHT) {
    selected++;
  }

  selected = std::clamp(selected, 0, static_cast<int>(buttons_.size()) - 1);

  if (ch == '\n') {
    auto current_button = buttons_.at(selected);
    if (current_button) {
      try {
        if (current_button->func)
          current_button->func();
        if (current_button->set_func)
          current_button->text = current_button->set_func();
      } catch (const std::exception &e) {
        move(LINES - 1, 0);
        clrtoeol();
        mvaddstr(LINES - 1, 0, std::format("Error: {}", e.what()).c_str());
        getch();
      }
    }
  }
}

void Interface::DrawTabBar(Tab &current_tab) {
  if (!settings.simple_tab_bar)
    AddSeparator(0, "─", kIgnoreSettings);
  AddButton(
      {1, 1}, "Home", (current_tab == Tab::kHome) ? A_BOLD : 0,
      [&current_tab] { current_tab = Tab::kHome; }, kIgnoreSettings);
  AddButton(
      {6, 1}, "Shelf", (current_tab == Tab::kShelf) ? A_BOLD : 0,
      [&current_tab] { current_tab = Tab::kShelf; }, kIgnoreSettings);
  AddButton(
      {12, 1}, "Search", (current_tab == Tab::kSearch) ? A_BOLD : 0,
      [&current_tab] { current_tab = Tab::kSearch; }, kIgnoreSettings);
  AddButton(
      {19, 1}, "Notes", (current_tab == Tab::kNotes) ? A_BOLD : 0,
      [&current_tab] { current_tab = Tab::kNotes; }, kIgnoreSettings);
  AddButton(
      {25, 1}, "Settings", (current_tab == Tab::kSettings) ? A_BOLD : 0,
      [&current_tab] { current_tab = Tab::kSettings; }, kIgnoreSettings);
  if (!settings.simple_tab_bar)
    AddSeparator(2, "─", kIgnoreSettings);
}

int scroll_offset = 0;
void Interface::Draw() {
  clear();
  std::shared_ptr<Button> current_button;
  if (!buttons_.empty()) {
    selected = std::clamp(selected, 0, static_cast<int>(buttons_.size()) - 1);
    current_button = buttons_.at(selected);
    int y = current_button->position.y + settings.top_padding - scroll_offset;
    if (y < settings.top_padding) {
      scroll_offset -= settings.top_padding - y;
    } else if (y >= LINES - 1) {
      scroll_offset += y - (LINES - 2);
    }
    scroll_offset = std::max(0, scroll_offset);
  }

  if (current_button)
    current_button->style |= A_REVERSE;

  for (const auto text : content_) {
    bool ignore_settings = text->flags & kIgnoreSettings;
    bool force_right_align = text->flags & kForceRightAlign;
    bool truncate = text->flags & kTruncate;
    if (text->position.y < 0 || text->position.y > LINES ||
        text->position.x < 0 || text->position.x > COLS) {
      continue;
    }
    attron(text->style);
    int y_position = text->position.y - scroll_offset;
    int x_position = text->position.x;
    if (!ignore_settings) {
      y_position += settings.top_padding;
      x_position += settings.left_padding;
    }
    if (force_right_align) {
      int right_padding = ignore_settings ? 0 : settings.right_padding;
      x_position = COLS - text->text.length() - right_padding;
    }
    if (truncate && !ignore_settings) {
      int available_width = COLS - x_position - settings.right_padding;
      std::string truncated_text = TruncateString(text->text, available_width);
      mvaddstr(y_position, x_position, truncated_text.c_str());
    } else {
      mvaddstr(y_position, x_position, text->text.c_str());
    }
    attroff(text->style);
  }
  if (current_button)
    current_button->style &= ~A_REVERSE;
  mvaddstr(LINES - 1, 0,
           "Use arrow keys to navigate, Enter to select. Press 'q' to quit.");
}

void Interface::Reset() {
  content_.clear();
  buttons_.clear();
}

InterfaceSettings &Interface::GetSettings() { return settings; }

void Interface::SetSettings(InterfaceSettings settings_) {
  settings = settings_;
}

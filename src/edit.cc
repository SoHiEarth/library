#include "library/tabs/edit.h"
#include "library/interface.h"
#include <filesystem>
#include <ncurses.h>
#include <sys/wait.h>
#include <unistd.h>

constexpr int value_margin = 15;

namespace {
void OpenPDF(const char *filePath) {
#ifdef __APPLE__
  const char *opener = "open";
#else
  const char *opener = "xdg-open";
#endif
  pid_t pid = fork();
  if (pid == 0) {
    execlp(opener, opener, filePath, (char *)nullptr);
    _exit(127);
  }
}

std::string FormatTimePoint(const std::chrono::system_clock::time_point &tp) {
  std::time_t time = std::chrono::system_clock::to_time_t(tp);
  char buffer[100];
  std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S",
                std::localtime(&time));
  return std::string(buffer);
}

std::string TruncateString(const std::string &str, size_t max_length) {
  if (str.length() <= max_length) {
    return str;
  }
  return str.substr(0, max_length - 3) + "...";
}
} // namespace

void DrawEdit(Interface &interface, Library &library,
              std::shared_ptr<Paper> paper, bool &quit_edit) {
  int line = 0;
  interface.AddText({0, line}, "Edit Paper", A_BOLD);

  line += 2;
  interface.AddText({0, line++}, "Metadata", A_BOLD);
  interface.AddText({0, line}, "Title", A_BOLD);
  interface.AddInput({value_margin, line++}, &paper->metadata.title);

  interface.AddText({0, line}, "Authors", A_BOLD);
  if (paper->metadata.authors.empty()) {
    interface.AddText({value_margin, line++}, "(No authors)", A_DIM);
  }
  for (auto &author : paper->metadata.authors) {
    interface.AddInput({value_margin, line++}, &author);
  }
  interface.AddButton(
      {value_margin, line}, "[ Add Author ]", A_BOLD,
      [paper]() { paper->metadata.authors.push_back("Author Not Set"); });
  interface.AddButton({value_margin * 2, line++}, "[ Remove Author ]", A_BOLD,
                      [paper]() {
                        if (!paper->metadata.authors.empty()) {
                          paper->metadata.authors.pop_back();
                        }
                      });

  interface.AddText({0, line}, "Abstract", A_BOLD);
  if (!paper->metadata.abstract.has_value()) {
    interface.AddButton({value_margin, line++}, "[ Add Abstract ]", A_BOLD,
                        [paper]() { paper->metadata.abstract = ""; });
  } else {
    interface.AddInput({value_margin, line++},
                       &paper->metadata.abstract.value(), 0, kTruncate);
  }

  interface.AddText({0, line}, "Published", A_BOLD);
  if (!paper->metadata.published.has_value()) {
    interface.AddButton(
        {value_margin, line++}, "[ Add Published Date ]", A_BOLD, [paper]() {
          paper->metadata.published = std::chrono::system_clock::now();
        });
  } else {
    // TODO: Make a date picker or something for this
    std::string published_str =
        FormatTimePoint(paper->metadata.published.value());
    interface.AddText({value_margin, line++}, published_str, 0, kTruncate);
  }

  interface.AddText({0, line}, "Updated", A_BOLD);
  if (!paper->metadata.updated.has_value()) {
    interface.AddButton(
        {value_margin, line++}, "[ Add Updated Date ]", A_BOLD, [paper]() {
          paper->metadata.updated = std::chrono::system_clock::now();
        });
  } else {
    // TODO: Same here
    std::string updated_str = FormatTimePoint(paper->metadata.updated.value());
    interface.AddText({value_margin, line++}, updated_str, 0, kTruncate);
  }

  line += 2;
  interface.AddText({0, line++}, "Provider Data", A_BOLD);
  if (!paper->provider_data.has_value()) {
    interface.AddButton({0, line++}, "[ Add Provider Data ]", A_BOLD,
                        [paper]() { paper->provider_data = ProviderData{}; });
  } else {
    interface.AddText({0, line}, "DOI", A_BOLD);
    if (paper->provider_data->doi.empty()) {
      interface.AddButton({value_margin, line++}, "[ Add DOI ]", A_BOLD,
                          [paper]() { paper->provider_data->doi = ""; });
    } else {
      interface.AddInput({value_margin, line++}, &paper->provider_data->doi);
    }

    interface.AddText({0, line}, "PDF URL", A_BOLD);
    if (paper->provider_data->pdf_url.empty()) {
      interface.AddButton({value_margin, line++}, "[ Add PDF URL ]", A_BOLD,
                          [paper]() { paper->provider_data->pdf_url = ""; });
    } else {
      interface.AddInput({value_margin, line++},
                         &paper->provider_data->pdf_url);
    }

    interface.AddText({0, line}, "Abstract URL", A_BOLD);
    if (paper->provider_data->abstract_url.empty()) {
      interface.AddButton(
          {value_margin, line++}, "[ Add Abstract URL ]", A_BOLD,
          [paper]() { paper->provider_data->abstract_url = ""; });
    } else {
      interface.AddInput({value_margin, line++},
                         &paper->provider_data->abstract_url);
    }
  }

  line += 2;
  interface.AddText({0, line}, "Local PDF Path", A_BOLD);
  if (!paper->local_pdf_path.has_value()) {
    interface.AddButton(
        {value_margin, line}, "[ Add Path ]", A_BOLD,
        [paper]() { paper->local_pdf_path = std::filesystem::path{}; });
    if (paper->provider_data.has_value() &&
        !paper->provider_data->pdf_url.empty()) {
      interface.AddButton(
          {value_margin * 2, line++}, "[ Download PDF ]", A_BOLD, [paper]() {
            std::string url = paper->provider_data->pdf_url;
            std::string filename = url.substr(url.find_last_of('/') + 1);
            if (!std::filesystem::exists("pdfs")) {
              std::filesystem::create_directory("pdfs");
            }
            std::filesystem::path download_path =
                std::filesystem::current_path() / "pdfs" / filename;
            std::string command =
                "curl -L -o \"" + download_path.string() + "\" \"" + url + "\"";
            int result = system(command.c_str());
            if (result == 0) {
              paper->local_pdf_path = download_path;
            }
          });
    }
  } else {
    interface.AddInput({value_margin, line++}, &paper->local_pdf_path.value());
    if (!std::filesystem::exists(paper->local_pdf_path.value())) {
      interface.AddText({value_margin, line++}, "(File does not exist)", A_DIM);
      if (paper->provider_data.has_value() &&
          !paper->provider_data->pdf_url.empty()) {
        interface.AddButton(
            {value_margin, line++}, "[ Download PDF ]", A_BOLD, [paper]() {
              std::string url = paper->provider_data->pdf_url;
              std::string filename = url.substr(url.find_last_of('/') + 1);
              if (!std::filesystem::exists("pdfs")) {
                std::filesystem::create_directory("pdfs");
              }
              std::filesystem::path download_path =
                  std::filesystem::current_path() / "pdfs" / filename;
              std::string command = "curl -L -o \"" + download_path.string() +
                                    "\" \"" + url + "\"";
              int result = system(command.c_str());
              if (result == 0) {
                paper->local_pdf_path = download_path;
              }
            });
      }
    } else if (!std::filesystem::is_regular_file(
                   paper->local_pdf_path.value())) {
      interface.AddText({value_margin, line++}, "(Not a regular file)", A_DIM);
    } else {
      interface.AddText({value_margin, line++}, "(File exists)", A_DIM);
    }
    if (std::filesystem::exists(paper->local_pdf_path.value()) &&
        std::filesystem::is_regular_file(paper->local_pdf_path.value())) {
      interface.AddButton(
          {value_margin, line++}, "[ Open PDF ]", A_BOLD,
          [paper]() { OpenPDF(paper->local_pdf_path.value().c_str()); });
    }
  }

  line += 2;
  interface.AddText({0, line++}, "Sorting", A_BOLD);
  interface.AddText({0, line}, "Tags", A_BOLD);
  for (auto &tag : paper->tags) {
    interface.AddInput({value_margin, line++}, &tag);
  }
  if (paper->tags.empty()) {
    interface.AddText({value_margin, line++}, "(No tags)", A_DIM);
  }
  interface.AddButton({value_margin, line}, "[ Add Tag ]", A_BOLD,
                      [paper]() { paper->tags.push_back("Tag Not Set"); });
  interface.AddButton({value_margin * 2, line++}, "[ Remove Tag ]", A_BOLD,
                      [paper]() {
                        if (!paper->tags.empty()) {
                          paper->tags.pop_back();
                        }
                      });
  interface.AddText({0, line}, "Notes", A_BOLD);
  for (auto &note : paper->notes) {
    interface.AddInput({value_margin, line++}, &note.title, A_BOLD, kTruncate);
    interface.AddInput({value_margin * 2, line++}, &note.content, 0, kTruncate);
  }
  if (paper->notes.empty()) {
    interface.AddText({value_margin, line++}, "(No notes)", A_DIM);
  }
  interface.AddButton({value_margin, line}, "[ Add Note ]", A_BOLD,
                      [paper]() { paper->notes.push_back({}); });
  interface.AddButton({value_margin * 2, line++}, "[ Remove Note ]", A_BOLD,
                      [paper]() {
                        if (!paper->notes.empty()) {
                          paper->notes.pop_back();
                        }
                      });

  line += 2;
  interface.AddSeparator(line++);
  interface.AddButton({0, line}, "[ Finish ]", A_BOLD,
                      [paper, &quit_edit]() { quit_edit = true; });
  interface.AddButton({value_margin, line}, "[ Remove ]", A_BOLD,
                      [&library, paper, &quit_edit]() {
                        library.RemovePaper(paper);
                        quit_edit = true;
                      });
}

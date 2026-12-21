#ifndef LIBRARY_BOOK_H
#define LIBRARY_BOOK_H

#include "library/note.h"
#include <chrono>
#include <filesystem>
#include <optional>
#include <pugixml.hpp>
#include <vector>

enum class PaperFormat {
  Unknown,
  Local,
  arXiv,
};

struct Metadata {
  std::string title = "Default Title";
  std::vector<std::string> authors = {};
  std::optional<std::string> abstract;
  std::optional<std::chrono::system_clock::time_point> published;
  std::optional<std::chrono::system_clock::time_point> updated;
};

struct ProviderData {
  std::string doi;
  std::string pdf_url;
  std::string abstract_url;
};

struct Paper {
  PaperFormat format = PaperFormat::Unknown;

  Metadata metadata{};
  std::optional<ProviderData> provider_data;
  std::optional<std::string> local_pdf_path;

  // sorting
  std::vector<std::string> tags{};
  std::vector<PaperNote> notes{};

  Paper() = default;
  // TODO: Consider using DOI for more accurate comparison.
  bool operator==(const Paper &paper_) const {
    return ((metadata.title == paper_.metadata.title) &&
            (metadata.authors == paper_.metadata.authors));
  }
};

#endif // LIBRARY_BOOK_H

#ifndef LIBRARY_LIBRARY_H
#define LIBRARY_LIBRARY_H

#include "library/paper.h"
#include <pugixml.hpp>

struct AddPaperOptions {
  PaperFormat format = PaperFormat::Unknown;
  Metadata metadata{};
  std::optional<ProviderData> provider_data;
  std::optional<std::filesystem::path> local_pdf_path;
};

class Library {
private:
  std::vector<std::shared_ptr<Paper>> papers_;

public:
  std::vector<std::shared_ptr<Paper>> &GetPapers();
  bool ContainsPaper(const std::string &doi);
  void AddPaper(const AddPaperOptions &options);
  void RemovePaper(std::shared_ptr<Paper> paper);
  Library();
  ~Library();
};

#endif // LIBRARY_LIBRARY_H

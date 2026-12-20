#ifndef LIBRARY_LIBRARY_H
#define LIBRARY_LIBRARY_H

#include <filesystem>
#include <memory>
#include <pugixml.hpp>
#include <vector>

constexpr std::string library_path = "library.xml";

enum class PaperFormat {
  Physical,
  Local,
  arXiv,
  DOI,
};

struct Paper {
  pugi::xml_node paper_node;
  PaperFormat format = PaperFormat::Physical;
  std::string title;
  std::string author;

  Paper() = default;
  Paper(std::string title_, std::string author_)
      : title(title_), author(author_) {}

  bool operator==(const Paper &paper_) const {
    return (title == paper_.title) && (author == paper_.author);
  }
};

struct LocalPaper : public Paper {
  PaperFormat format = PaperFormat::Local;
  std::filesystem::path document_path;
};

class Library {
private:
  pugi::xml_document doc;
  pugi::xml_node library_node;
  pugi::xml_node papers_node;
  std::vector<std::shared_ptr<Paper>> papers_;

public:
  std::vector<std::shared_ptr<Paper>> &GetPapers();
  void AddPaper(std::shared_ptr<Paper> paper);
  void NewPaper(std::string title, std::string author);
  void RemovePaper(std::shared_ptr<Paper> paper);
  Library();
  ~Library();
};

#endif // LIBRARY_LIBRARY_H

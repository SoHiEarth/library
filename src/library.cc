#include "library/library.h"

std::vector<std::shared_ptr<Paper>> &Library::GetPapers() { return papers_; }

void Library::AddPaper(std::shared_ptr<Paper> paper) {
  auto paper_node = papers_node.append_child("paper");
  paper_node.append_attribute("title") = paper->title.c_str();
  paper_node.append_attribute("author") = paper->author.c_str();
  papers_.push_back(paper);
  papers_.back()->paper_node = paper_node;
  doc.save_file(library_path.c_str());
}

void Library::NewPaper(std::string title, std::string author) {
  auto paper_node = papers_node.append_child("paper");
  paper_node.append_attribute("title") = title.c_str();
  paper_node.append_attribute("author") = author.c_str();
  papers_.push_back(std::make_shared<Paper>(title, author));
  papers_.back()->paper_node = paper_node;
  doc.save_file(library_path.c_str());
}

void Library::RemovePaper(std::shared_ptr<Paper> paper) {
  papers_node.remove_child(paper->paper_node);
  std::erase(papers_, paper);
  doc.save_file(library_path.c_str());
}

Library::Library() {
  if (!std::filesystem::exists(library_path)) {
    auto library_node = doc.append_child("library");
    library_node.append_child("papers");
    doc.save_file(library_path.c_str());
  }

  auto result = doc.load_file(library_path.c_str());
  if (!result) {
    throw std::runtime_error("Failed to load library.xml");
  }

  library_node = doc.child("library");
  papers_node = library_node.child("papers");
  for (auto paper_node : papers_node.children("paper")) {
    papers_.push_back(
        std::make_shared<Paper>(paper_node.attribute("title").as_string(),
                                paper_node.attribute("author").as_string()));
    papers_.back()->paper_node = paper_node;
  }
}

Library::~Library() { doc.save_file(library_path.c_str()); }

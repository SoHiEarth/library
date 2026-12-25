#include "library/library.h"

constexpr std::string library_path = "library.xml";

std::vector<std::shared_ptr<Paper>> &Library::GetPapers() { return papers_; }

void Library::AddPaper(const AddPaperOptions &options) {
  auto new_paper = std::make_shared<Paper>();
  new_paper->format = options.format;
  new_paper->metadata = options.metadata;
  new_paper->provider_data = options.provider_data;
  new_paper->local_pdf_path = options.local_pdf_path;
  papers_.push_back(new_paper);
}

bool Library::ContainsPaper(const std::string &doi) {
  for (const auto &paper : papers_) {
    if (paper->provider_data && paper->provider_data->doi == doi) {
      return true;
    }
  }
  return false;
}

void Library::RemovePaper(std::shared_ptr<Paper> paper) {
  std::erase(papers_, paper);
}

std::vector<Note> &Library::GetNotes() { return notes_; }

void Library::AddNote(std::string title, std::string content) {
  notes_.push_back(Note{
      std::chrono::system_clock::now(),
      std::chrono::system_clock::now(),
      title,
      content,
  });
}

void Library::RemoveNote(const Note &note) {
  std::erase_if(notes_, [&](const Note &n) {
    return n.created == note.created && n.title == note.title &&
           n.content == note.content;
  });
}

Library::Library() {
  pugi::xml_document doc;
  if (!std::filesystem::exists(library_path)) {
    auto library_node = doc.append_child("library");
    library_node.append_child("papers");
    if (!doc.save_file(library_path.c_str())) {
      throw std::runtime_error("Failed to save library.xml");
    }
  } else {
    auto result = doc.load_file(library_path.c_str());
    if (!result) {
      throw std::runtime_error("Failed to load library.xml");
    }
  }

  auto library_node = doc.child("library");
  auto papers_node = library_node.child("papers");
  for (auto paper_node : papers_node.children("paper")) {
    auto paper = std::make_shared<Paper>();
    paper->format =
        static_cast<PaperFormat>(paper_node.attribute("format").as_int());
    paper->metadata.title = paper_node.attribute("title").as_string();

    auto authors_node = paper_node.child("authors");
    for (auto author_node : authors_node.children("author")) {
      paper->metadata.authors.push_back(author_node.text().as_string());
    }

    if (paper_node.child("abstract")) {
      paper->metadata.abstract =
          paper_node.child("abstract").text().as_string();
    }

    if (paper_node.child("published")) {
      paper->metadata.published = std::chrono::system_clock::from_time_t(
          std::stoll(paper_node.child("published").text().as_string()));
    }

    if (paper_node.child("updated")) {
      paper->metadata.updated = std::chrono::system_clock::from_time_t(
          std::stoll(paper_node.child("updated").text().as_string()));
    }

    if (paper_node.child("provider_data")) {
      ProviderData provider_data;
      provider_data.doi =
          paper_node.child("provider_data").child("doi").text().as_string();
      provider_data.pdf_url =
          paper_node.child("provider_data").child("pdf_url").text().as_string();
      provider_data.abstract_url = paper_node.child("provider_data")
                                       .child("abstract_url")
                                       .text()
                                       .as_string();
      paper->provider_data = provider_data;
    }

    if (paper_node.child("local_pdf_path")) {
      paper->local_pdf_path =
          paper_node.child("local_pdf_path").text().as_string();
    }

    if (paper_node.child("tags")) {
      for (auto tag_node : paper_node.child("tags").children("tag")) {
        paper->tags.push_back(tag_node.text().as_string());
      }
    }

    if (paper_node.child("notes")) {
      for (auto note_node : paper_node.child("notes").children("note")) {
        paper->notes.push_back(PaperNote{
            std::chrono::system_clock::from_time_t(
                std::stoll(note_node.attribute("created").as_string())),
            std::chrono::system_clock::from_time_t(
                std::stoll(note_node.attribute("updated").as_string())),
            note_node.attribute("title").as_string(),
            note_node.attribute("content").as_string(), paper});
      }
    }
    papers_.push_back(paper);
  }
}

Library::~Library() {
  pugi::xml_document doc;
  auto library_node = doc.append_child("library");
  auto papers_node = library_node.append_child("papers");
  for (const auto &paper : papers_) {
    auto paper_node = papers_node.append_child("paper");
    paper_node.append_attribute("format") = static_cast<int>(paper->format);
    paper_node.append_attribute("title") = paper->metadata.title.c_str();
    auto authors_node = paper_node.append_child("authors");
    for (const auto &author : paper->metadata.authors) {
      auto author_node = authors_node.append_child("author");
      author_node.append_child(pugi::node_pcdata).set_value(author.c_str());
    }

    if (paper->metadata.abstract) {
      auto abstract_node = paper_node.append_child("abstract");
      abstract_node.append_child(pugi::node_pcdata)
          .set_value(paper->metadata.abstract->c_str());
    }

    if (paper->metadata.published) {
      auto published_node = paper_node.append_child("published");
      published_node.append_child(pugi::node_pcdata)
          .set_value(std::to_string(std::chrono::system_clock::to_time_t(
                                        *paper->metadata.published))
                         .c_str());
    }

    if (paper->metadata.updated) {
      auto updated_node = paper_node.append_child("updated");
      updated_node.append_child(pugi::node_pcdata)
          .set_value(std::to_string(std::chrono::system_clock::to_time_t(
                                        *paper->metadata.updated))
                         .c_str());
    }

    if (paper->provider_data) {
      auto provider_data_node = paper_node.append_child("provider_data");
      auto doi_node = provider_data_node.append_child("doi");
      doi_node.append_child(pugi::node_pcdata)
          .set_value(paper->provider_data->doi.c_str());
      auto pdf_url_node = provider_data_node.append_child("pdf_url");
      pdf_url_node.append_child(pugi::node_pcdata)
          .set_value(paper->provider_data->pdf_url.c_str());
      auto abstract_url_node = provider_data_node.append_child("abstract_url");
      abstract_url_node.append_child(pugi::node_pcdata)
          .set_value(paper->provider_data->abstract_url.c_str());
    }

    if (paper->local_pdf_path) {
      auto local_pdf_path_node = paper_node.append_child("local_pdf_path");
      local_pdf_path_node.append_child(pugi::node_pcdata)
          .set_value(paper->local_pdf_path->c_str());
    }

    if (!paper->tags.empty()) {
      auto tags_node = paper_node.append_child("tags");
      for (const auto &tag : paper->tags) {
        auto tag_node = tags_node.append_child("tag");
        tag_node.append_child(pugi::node_pcdata).set_value(tag.c_str());
      }
    }

    if (!paper->notes.empty()) {
      auto notes_node = paper_node.append_child("notes");
      for (const auto &note : paper->notes) {
        auto note_node = notes_node.append_child("note");
        note_node.append_attribute("created") =
            std::to_string(std::chrono::system_clock::to_time_t(note.created))
                .c_str();
        note_node.append_attribute("updated") =
            std::to_string(std::chrono::system_clock::to_time_t(note.updated))
                .c_str();
        note_node.append_attribute("title") = note.title.c_str();
        note_node.append_attribute("content") = note.content.c_str();
      }
    }
  }
  doc.save_file(library_path.c_str());
}

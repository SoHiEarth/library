#include "library/http_client.h"
#include "library/library.h"
#include "library/providers/arxiv.h"
#include <ctime>
#include <iomanip>
#include <sstream>

std::optional<std::chrono::system_clock::time_point>
ParseISO8601(const std::string &date) {
  std::tm tm = {};
  std::istringstream ss(date);
  ss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%SZ");
  if (ss.fail())
    return std::nullopt;
  return std::chrono::system_clock::from_time_t(timegm(&tm));
}

std::string ArxivProvider::name() const { return "arxiv"; }

std::vector<Paper> ArxivProvider::search(const std::string &query,
                                         int result_count) {
  std::string url = "http://export.arxiv.org/api/query?search_query="
                    "all:" +
                    HttpEscape(query) +
                    "&start=0&max_results=" + std::to_string(result_count);
  std::string response = HttpGet(url);
  pugi::xml_document doc;
  if (!doc.load_string(response.c_str())) {
    throw std::runtime_error("Failed to parse XML response from arXiv");
  }

  std::vector<Paper> papers;
  for (auto entry_node : doc.child("feed").children("entry")) {
    Paper paper;
    paper.format = PaperFormat::arXiv;
    paper.metadata.title = entry_node.child("title").text().as_string();
    for (auto author_node : entry_node.children("author")) {
      paper.metadata.authors.push_back(
          author_node.child("name").text().as_string());
    }
    paper.metadata.abstract = entry_node.child("summary").text().as_string();
    paper.metadata.published =
        ParseISO8601(entry_node.child("published").text().as_string());
    paper.metadata.updated =
        ParseISO8601(entry_node.child("updated").text().as_string());
    paper.provider_data = ProviderData{};
    std::string arxiv_url = entry_node.child("id").text().as_string();

    std::string paper_id = arxiv_url.substr(arxiv_url.find_last_of('/') + 1);

    paper.provider_data->doi = paper_id;
    for (auto link_node : entry_node.children("link")) {
      std::string rel = link_node.attribute("rel").as_string();
      if (rel == "related") {
        paper.provider_data->pdf_url = link_node.attribute("href").as_string();
      } else if (rel == "alternate") {
        paper.provider_data->abstract_url =
            link_node.attribute("href").as_string();
      }
    }
    papers.push_back(paper);
  }
  return papers;
}

AddPaperOptions ArxivProvider::get(const std::string &paper_id) {
  std::string url =
      "http://export.arxiv.org/api/query?id_list=" + HttpEscape(paper_id);
  std::string response = HttpGet(url);
  pugi::xml_document doc;
  if (!doc.load_string(response.c_str())) {
    throw std::runtime_error("Failed to parse XML response from arXiv");
  }

  auto entry_node = doc.child("feed").child("entry");
  if (!entry_node) {
    throw std::runtime_error("No entry found for paper ID: " + paper_id);
  }
  AddPaperOptions options;
  options.format = PaperFormat::arXiv;
  options.metadata.title = entry_node.child("title").text().as_string();
  for (auto author_node : entry_node.children("author")) {
    options.metadata.authors.push_back(
        author_node.child("name").text().as_string());
  }
  options.metadata.abstract = entry_node.child("summary").text().as_string();
  options.metadata.published =
      ParseISO8601(entry_node.child("published").text().as_string());
  options.metadata.updated =
      ParseISO8601(entry_node.child("updated").text().as_string());
  options.provider_data = ProviderData{};
  std::string arxiv_url = entry_node.child("id").text().as_string();
  options.provider_data->doi = paper_id;
  for (auto link_node : entry_node.children("link")) {
    std::string rel = link_node.attribute("rel").as_string();
    if (rel == "related") {
      options.provider_data->pdf_url = link_node.attribute("href").as_string();
    } else if (rel == "alternate") {
      options.provider_data->abstract_url =
          link_node.attribute("href").as_string();
    }
  }
  return options;
}

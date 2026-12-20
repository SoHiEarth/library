#include "library/http_client.h"
#include "library/providers/jstage.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <pugixml.hpp>
#include <stdexcept>

struct JStageDoi {
  std::string journal;
  std::string volume;
};

std::optional<JStageDoi> ParseJStageDoi(const std::string &doi) {
  auto slash = doi.find('/');
  if (slash == std::string::npos)
    return std::nullopt;
  std::string suffix = doi.substr(slash + 1);
  auto first_dot = suffix.find('.');
  if (first_dot == std::string::npos)
    return std::nullopt;
  auto second_dot = suffix.find('.', first_dot + 1);
  if (second_dot == std::string::npos)
    return std::nullopt;
  JStageDoi result;
  result.journal = suffix.substr(0, first_dot);
  result.volume = suffix.substr(first_dot + 1, second_dot - first_dot - 1);
  if (result.journal.empty() || result.volume.empty())
    return std::nullopt;
  if (!std::all_of(result.volume.begin(), result.volume.end(),
                   [](unsigned char c) { return std::isdigit(c); })) {
    return std::nullopt;
  }
  return result;
}

namespace {
std::optional<std::chrono::system_clock::time_point>
ParseISO8601(const std::string &date) {
  std::tm tm = {};
  std::istringstream ss(date);
  ss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%SZ");
  if (ss.fail())
    return std::nullopt;
  return std::chrono::system_clock::from_time_t(timegm(&tm));
}

std::optional<std::chrono::system_clock::time_point>
ParseYear(const std::string &year) {
  if (year.size() != 4)
    return std::nullopt;
  std::tm tm = {};
  std::istringstream ss(year);
  ss >> std::get_time(&tm, "%Y");
  if (ss.fail())
    return std::nullopt;
  return std::chrono::system_clock::from_time_t(timegm(&tm));
}

Paper ParseEntry(const pugi::xml_node &entry) {
  auto text = [](pugi::xml_node node, const char *name) -> std::string {
    return node.child(name).text().as_string();
  };
  auto JapaneseOrEnglish = [&](pugi::xml_node node) {
    std::string value = text(node, "ja");
    if (value.empty())
      value = text(node, "en");
    return value;
  };

  Paper paper;
  paper.format = PaperFormat::JStage;
  paper.metadata.title = JapaneseOrEnglish(entry.child("article_title"));
  for (auto author : entry.children("author")) {
    auto names = author.child("ja");
    if (!names)
      names = author.child("en");
    for (auto name : names.children("name")) {
      paper.metadata.authors.push_back(name.text().as_string());
    }
  }
  paper.metadata.abstract = std::nullopt;
  paper.metadata.published = ParseYear(text(entry, "pubyear"));
  paper.metadata.updated = ParseISO8601(text(entry, "updated"));
  paper.provider_data = ProviderData{};
  std::string jstage_url = entry.child("id").text().as_string();
  paper.provider_data->doi = text(entry, "prism:doi");
  paper.provider_data->abstract_url =
      JapaneseOrEnglish(entry.child("article_link"));
  return paper;
}
} // namespace

std::vector<Paper> JStageProvider::search(const std::string &query,
                                          int result_count) {
  result_count = std::clamp(result_count, 1, 1000);
  std::string url = "https://api.jstage.jst.go.jp/searchapi/do"
                    "?service=3"
                    "&text=" +
                    HttpEscape(query) +
                    "&start=1"
                    "&count=" +
                    std::to_string(result_count);
  std::string response = HttpGet(url);
  pugi::xml_document doc;
  pugi::xml_parse_result result = doc.load_string(response.c_str());
  if (!result) {
    throw std::runtime_error("Failed to parse J-STAGE's XML response");
  }
  std::vector<Paper> papers;
  for (pugi::xml_node entry : doc.child("feed").children("entry")) {
    papers.push_back(ParseEntry(entry));
  }
  return papers;
}

AddPaperOptions JStageProvider::get(const std::string &paper_id) {
  std::string journal;
  std::string volume;
  std::string issue;
  std::string expected_doi;
  std::vector<std::string> parts;

  if (paper_id.rfind("https://www.jstage.jst.go.jp/article/", 0) == 0) {
    std::string path = paper_id.substr(
        std::string("https://www.jstage.jst.go.jp/article/").size());
    std::istringstream ss(path);
    std::string part;
    while (std::getline(ss, part, '/')) {
      if (!part.empty())
        parts.push_back(part);
    }
    if (parts.size() < 3) {
      throw std::invalid_argument("Invalid J-STAGE article URL: " + paper_id);
    }
    journal = parts[0];
    volume = parts[1];
    issue = parts[2];
  } else {
    expected_doi = paper_id;
    const std::string prefix = "https://doi.org/";
    if (expected_doi.rfind(prefix, 0) == 0)
      expected_doi = expected_doi.substr(prefix.size());
    std::string url = "https://api.jstage.jst.go.jp/searchapi/do"
                      "?service=3"
                      "&text=" +
                      HttpEscape(expected_doi) + "&start=1&count=1000";
    std::string response = HttpGet(url);
    pugi::xml_document doc;
    if (!doc.load_string(response.c_str()))
      throw std::runtime_error("Failed to parse J-STAGE response");
    for (auto entry : doc.child("feed").children("entry")) {
      if (entry.child("prism:doi").text().as_string() == expected_doi) {
        Paper paper = ParseEntry(entry);
        AddPaperOptions options;
        options.format = PaperFormat::JStage;
        options.metadata = paper.metadata;
        options.provider_data = paper.provider_data;
        return options;
      }
    }
    throw std::runtime_error("J-STAGE paper not found for DOI: " +
                             expected_doi);
  }
  std::string url = "https://api.jstage.jst.go.jp/searchapi/do"
                    "?service=3"
                    "&cdjournal=" +
                    HttpEscape(journal) + "&vol=" + HttpEscape(volume) +
                    "&no=" + HttpEscape(issue) +
                    "&start=1"
                    "&count=1000";
  std::string response = HttpGet(url);
  pugi::xml_document doc;
  if (!doc.load_string(response.c_str())) {
    throw std::runtime_error("Failed to parse J-STAGE XML response");
  }
  auto feed = doc.child("feed");
  if (!feed)
    throw std::runtime_error("Invalid J-STAGE response");
  for (auto entry : feed.children("entry")) {
    Paper paper = ParseEntry(entry);
    if (!expected_doi.empty() && paper.provider_data->doi != expected_doi)
      continue;
    std::string entry_id = entry.child("id").text().as_string();
    if (parts.size() > 3 && entry_id.find(parts[3]) == std::string::npos)
      continue;
    AddPaperOptions options;
    options.format = PaperFormat::JStage;
    options.metadata = paper.metadata;
    options.provider_data = paper.provider_data;
    return options;
  }
  throw std::runtime_error("J-STAGE article not found: " + paper_id);
}

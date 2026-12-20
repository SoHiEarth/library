#include "library/tabs/search.h"
#include "library/interface.h"
#include "library/providers/arxiv.h"
#include <ncurses.h>

bool submit_search = false;
std::string current_query = "Enter a query to search for papers.";
std::vector<Paper> searched_papers;

namespace {
std::string FormatAuthors(const std::vector<std::string> &authors) {
  std::string result;
  for (size_t i = 0; i < authors.size(); ++i) {
    result += authors[i];
    if (i < authors.size() - 1) {
      result += ", ";
    }
  }
  return result;
}
}; // namespace

void DrawSearch(Interface &interface, Library &library) {
  int line = 0;
  interface.AddSeparator(line++);
  interface.AddText({0, line}, "Query", A_BOLD);
  interface.AddInput({10, line}, &current_query,
                     current_query.empty() ? A_DIM : 0, kReplaceDefaultText);
  interface.AddButton(
      {40, line++}, "[ Search ]", 0,
      [&]() {
        ArxivProvider arxiv_provider;
        searched_papers.clear();
        searched_papers = arxiv_provider.search(current_query, 10);
        submit_search = true;
      },
      kForceRightAlign);
  interface.AddSeparator(line++);
  if (searched_papers.empty() && !current_query.empty() && submit_search) {
    interface.AddText({0, line}, "No results found.", A_ITALIC);
  }
  if (searched_papers.empty() && current_query.empty()) {
    interface.AddText({0, line}, "Please enter a query to search.", A_ITALIC);
  }
  if (!searched_papers.empty()) {
    for (const auto &paper : searched_papers) {
      interface.AddText({0, line++}, paper.metadata.title, A_BOLD);
      if (!paper.metadata.authors.empty()) {
        interface.AddText({10, line++}, FormatAuthors(paper.metadata.authors),
                          A_ITALIC, kTruncate);
      }
      if (paper.metadata.abstract.has_value()) {
        interface.AddText({0, line++}, paper.metadata.abstract.value(),
                          A_ITALIC, kTruncate);
      }
      if (library.ContainsPaper(paper.provider_data->doi)) {
        interface.AddText({0, line++}, "[ Already in Library ]", A_DIM);
      } else {
        interface.AddButton({0, line++}, "[ Add to Library ]", 0, [&]() {
          ArxivProvider arxiv_provider;
          library.AddPaper(arxiv_provider.get(paper.provider_data->doi));
        });
      }
      interface.AddSeparator(line++);
    }
  }
}

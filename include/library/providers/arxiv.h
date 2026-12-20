#ifndef LIBRARY_PROVIDERS_ARXIV_H
#define LIBRARY_PROVIDERS_ARXIV_H

#include "library/library.h"
#include "library/providers/base.h"

class ArxivProvider : public IPaperProvider {
public:
  std::string name() const override;
  std::vector<Paper> search(const std::string &query,
                            int result_count = 10) override;
  AddPaperOptions get(const std::string &paper_id) override;
};

#endif // LIBRARY_PROVIDERS_ARXIV_H

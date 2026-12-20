#ifndef LIBRARY_PROVIDERS_BASE_H
#define LIBRARY_PROVIDERS_BASE_H

#include "library/library.h"
#include "library/paper.h"

class IPaperProvider {
public:
  virtual ~IPaperProvider() = default;
  virtual std::string name() const = 0;
  virtual std::vector<Paper> search(const std::string &query,
                                    int result_count = 10) = 0;
  virtual AddPaperOptions get(const std::string &paper_id) = 0;
};

#endif // LIBRARY_PROVIDERS_BASE_H

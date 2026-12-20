#ifndef LIBRARY_PROVIDERS_JSTAGE_H
#define LIBRARY_PROVIDERS_JSTAGE_H

#include "library/providers/base.h"

class JStageProvider : public IPaperProvider {
public:
  std::string name() const override { return "jstage"; };
  std::vector<Paper> search(const std::string &query,
                            int result_count = 10) override;
  AddPaperOptions get(const std::string &paper_id) override;
};

#endif // LIBRARY_PROVIDERS_JSTAGE_H

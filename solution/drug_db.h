#pragma once

#include <vector>
#include <string>
#include <stdexcept>

#include "drug_info.h"


// A class to hold and query the database of drugs and associated relevant information.
class DrugDataBase {
  public:
    DrugDataBase (const std::string& db_filename);

    // overload the operator[] method to allow looking up the corresponding
    // drug information by providing the name of the drug as the argument:
    const DrugInfo& operator[](const std::string& drug_name) const {
      for (const auto& drug : m_drugs)
        if (drug.name == drug_name)
          return drug;
      throw std::runtime_error ("No drug named \"" + drug_name + "\" in database");
  }

  private:
    std::vector<DrugInfo> m_drugs;
};


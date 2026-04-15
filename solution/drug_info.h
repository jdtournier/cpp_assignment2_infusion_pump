#pragma once

#include <string>

// A small struct to hold information about each drug in the database.
// Note that there is no real need a full-blown class here (i.e. a class with
// private members and methods to access the information), as the database
// will only provide const (read-only) access to each entry.
struct DrugInfo {
  std::string name, comments;
  double halflife, toxicity_threshold, distribution_coefficient;
};


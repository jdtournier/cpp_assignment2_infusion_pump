#pragma once

#include <string>

// A small class to hold information about each dose to be administered as part
// of the treatment plan.
struct Dose {
  std::string drug;
  int time;
  double amount;
};


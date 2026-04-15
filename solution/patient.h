#pragma once

#include <vector>
#include <string>

// A class to hold the relevant patient information:
class Patient {
  public:
    Patient (const std::string& patient_filename);

    const std::string& name () const { return m_name; }
    double weight () const { return m_weight; }

  private:
    std::string m_name;
    double m_weight;
};

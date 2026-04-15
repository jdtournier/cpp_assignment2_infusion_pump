#include <vector>
#include <string>
#include <fstream>
#include <format>
#include <stdexcept>

#include "debug.h"
#include "patient.h"


// parameterised constructor that will load the relevant information from the
// file specified, ignoring any other irrelevant information in the file:
Patient::Patient (const std::string& patient_filename) : m_weight (-1.0)
{
  debug::log ("loading patient information from file \"" + patient_filename + "\"...");

  std::ifstream pat_infile (patient_filename);
  if (!pat_infile)
    throw std::runtime_error ("error opening patient file \"" + patient_filename + "\"");

  std::string line;
  while (std::getline (pat_infile, line)) {
    if (line.starts_with ("name: "))
      m_name = line.substr (6);
    else if (line.starts_with ("weight: "))
      m_weight = std::stod (line.substr (8));
    // ignore any other information
  }

  // check that we found all the information required (name & weight):
  if (m_name.empty() || m_weight < 0.0)
    throw std::runtime_error ("patient file \"" + patient_filename + "\" does not contain all required information");

  debug::log (std::format ("loaded information for patient \"{}\" ({} kg)", m_name, m_weight));
}


#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <format>
#include <stdexcept>

#include "debug.h"
#include "drug_db.h"

// parameterised constructor to initialise the database from the file specified
DrugDataBase::DrugDataBase (const std::string& db_filename)
{
  debug::log ("loading drug database from file \"" + db_filename + "\"...");

  std::ifstream dbfile (db_filename);
  if (!dbfile)
    throw std::runtime_error ("failed to open drug database file \"" + db_filename + "\"");

  std::string line;
  while (std::getline (dbfile, line)) {
    if (line.empty())
      continue;

    std::istringstream linestream (line);
    std::string name;
    double halflife, tox_threshold, dist_coeff;
    linestream >> name >> halflife >> tox_threshold >> dist_coeff;
    if (!linestream)
      throw std::runtime_error ("error reading from drug database file \"" + db_filename +
          "\" - offending line: \"" + line + "\"");

    // no problem if no comments provided, so check for errors before, and
    // ignore any errors if they occurred while reading comments field.
    std::string comments;
    std::getline (linestream, comments);

    m_drugs.push_back ({ name, comments, halflife, tox_threshold, dist_coeff });

    debug::log (std::format ("loaded info for {}: [{}, {}, {}] {}",
          name, halflife, tox_threshold, dist_coeff, comments));
  }

  if (m_drugs.empty())
    throw std::runtime_error ("no information found in drug database file \"" + db_filename + "\"");

  debug::log (std::format ("loaded {} drugs from drug database \"{}\" successfully",
        m_drugs.size(), db_filename));
}

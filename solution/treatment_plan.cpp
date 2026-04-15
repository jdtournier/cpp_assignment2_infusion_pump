#include <string>
#include <vector>
#include <fstream>
#include <format>
#include <sstream>
#include <stdexcept>

#include <termviz.h>

#include "debug.h"
#include "treatment_plan.h"



// parameterised constructor to initialise the treatment plan from the file
// specified, using the drug database provided.
TreatmentPlan::TreatmentPlan (const DrugDataBase& drug_db, const std::string& plan_filename) :
  m_drug_db (drug_db)
{
  debug::log ("loading treatment plan from file \"" + plan_filename + "\"...");

  std::ifstream plan_infile (plan_filename);
  if (!plan_infile)
    throw std::runtime_error ("failed to open treatment plan file \"" + plan_filename + "\"");

  std::string line;
  while (std::getline (plan_infile, line)) {
    // ignore empty lines:
    if (line.empty())
      continue;

    std::istringstream linestream (line);

    Dose dose;
    linestream >> dose.drug >> dose.time >> dose.amount;
    if (!linestream)
      throw std::runtime_error ("error while loading treatment plan from file \""
          + plan_filename + "\" (offending line is \"" + line + "\")");

    // dose should be in chronological order - best to double-check this!
    if (!m_doses.empty())
      if (dose.time < m_doses.back().time)
        throw std::runtime_error ("Doses in treatment plan are not in chronological order");

    debug::log (std::format ("treatment plan: {} mg of {} at {} minutes",
          dose.amount, dose.drug, dose.time));

    m_doses.push_back (dose);
  }

  debug::log (std::format ("loaded treatment plan from \"{}\" containing {} doses",
        plan_filename, m_doses.size()));
}




std::vector<std::string> TreatmentPlan::list_drugs_in_plan () const
{
  std::vector<std::string> list;
  for (const auto& dose : m_doses) {
    if (std::find (list.begin(), list.end(), dose.drug) == list.end()) // not in list
      list.push_back (dose.drug);
  }
  return list;
}






void TreatmentPlan::display (const Patient& patient) const
{
  const auto list = list_drugs_in_plan();
  const auto duration = get_plan_duration () + 100;

  auto fig = termviz::figure (1024, 256);
  fig.plot(std::vector<int>({0, duration}), std::vector<int>({1, 1}), 1);

  int colour = 2;
  for (const auto& drug_name : list) {
    const auto& drug = m_drug_db[drug_name];
    const double vol_dist = patient.weight() * drug.distribution_coefficient;

    std::vector<double> concentration (duration, 0.0);
    for (const auto& dose : m_doses) {
      if (dose.drug == drug_name) {
        for (int t = dose.time; t < concentration.size(); t++) {
          concentration[t] += (dose.amount / vol_dist) * std::exp ((0.69314718056 / drug.halflife) * (dose.time - t)) / drug.toxicity_threshold;
        }
      }
    }

    fig.plot (concentration, colour).text (drug.name, 20, 2.2-0.2*colour, 0, 0, colour);
    colour++;
  }

  std::cout << "Timecourse of treatment plan:\n";
  fig.ylim (0.0, 2.0).show();
  std::cout << "Concentrations are expressed as fraction of toxicity threshold (values > 1 should raise alarm)\n";
}



TreatmentStatus TreatmentPlan::check_safety_for_patient (const Patient& patient) const
{
  const auto list = list_drugs_in_plan();
  const auto duration = get_plan_duration() + 1;

  for (const auto& drug_name : list) {
    const auto& drug = m_drug_db[drug_name];
    const double vol_dist = patient.weight() * drug.distribution_coefficient;

    std::vector<double> concentration (duration, 0.0);
    for (const auto& dose : m_doses) {
      if (dose.drug == drug_name) {
        for (int t = dose.time; t < concentration.size(); t++) {
          concentration[t] += (dose.amount / vol_dist) * std::exp ((0.69314718056 / drug.halflife) * (dose.time - t));
          if (concentration[t] > drug.toxicity_threshold)
            return { drug.name, t };
        }
      }
    }
  }

  return {};
}


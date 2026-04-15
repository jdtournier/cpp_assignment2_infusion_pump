#pragma once

#include <vector>
#include <string>

#include "dose.h"
#include "patient.h"
#include "drug_db.h"


// A small structure to report the status of the treatment validation,
// providing information about which drug failed and when.
struct TreatmentStatus
{
  std::string failed_drug_name;
  int time_of_failure = 0;

  // a simple method to check the overall status.
  // Note that this encodes a successful validation by providing an empty name
  // for the drug (i.e. no drug failed).
  bool is_safe () const { return failed_drug_name.empty(); }
};




// A class to represent the treatment plan (the list of which drug is
// administered when), including the functionality required to validate the
// treatment plan.
class TreatmentPlan {
  public:
    TreatmentPlan (const DrugDataBase& drug_db, const std::string& treatment_filename);

    // a function to display the full timecourse of the treatment plan for each
    // drug. Optional, but nice to have:
    void display (const Patient& patient) const;

    // This is where the main logic of the program resides:
    TreatmentStatus check_safety_for_patient (const Patient& patient) const;

    // get a list of all the drugs to be administered as part of this plan:
    std::vector<std::string> list_drugs_in_plan () const;

    // return the time of the latest dose:
    int get_plan_duration () const { return m_doses.back().time; }

  private:
    // hold a reference to the database as a member - avoids copy:
    const DrugDataBase& m_drug_db;
    std::vector<Dose> m_doses;
};


#include <iostream>
#include <stdexcept>

#include "debug.h"
#include "drug_db.h"
#include "patient.h"
#include "treatment_plan.h"


int main (int argc, char* argv[])
{
  debug::set_verbose_mode (argc, argv);

  if (argc != 4) { // <- adjust as required
    std::cerr <<
      "ERROR: invalid number of arguments.\n\n"
      "Command usage:\n\n"
      "   smart_infusion_pump [options] drug_info patient_info treatment_plan\n\n";  // <- edit as required
    return 1;
  }


  try {
    // main processing block:

    DrugDataBase drug_db (argv[1]);
    Patient patient (argv[2]);
    TreatmentPlan plan (drug_db, argv[3]);

    // display of timecourse is not required for this assignment,
    // but it really helps to check that the calculations are all correct!
    plan.display (patient);

    // the main logic for the program:
    auto status = plan.check_safety_for_patient (patient);

    if (status.is_safe()) {
      std::cout << "Treatment plan is within safety limits\n";
    }
    else {
      std::cout <<
        "\n** ALARM !!! **\n\n"
        "  Treatment plan is NOT safe:\n"
        "  drug \"" << status.failed_drug_name << "\" exceeds toxicity threshold at time "
        << status.time_of_failure << " minutes\n\n";
      return 1;
    }

    // end of main processing block
  }
  catch (std::exception& err) {
    // if any exceptions were thrown, we can handle them here:
    std::cerr << "ERROR: " << err.what() << " - aborting\n";
    return 1;
  }
  catch (...) { // <- the catch-all handler
    std::cerr << "ERROR: exception of unknown type was thrown - aborting\n";
    return 1;
  }

  return 0;
}

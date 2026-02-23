[![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/jdtournier/cpp_assignment2_infusion_pump/tree/main?quickstart=1)


# BEng Biomedical Engineering
### Object-Oriented Programming (5CCYB041) &ndash; Assessment 2


## Objective

To demonstrate proficiency in C++ by developing a program to perform a defined computational task.


# Assessment criteria

Your submission will be marked according to the following criteria:

**40%: Performance**
- Does the program compile?
- Does the program run successfully?
- Is the output correct?
- Does the program meet all requirements?
- Is the code for each individual aspect of the task correct?
- Are command-line arguments handled correctly?

**30%: Design**
- Is the code logically organised?
- Does it use appropriate C++ features?
- Does it make good use of control and data structures?
- Does it make good use of functions?
- Does it make good use of classes?
- Does the code include error checking and appropriate handling?
- Does it make good use of more advanced C++ features such as template programming or operator overloading, where appropriate?

**30%: Maintainability**
- Is the code easily understandable?
- Is the code designed for modularity and re-use?
- Is the code organised across multiple files?
- Are classes, functions and variables given interpretable names?
- Does the code follow established naming conventions?
- Does the code include comments where appropriate?
- Is code indentation correct throughout?




---

# Introduction

An automated infusion pump is a medical device used to deliver precise amounts of fluids or medications into a patient’s circulatory system. Most clinical pumps are "smart pumps" equipped with *Dose Error Reduction Systems* (DERS). These systems act as a software safety net: they do not decide the dosage themselves but instead monitor the programmed infusion against a "drug library" of safety limits. If a clinician accidentally programs a dose that would result in a toxic concentration, the pump triggers an alarm and prevents administration. 

Determining the concentration of the drug within the blood plasma depends on several factors:
- how much drug is administered with each dose.
- how often the drug is administered.
- how much the drug spreads out throughout the body (the *volume of distribution*), which itself depends on:
  - the patient's weight, body composition, and other health indicators.
  - the properties of the drug itself: its lipophilicity (solubility in fatty tissues), molecular size, charge & polarity, etc. 
- how fast the drug is removed from the body (the *clearance rate*).

In addition, each drug will have its own toxicity threshold: if the concentration of the drug within the blood plasma exceeds the drug-specific threshold, the smart infusion pump should raise an alarm and prevent the administration of the treatment until the issue is resolved. 

To illustrate, the time course of a given treatment plan is shown below (this is for patient `id_1001.txt` with the `heart_failure.txt` treatment plan). Each individual dose results in an immediate increase in the concentration of that drug within the blood plasma, which then decays exponentially based on the clearance rate for that drug. 

![treatment plan](treatment_plan.png)

> [!NOTE]
> In the above illustration, concentrations are shown as a fraction of their toxicity threshold. In reality, the concentrations of these different drugs will be very different!

# Instructions

Your task in this assignment is to write a C++ program to load the drug profile information, load the patient-specific information, load the dose treatment plan, compute the concentration of all relevant drugs based on this information, and issue an alarm if the plan would result in the concentration exceeding the safety threshold for any drug at any point during the administration of the treatment.

Your program should perform the following main steps:
1. Load the drug profile information.
2. Load the patient information.
3. Load the treatment plan.
4. For each drug listed in the treatment plan:
   1. Compute the *volume of distribution*, based on the patient weight and the drug-specific *distribution coefficient*.
   2. Estimate the concentration of the drug within the blood plasma over time.
   3. Check that the concentration of the drug remains below the toxicity threshold for that drug throughout the treatment plan.
   4. If toxicity levels are exceeded, raise an alarm, providing details about the reason for the alarm, including the name of the relevant drug, and time when its threshold is first exceeded.
5. If toxicity levels remain within safe limits for all drugs, print out a message to that effect to terminal.

# Program requirements

> [!IMPORTANT]
> It is not sufficient for your submission simply to address the requirements outlined below: you will be assessed primarily on the *quality* of the code produced.
>
> Extra credit will be given to solutions that make judicious and appropriate use of advanced C++ features to avoid code duplication, promote code re-use, enhance readability, reduce the maintenance burden, and improve the usability of the program from the user's perspective. This includes notably: error handling and reporting, functions and classes, operator overloading and template programming.

## Command-line interface 

Your program should accept at least 3 arguments: 
- the filename of the drug information database.
- the filename of the patient information file.
- the filename of the drug treatment plan.

## Loading the input data 

You are provided with a number of data files in the `data` folder:
- `data/drug_database.txt`: drug database 
- `data/patients/id_100?.txt`: patient information files (one per patient)
- `data/treatment_plans/??.txt`: treatment plans (one per scenario)

These are formatted as described below:

### Drug database

The drug database consists of a text file, with each line providing information for one drug. For each line:
1. The first entry is the name of the drug (with no spaces). 
2. The second entry is the *half-life* of the drug within the blood plasma, in minutes.
3. The third entry is the *distribution coefficient*, in L/kg.
4. The fourth entry is the *toxicity threshold*, in mg/L
5. The remainder of the line can be used to store additional comments, which can safely be ignored.

This is illustrated below:

```
paracetamol   120.0   50.0    0.95     General analgesic; high distribution.
gentamicin    180.0   12.0    0.25     Potent antibiotic; low safety margin.
…
```

### Patient information file

You are also provided with a number of patient information files, stored within the `data/patients` folder. Each file consists of a series of "key: value" pairs, one per line, for example:
```
ID: 1001
name: Elena Rodriguez
weight: 62.5
sex: F
age: 34
location: ICU - Bed 4
notes: Post-Op Recovery
```
The only information relevant to the current task is the patient name and weight &ndash; you can safely ignore all other entries. 

Note that the different fields can appear in any order within the file (for example, `notes` could appear immediately after `name`). Your program should be capable of operating correctly with any of the patient files. 

### Drug treatment plan

You are also provided with a number of treatment plan files, stored within the `data/treatment_plans` folder. Each file consists of a list of drug doses, with each dose on a separate line, for example:
```
morphine 0 10.0
gentamicin 0 100.0
paracetamol 60 1000.0
morphine 120 5.0
…
```
Each line provide information about one dose. For each line:
1. The first entry is the name of the drug (which should match a corresponding entry in the drug database)
2. The second entry is the time (in minutes) of administration of the dose (with zero corresponding to the start of the treatment plan).
3. The third entry corresponds to the amount administered in that dose, in milligrams (mg).

Note that treatment plans should be arranged in chronological order, with the earliest doses at the beginning of the file, and the last doses at the end. 

## Assess safety of treatment plan

A treatment plan is considered safe if the blood plasma concentration of each drug in the plan remains lower than the toxicity threshold for that drug. Your program therefore needs to consider each drug in the treatment plan independently. 

First, your program needs to identify all the drugs included in the current treatment plan, and assess the safety of the plan with respect to each of them.

### Compute concentration of each drug

For each drug in the treatment plan, which we will refer to as 'drug X', your program needs to extract the list of doses for drug X from the overall treatment plan, including the amounts and times of administration.

Your program should then compute the blood plasma concentration $C(t)$ of drug X throughout the duration of the plan, which depends on all doses administered up to that point, and how long ago they were administered. 

More specifically, the *response* to each dose can be written as a truncated exponential:

$$ R(t,t_i,h)  = \begin{cases} 
e^{-\frac{\ln(2)}{h} (t - t_i)} & t \ge t_i \\
0 & t < t_i 
\end{cases} $$

where:
- $t$ is the current time
- $t_i$ is the time of administration of the $i$th dose of drug X
- $h$ is the *half-life* for drug X
- You can use the constant $ \ln(2) $ = 0.69314718056 

The concentration $C(t)$ at time $t$ for drug X can then be computed as the sum of the *responses* for all the doses, weighted by the contribution of each dose:

$$ C(t) = \sum_{i}^N \frac{D_i}{w V_d} R(t,t_i,h) $$

where:
- $D_i$ is the amount of drug X administered in the $i$th dose
- $w$ is the weight (in kg) of the patient
- $V_d$ is the *coefficient of distribution* for drug X

### Check whether toxicity threshold is exceeded

To ensure the safety of the treatment plan with respect to drug X, it is sufficient to verify that $C(t)$ remains lower than the *toxicity threshold* for drug X. If the threshold is exceeded at *any* time for *any* drug in the treatment plan, the treatment plan is deemed unsafe and an alarm should be raised.

## Raise alarm if required

If the blood plasma concentration exceeds the toxicity threshold for any of the drugs in the treatment plan, your program should print a clear alarm message to the terminal, including the name of the problematic drug, and the time when the toxicity threshold is first exceeded.

If no toxicity thresholds are exceeded, the treatment plan is deemed safe, and your program should then simply report that the plan is safe.


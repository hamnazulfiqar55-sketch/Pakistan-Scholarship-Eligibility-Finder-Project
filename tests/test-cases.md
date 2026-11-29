# Test Cases and Results

Program: Pakistan Scholarship Eligibility Finder (version 3.0)
Compiler: g++ with `-std=c++11 -Wall -Wextra -pedantic` (no warnings)
All inputs use fictional student data. Actual results were recorded by running the compiled program.

| Test | Purpose | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| 1 | Normal operation | Menu 1; Sindh; income 40000; Matric 85; Inter 80; Female; no disability; Public, Merit; no other scholarship; documents hidden | Profile is shown and matching scholarships are listed with a summary | 13 matches listed (Grants 6, Loans 2, To confirm 5); progress bar showed 13/23 (56%) | Pass |
| 2 | Boundary case | Menu 1; Punjab; income exactly 100000; Matric exactly 80; Inter 60; Male; Private university | LUMS NOP (income <= 100000, Matric >= 80) included; NUST Need Based (income < 100000) excluded | 10 matches; LUMS NOP included; NUST Need Based not listed | Pass |
| 3 | Invalid input | Menu: `abc`, `15`; income: `abc`, `-500`; percentage: `101`, `-5`; gender: `3` | Each wrong value is rejected with a clear message and the question is asked again | "Invalid input! Please enter a number only.", "Invalid choice! Enter a number from 1 to 9.", "Income cannot be negative.", "Percentage must be between 0 and 100." (twice), "Invalid choice! Enter a number from 1 to 2."; program continued normally | Pass |
| 4 | Feature-specific (search and details) | Menu 4 with `loan`; Menu 3 with `99`, then `23` | Search finds loan scholarships; 99 is rejected; 23 shows details with a loan warning | 2 results (FAST-NUCES, Ihsan Trust Loan); 99 rejected with "Enter a number from 1 to 23"; scholarship 23 details and "This is a loan, not a grant" shown | Pass |
| 5 | Edge scenario (no match) | Menu 1; AJK; income 500000; Matric 40; Inter 40; Male; Private | No scholarship matches; helpful message shown | "Sorry Usman Raza, we could not find a matching scholarship right now." with tips; total 00, progress bar 0/23 (0%) | Pass |
| 6 | File persistence | Menu 7 before any save; then Menu 1 (Test 1 data) and save = Yes; then Menu 7 | First view says no saved result; after saving, the file content is displayed | "No saved result found..." first; after saving, `scholarship_result.txt` showed 13 matches, Grants 6, Loans 2, To confirm 5 | Pass |
| 7 | Document checklist | Menu 5; answers 1,1,1,1,1,2,2 | 5 of 7 documents ready; two missing documents listed | Bar `5/7 (71%)`; missing: utility bill and passport-size photographs | Pass |
| 8 | Empty and unknown search | Menu 4 with empty input; Menu 4 with `zzzz` | Empty input rejected; unknown word reports no result | "You did not type anything."; "No scholarship found for that word. Try another word." | Pass |
| 9 | Colors toggle | Menu 8 twice | Colors switch OFF then ON | "Colors are now OFF." then "Colors are now ON." | Pass |
| 10 | Priority quotas | Menu 1; KP; income 30000; Matric 88; Inter 90; Female; disability Yes; Public, Merit; documents hidden | Ehsaas shows both the 50% female quota and 2% disability quota | Both priority quota lines shown; 15 matches listed | Pass |

## Summary

10 of 10 tests passed. Screenshots of the tests are stored in `docs/screenshots/`.

# Pakistan Scholarship Eligibility Finder

A menu-driven C++ console application that helps undergraduate students in Pakistan find scholarships they may qualify for, based on their province, family income, academic marks, gender, disability status and admission type.

**Author:** Hamna Zulfiqar (CMS ID: 133-26-0002)
**Department:** Computer Systems Engineering (CSE-1), Sukkur IBA University
**Course:** Computer Programming, BE-II, Fall 2026
**Supervisor:** Engr. Muhammad Irfan Younas Mughal

## Problem Description

Students often do not know which scholarships exist or whether they meet the conditions. Information is spread over many websites, and each scholarship has different rules on income, marks and domicile. This program collects a short student profile and checks it against 23 scholarship and financial-aid rules, then shows the possible matches, the required documents and a clear label for each result (GRANT, LOAN, CONFIRM or CONDITIONAL).

The program is an educational screening tool. It is not an official award decision, and every result must be confirmed on the official website of the scholarship provider.

## Features

1. **Check my eligibility** - asks 10 validated questions and checks 23 scholarship rules.
2. **View all scholarships** - lists all 23 scholarships.
3. **Scholarship details** - shows the location and rules of one scholarship.
4. **Keyword search** - case-insensitive search over names, places and rules.
5. **Document checklist** - readiness bar and list of missing documents.
6. **Application tips** - short advice for applicants.
7. **Save and view result** - writes and reads `scholarship_result.txt`.
8. **Colors ON / OFF** - switches ANSI colored output.

Input validation covers wrong menu choices, letters instead of numbers, negative income and percentages outside 0-100.

## C++ Concepts Used

Variables and data types, operators, `if-else`, `switch`, `for`, `while` and `do-while` loops, user-defined functions, arrays of strings, strings, pass-by-reference, and text-file handling with `<fstream>`. No classes or object-oriented programming are used.

## Prerequisites

A C++11 (or newer) compiler such as `g++` (MinGW on Windows, GCC on Linux/macOS). Run the program in a real terminal (Command Prompt, PowerShell, Windows Terminal or Linux/macOS terminal) so that colors and keyboard input work.

## Compile and Run

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o project
./project
```

On Windows:

```powershell
g++ main.cpp -o project.exe
.\project.exe
```

## Sample Usage

| Main menu | Input form |
|---|---|
| ![Menu](docs/screenshots/01_welcome_and_menu.png) | ![Form](docs/screenshots/02_input_form.png) |

| Eligibility result | Invalid input handling |
|---|---|
| ![Result](docs/screenshots/03_eligibility_result.png) | ![Invalid](docs/screenshots/05_invalid_input_handling.png) |

More screenshots are in `docs/screenshots/`.

## Test Cases

Ten test cases (normal, boundary, invalid, feature-specific and edge) with expected and actual results are in [tests/test-cases.md](tests/test-cases.md).

## Repository Structure

```
pakistan-scholarship-eligibility-finder/
    main.cpp
    README.md
    REPORT.pdf
    docs/
        flowchart.png
        screenshots/
    tests/
        test-cases.md
    AI_DISCLOSURE.md
```

## Limitations

Scholarship rules are simplified and may change every year. The data is stored inside the program, so updating a rule needs a code change. Only one result file is kept, and it is overwritten on each save.

## Disclaimer

All sample data is fictional. Always confirm eligibility, deadlines and documents with the official scholarship office.

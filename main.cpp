#include <iostream>
#include <string>
#include <cstdlib>
#include <cctype>
#include <fstream>
using namespace std;

const string RESET  = "\033[0m";
const string BOLD   = "\033[1m";
const string RED    = "\033[31m";
const string GREEN  = "\033[32m";
const string YELLOW = "\033[33m";
const string CYAN   = "\033[36m";
const string NONE   = "";

const string PROJECT_VERSION = "3.0";
const string AUTHOR_NAME     = "Hamna Zulfiqar";

string studentName;
int province;
double familyIncome;
double matricPercent;
double interPercent;
double averagePercent;
int gender;
int disability;
int admissionType;
int admissionMode;
int otherScholarship;
int showDocs;
int eligibleCount;
bool useColors = true;

string resultNames[30];
string resultTags[30];

string scholarshipNames[23] = {
    "HEC Need Based Scholarship",
    "Ehsaas / Benazir Undergraduate Scholarship",
    "HEC Balochistan / ex-FATA Scholarship",
    "HEC Gilgit-Baltistan Scholarship",
    "LUMS National Outreach Programme (NOP)",
    "LUMS Financial Aid / Merit Scholarship",
    "IBA Ihsan Trust National Talent Hunt (NTHP)",
    "IBA-OGDCL Talent Hunt",
    "IBA Sindh Foundation Program",
    "IBA PEEF Quota",
    "IBA USAID Talent Hunt (females)",
    "Habib University Scholarships / Financial Aid",
    "GIKI PEEF / CM KP Scholarship",
    "FAST-NUCES Financial Assistance",
    "NUST Need Based Financial Aid",
    "NUST Merit Scholarship",
    "PEEF Bachelor Level Scholarship",
    "PEEF Special Quota Scholarship",
    "CM Punjab Honhaar Undergraduate Scholarship",
    "SEEF - Sindh Education Foundation",
    "BEEF - Balochistan Educational Endowment Fund",
    "CMEEF / CM KP Scholarship",
    "Ihsan Trust Interest-Free Loan (Qarz-e-Hasna)"
};

string scholarshipPlaces[23] = {
    "HEC-selected public universities (all provinces)",
    "Public universities (all provinces)",
    "Balochistan and ex-FATA (KP)",
    "Gilgit-Baltistan",
    "LUMS, Lahore (Punjab) - students from all Pakistan",
    "LUMS, Lahore (Punjab)",
    "IBA, Karachi (Sindh) - students from all Pakistan",
    "IBA, Karachi (Sindh) - only for specific districts",
    "IBA, Karachi (Sindh)",
    "IBA, Karachi (for Punjab domicile)",
    "IBA, Karachi (Sindh)",
    "Habib University, Karachi (Sindh)",
    "GIKI, Topi (Khyber Pakhtunkhwa)",
    "FAST-NUCES (Karachi, Lahore, Islamabad, Peshawar, Faisalabad)",
    "NUST, Islamabad",
    "NUST, Islamabad",
    "Punjab (any partner university)",
    "Punjab",
    "Punjab",
    "Sindh",
    "Balochistan",
    "Khyber Pakhtunkhwa",
    "NUST, IBA, LUMS and other universities"
};

string scholarshipRules[23] = {
    "Undergraduate study at an HEC-selected public university; admission must not be on self-finance. Financial need is assessed by the university; no fixed national income ceiling is stated on the HEC criteria page.",
    "HEC page describes a Fall 2021 intake. Treat this as a legacy listing and verify whether a current BISP/HEC call is open before relying on it.",
    "Students of Balochistan and ex-FATA areas. Confirm from the HEC notice.",
    "Students of Gilgit-Baltistan. Confirm with HEC.",
    "Matric/O-Level 80% or more and financial need (income up to Rs. 100,000).",
    "High marks (80% or more) and financial need (income up to Rs. 100,000). One year only.",
    "Inter 70% or more and income up to Rs. 100,000. CGPA 2.5 needed to continue.",
    "Only for students of specific districts. Check on iba.edu.pk",
    "Sindh students, need-cum-merit (income up to Rs. 100,000 and Inter 60% or more).",
    "Punjab domicile and Inter 60% or more.",
    "Female students from low-income families (up to Rs. 45,000). Check availability.",
    "Genuine financial need (income up to Rs. 100,000).",
    "Punjab (PEEF) or KP (CM KP) domicile. Seats are limited.",
    "Need-based (income up to Rs. 100,000). Interest-free loan / FANA scholarship.",
    "Family income below Rs. 100,000. CGPA 2.5 needed to continue.",
    "Top performers: average marks 85% or more.",
    "Punjab domicile and not receiving any other scholarship.",
    "Punjab domicile and Matric or Inter 60% or more.",
    "Punjab domicile and average marks 80% or more. Full criteria not verified.",
    "Sindh domicile. Confirm criteria on the official website.",
    "Balochistan domicile. Confirm criteria on the official website.",
    "KP domicile. Confirm criteria on the official website.",
    "Income up to Rs. 100,000. This is a loan, not a grant."
};

string checklistDocuments[7] = {
    "CNIC / B-Form (student and parents' copies)",
    "Domicile certificate",
    "Matric and Inter result card / transcript",
    "University admission letter / offer letter",
    "Family income certificate / salary slip / affidavit",
    "Utility bill (electricity/gas) or property documents",
    "Passport-size photographs"
};

string col(string code)
{
    if (useColors)
    {
        return code;
    }
    return "";
}

void printBorder()
{
    cout << col(CYAN) << "+";
    for (int i = 0; i < 64; i++)
    {
        cout << "-";
    }
    cout << "+" << col(RESET) << endl;
}

void printBoxTitle(string title)
{
    int length = title.length();
    int leftSpaces = (64 - length) / 2;
    int rightSpaces = 64 - length - leftSpaces;

    printBorder();
    cout << col(CYAN) << "|" << col(RESET);
    for (int i = 0; i < leftSpaces; i++)
    {
        cout << " ";
    }
    cout << col(BOLD) << title << col(RESET);
    for (int i = 0; i < rightSpaces; i++)
    {
        cout << " ";
    }
    cout << col(CYAN) << "|" << col(RESET) << endl;
    printBorder();
}

void cardLine(string text, string color)
{
    cout << col(CYAN) << "| " << col(RESET) << col(color) << text << col(RESET) << endl;
}

void showNote(string text)
{
    cardLine("NOTE: " + text, YELLOW);
}

void endCard()
{
    cout << col(CYAN) << "+";
    for (int i = 0; i < 64; i++)
    {
        cout << "-";
    }
    cout << "+" << col(RESET) << endl << endl;
}

void waitForEnter()
{
    cout << endl << "Press Enter to go back to the menu...";
    cin.get();
}

string intToText(int number)
{
    string text = "";
    text = text + (char)('0' + number / 10);
    text = text + (char)('0' + number % 10);
    return text;
}

void showProgressBar(int part, int total)
{
    int filled = part * 20 / total;
    int percent = part * 100 / total;

    cout << "[" << col(GREEN);
    for (int i = 0; i < 20; i++)
    {
        if (i == filled)
        {
            cout << col(RESET);
        }
        cout << (i < filled ? "#" : "-");
    }
    cout << col(RESET) << "] " << part << "/" << total << " (" << percent << "%)" << endl;
}

void clearBadInput()
{
    if (cin.eof())
    {
        cout << endl << "Input ended. Program closed." << endl;
        exit(0);
    }
    cin.clear();
    cin.ignore(1000, '\n');
}

int readChoice(string question, int minValue, int maxValue)
{
    int answer;
    while (true)
    {
        cout << col(BOLD) << question << col(RESET);
        cin >> answer;
        if (cin.fail())
        {
            clearBadInput();
            cout << col(RED) << "  Invalid input! Please enter a number only." << col(RESET) << endl;
        }
        else if (answer < minValue || answer > maxValue)
        {
            cin.ignore(1000, '\n');
            cout << col(RED) << "  Invalid choice! Enter a number from " << minValue << " to " << maxValue << "." << col(RESET) << endl;
        }
        else
        {
            cin.ignore(1000, '\n');
            return answer;
        }
    }
}

double readPercentage(string question)
{
    double value;
    while (true)
    {
        cout << col(BOLD) << question << col(RESET);
        cin >> value;
        if (cin.fail())
        {
            clearBadInput();
            cout << col(RED) << "  Invalid input! Please enter a number only." << col(RESET) << endl;
        }
        else if (value < 0 || value > 100)
        {
            cin.ignore(1000, '\n');
            cout << col(RED) << "  Percentage must be between 0 and 100." << col(RESET) << endl;
        }
        else
        {
            cin.ignore(1000, '\n');
            return value;
        }
    }
}

double readIncome(string question)
{
    double value;
    while (true)
    {
        cout << col(BOLD) << question << col(RESET);
        cin >> value;
        if (cin.fail())
        {
            clearBadInput();
            cout << col(RED) << "  Invalid input! Please enter a number only." << col(RESET) << endl;
        }
        else if (value < 0)
        {
            cin.ignore(1000, '\n');
            cout << col(RED) << "  Income cannot be negative." << col(RESET) << endl;
        }
        else
        {
            cin.ignore(1000, '\n');
            return value;
        }
    }
}

void showCommonDocuments()
{
    if (showDocs == 2)
    {
        return;
    }
    cardLine("Documents needed:", BOLD);
    for (int i = 0; i < 7; i++)
    {
        cardLine("  - " + checklistDocuments[i], NONE);
    }
}

void showExtraEhsaasDocuments()
{
    if (showDocs == 2)
    {
        return;
    }
    cardLine("Extra documents (Ehsaas):", BOLD);
    cardLine("  - B-Form / CNIC and income proof", NONE);
    if (disability == 1)
    {
        cardLine("  - Disability certificate (because you selected disabled)", NONE);
    }
}

void showExtraNeedBasedDocuments()
{
    if (showDocs == 2)
    {
        return;
    }
    cardLine("Extra documents (need-based):", BOLD);
    cardLine("  - Financial aid form (for NUST it is called NFAAF)", NONE);
    cardLine("  - Bank statement", NONE);
}

void showExtraPeefDocuments()
{
    if (showDocs == 2)
    {
        return;
    }
    cardLine("Extra documents (PEEF):", BOLD);
    cardLine("  - Punjab domicile", NONE);
    cardLine("  - Affidavit saying you are not receiving any other scholarship", NONE);
}

void showExtraEntryTestDocuments()
{
    if (showDocs == 2)
    {
        return;
    }
    cardLine("Extra documents (LUMS / IBA):", BOLD);
    cardLine("  - Entry test result / scorecard", NONE);
}

void showExtraLoanDocuments()
{
    if (showDocs == 2)
    {
        return;
    }
    cardLine("Extra documents (loan):", BOLD);
    cardLine("  - Guarantor details", NONE);
    cardLine("  - Loan agreement", NONE);
}

string tagColor(string tag)
{
    if (tag == "LOAN")
    {
        return RED;
    }
    if (tag == "CONDITIONAL" || tag == "CONFIRM")
    {
        return YELLOW;
    }
    return GREEN;
}

void showScholarshipHeader(string scholarshipName, string place, string tag)
{
    resultNames[eligibleCount] = scholarshipName;
    resultTags[eligibleCount] = tag;
    eligibleCount = eligibleCount + 1;

    cout << col(CYAN) << "+-- " << col(RESET) << col(BOLD) << col(GREEN) << eligibleCount << ") "
         << scholarshipName << col(RESET) << " " << col(tagColor(tag)) << "[" << tag << "]" << col(RESET) << endl;
    cardLine("Where: " + place, NONE);
}

void checkHecNeedBased()
{
    if (admissionType == 1 && admissionMode == 1)
    {
        showScholarshipHeader(scholarshipNames[0], scholarshipPlaces[0], "CONFIRM");
        showNote("HEC does not publish one fixed national income ceiling; the university assesses financial need.");
        showNote("The university must be on HEC's participating list.");
        showCommonDocuments();
        showExtraNeedBasedDocuments();
        endCard();
    }
}

void checkEhsaas()
{
    if (admissionType == 1 && admissionMode == 1 && familyIncome < 45000)
    {
        showScholarshipHeader(scholarshipNames[1], scholarshipPlaces[1], "CONFIRM");
        showNote("Legacy programme listing: verify a current official application call before applying.");
        if (gender == 2)
        {
            cardLine("PRIORITY QUOTA: 50% of seats are reserved for female students.", GREEN);
        }
        if (disability == 1)
        {
            cardLine("PRIORITY QUOTA: 2% of seats are reserved for disabled students.", GREEN);
        }
        showCommonDocuments();
        showExtraEhsaasDocuments();
        endCard();
    }
}

void checkHecBalochistan()
{
    if (province == 4 || province == 3)
    {
        showScholarshipHeader(scholarshipNames[2], scholarshipPlaces[2], "CONFIRM");
        if (province == 3)
        {
            showNote("KP students must belong to an ex-FATA area.");
        }
        showNote("Confirm from the HEC notice.");
        showCommonDocuments();
        endCard();
    }
}

void checkHecGilgitBaltistan()
{
    if (province == 5)
    {
        showScholarshipHeader(scholarshipNames[3], scholarshipPlaces[3], "CONFIRM");
        showNote("Confirm with HEC.");
        showCommonDocuments();
        endCard();
    }
}

void checkLumsNop()
{
    if (matricPercent >= 80 && familyIncome <= 100000)
    {
        showScholarshipHeader(scholarshipNames[4], scholarshipPlaces[4], "GRANT");
        showCommonDocuments();
        showExtraEntryTestDocuments();
        endCard();
    }
}

void checkLumsFinancialAid()
{
    if ((matricPercent >= 80 || interPercent >= 80) && familyIncome <= 100000)
    {
        showScholarshipHeader(scholarshipNames[5], scholarshipPlaces[5], "GRANT");
        showNote("This award is for one year only and must be applied for again.");
        showCommonDocuments();
        showExtraEntryTestDocuments();
        endCard();
    }
}

void checkIbaNthp()
{
    if (interPercent >= 70 && familyIncome <= 100000)
    {
        showScholarshipHeader(scholarshipNames[6], scholarshipPlaces[6], "GRANT");
        showNote("A CGPA of 2.5 is required to continue the scholarship.");
        showCommonDocuments();
        showExtraEntryTestDocuments();
        endCard();
    }
}

void checkIbaOgdcl()
{
    if (familyIncome <= 100000)
    {
        showScholarshipHeader(scholarshipNames[7], scholarshipPlaces[7], "CONDITIONAL");
        showNote("Only some districts are allowed. Check on iba.edu.pk");
        showCommonDocuments();
        showExtraEntryTestDocuments();
        endCard();
    }
}

void checkIbaSindhFoundation()
{
    if (province == 2 && familyIncome <= 100000 && interPercent >= 60)
    {
        showScholarshipHeader(scholarshipNames[8], scholarshipPlaces[8], "GRANT");
        showNote("Based on need and merit (need-cum-merit).");
        showCommonDocuments();
        showExtraEntryTestDocuments();
        endCard();
    }
}

void checkIbaPeef()
{
    if (province == 1 && interPercent >= 60)
    {
        showScholarshipHeader(scholarshipNames[9], scholarshipPlaces[9], "GRANT");
        showCommonDocuments();
        showExtraPeefDocuments();
        showExtraEntryTestDocuments();
        endCard();
    }
}

void checkIbaUsaid()
{
    if (gender == 2 && familyIncome <= 45000)
    {
        showScholarshipHeader(scholarshipNames[10], scholarshipPlaces[10], "CONFIRM");
        showNote("Availability must be checked on iba.edu.pk.");
        showCommonDocuments();
        showExtraEntryTestDocuments();
        endCard();
    }
}

void checkHabibUniversity()
{
    if (familyIncome <= 100000)
    {
        showScholarshipHeader(scholarshipNames[11], scholarshipPlaces[11], "GRANT");
        showCommonDocuments();
        showExtraNeedBasedDocuments();
        endCard();
    }
}

void checkGiki()
{
    if (province == 1 || province == 3)
    {
        showScholarshipHeader(scholarshipNames[12], scholarshipPlaces[12], "GRANT");
        showNote("Seats are limited.");
        showCommonDocuments();
        if (province == 1)
        {
            showExtraPeefDocuments();
        }
        endCard();
    }
}

void checkFastNuces()
{
    if (familyIncome <= 100000)
    {
        showScholarshipHeader(scholarshipNames[13], scholarshipPlaces[13], "LOAN");
        showNote("Help is given as an interest-free loan / FANA scholarship.");
        showCommonDocuments();
        showExtraNeedBasedDocuments();
        endCard();
    }
}

void checkNustNeedBased()
{
    if (familyIncome < 100000)
    {
        showScholarshipHeader(scholarshipNames[14], scholarshipPlaces[14], "GRANT");
        showNote("A CGPA of 2.5 is required to continue.");
        showCommonDocuments();
        showExtraNeedBasedDocuments();
        endCard();
    }
}

void checkNustMerit()
{
    if (averagePercent >= 85)
    {
        showScholarshipHeader(scholarshipNames[15], scholarshipPlaces[15], "GRANT");
        showNote("Given to top performers of each class.");
        showCommonDocuments();
        endCard();
    }
}

void checkPeefBachelor()
{
    if (province == 1 && otherScholarship == 2)
    {
        showScholarshipHeader(scholarshipNames[16], scholarshipPlaces[16], "GRANT");
        showCommonDocuments();
        showExtraPeefDocuments();
        endCard();
    }
}

void checkPeefSpecialQuota()
{
    if (province == 1 && (matricPercent >= 60 || interPercent >= 60))
    {
        showScholarshipHeader(scholarshipNames[17], scholarshipPlaces[17], "GRANT");
        showCommonDocuments();
        showExtraPeefDocuments();
        endCard();
    }
}

void checkHonhaar()
{
    if (province == 1 && averagePercent >= 80)
    {
        showScholarshipHeader(scholarshipNames[18], scholarshipPlaces[18], "CONFIRM");
        showNote("Full criteria not verified.");
        showCommonDocuments();
        endCard();
    }
}

void checkSeef()
{
    if (province == 2)
    {
        showScholarshipHeader(scholarshipNames[19], scholarshipPlaces[19], "CONFIRM");
        showNote("Confirm criteria on the official website.");
        showCommonDocuments();
        endCard();
    }
}

void checkBeef()
{
    if (province == 4)
    {
        showScholarshipHeader(scholarshipNames[20], scholarshipPlaces[20], "CONFIRM");
        showNote("Confirm criteria on the official website.");
        showCommonDocuments();
        endCard();
    }
}

void checkCmeefKp()
{
    if (province == 3)
    {
        showScholarshipHeader(scholarshipNames[21], scholarshipPlaces[21], "CONFIRM");
        showNote("Confirm criteria on the official website.");
        showCommonDocuments();
        endCard();
    }
}

void checkIhsanTrustLoan()
{
    if (familyIncome <= 100000)
    {
        showScholarshipHeader(scholarshipNames[22], scholarshipPlaces[22], "LOAN");
        cardLine("*** IMPORTANT: This is a loan, not a grant. ***", RED);
        showCommonDocuments();
        showExtraLoanDocuments();
        endCard();
    }
}

void showDisclaimer()
{
    cout << col(YELLOW) << "IMPORTANT: This is an educational screening tool, not an official award decision." << endl;
    cout << "Scholarship names, criteria, funding and deadlines can change." << endl;
    cout << "A match means you should investigate the opportunity; it does NOT guarantee funding." << endl;
    cout << "Confirm every requirement with the university / official scholarship office." << col(RESET) << endl;
}

void showWelcome()
{
    printBoxTitle("PAKISTAN SCHOLARSHIP ELIGIBILITY FINDER");
    cout << col(CYAN) << "Version " << PROJECT_VERSION << " | Sukkur IBA University | Computer Programming, Fall 2026" << col(RESET) << endl;
    cout << col(CYAN) << "Developed by: " << AUTHOR_NAME << col(RESET) << endl << endl;
    cout << "Welcome! This program helps undergraduate students" << endl;
    cout << "find scholarships they can apply for." << endl << endl;
    showDisclaimer();
    cout << endl;
}

void showMenu()
{
    cout << endl;
    printBoxTitle("MAIN MENU");
    cout << col(GREEN) << "  1) " << col(RESET) << "Check my eligibility" << endl;
    cout << col(GREEN) << "  2) " << col(RESET) << "View all scholarships list" << endl;
    cout << col(GREEN) << "  3) " << col(RESET) << "See details of one scholarship" << endl;
    cout << col(GREEN) << "  4) " << col(RESET) << "Search scholarships by keyword" << endl;
    cout << col(GREEN) << "  5) " << col(RESET) << "Document checklist (am I ready?)" << endl;
    cout << col(GREEN) << "  6) " << col(RESET) << "Application tips" << endl;
    cout << col(GREEN) << "  7) " << col(RESET) << "View last saved result (text file)" << endl;
    cout << col(GREEN) << "  8) " << col(RESET) << "Colors ON / OFF" << endl;
    cout << col(GREEN) << "  9) " << col(RESET) << "Exit" << endl;
}

void showAllScholarships()
{
    cout << endl;
    printBoxTitle("ALL SCHOLARSHIPS (UNDERGRADUATE)");
    for (int i = 0; i < 23; i++)
    {
        cout << col(GREEN) << (i + 1) << ". " << col(RESET) << scholarshipNames[i] << endl;
    }
    cout << endl;
    showDisclaimer();
}

void showScholarshipDetails()
{
    int number = readChoice("Enter scholarship number (1-23): ", 1, 23);
    int index = number - 1;

    cout << endl;
    cout << col(CYAN) << "+-- " << col(RESET) << col(BOLD) << col(GREEN) << scholarshipNames[index] << col(RESET) << endl;
    cardLine("Where: " + scholarshipPlaces[index], NONE);
    cardLine("Rules: " + scholarshipRules[index], NONE);
    if (index == 22)
    {
        cardLine("*** IMPORTANT: This is a loan, not a grant. ***", RED);
    }
    endCard();
    showDisclaimer();
}

void showDocumentChecklist()
{
    int readyCount = 0;
    int answers[7];

    cout << endl;
    printBoxTitle("DOCUMENT CHECKLIST");
    cout << "Answer for each document: 1 = I have it, 2 = I do not have it" << endl << endl;

    for (int i = 0; i < 7; i++)
    {
        answers[i] = readChoice(checklistDocuments[i] + "? (1/2): ", 1, 2);
        if (answers[i] == 1)
        {
            readyCount = readyCount + 1;
        }
    }

    cout << endl;
    cout << "Your readiness: ";
    showProgressBar(readyCount, 7);

    if (readyCount == 7)
    {
        cout << col(GREEN) << "Great! All documents are ready. You can apply now." << col(RESET) << endl;
    }
    else
    {
        cout << col(YELLOW) << "Documents you still need to arrange:" << col(RESET) << endl;
        for (int i = 0; i < 7; i++)
        {
            if (answers[i] == 2)
            {
                cout << "  - " << checklistDocuments[i] << endl;
            }
        }
    }
}

string makeLowerCase(string text)
{
    for (int i = 0; i < (int)text.length(); i++)
    {
        text[i] = static_cast<char>(tolower(static_cast<unsigned char>(text[i])));
    }
    return text;
}

void searchScholarships()
{
    string keyword;
    int foundCount = 0;

    cout << endl;
    printBoxTitle("SEARCH SCHOLARSHIPS");
    cout << col(BOLD) << "Type a word (example: LUMS, Punjab, loan, female): " << col(RESET);
    getline(cin, keyword);
    if (cin.fail())
    {
        clearBadInput();
    }
    keyword = makeLowerCase(keyword);

    if (keyword.length() == 0)
    {
        cout << col(RED) << "You did not type anything." << col(RESET) << endl;
        return;
    }

    for (int i = 0; i < 23; i++)
    {
        string allText = makeLowerCase(scholarshipNames[i] + " " + scholarshipPlaces[i] + " " + scholarshipRules[i]);
        if (allText.find(keyword) != string::npos)
        {
            foundCount = foundCount + 1;
            cout << col(GREEN) << (i + 1) << ". " << col(RESET) << scholarshipNames[i] << endl;
        }
    }

    if (foundCount == 0)
    {
        cout << col(YELLOW) << "No scholarship found for that word. Try another word." << col(RESET) << endl;
    }
    else
    {
        cout << endl << foundCount << " result(s) found. Use option 3 to see full details." << endl;
    }
}

void showApplicationTips()
{
    cout << endl;
    printBoxTitle("APPLICATION TIPS");
    cout << "1. Start early. Do not wait for the last date." << endl;
    cout << "2. Keep photocopies and scanned copies of all documents ready." << endl;
    cout << "3. Fill the form carefully. Wrong information can cancel your form." << endl;
    cout << "4. Apply to more than one scholarship if the rules allow it." << endl;
    cout << "5. Visit the Financial Aid Office of your university and ask questions." << endl;
    cout << "6. Keep your marks and CGPA good; many scholarships continue only then." << endl;
    cout << "7. Check only official websites. Never pay money to anyone for a scholarship." << endl;
    cout << endl;
    showDisclaimer();
}

void changeColors()
{
    useColors = !useColors;
    if (useColors)
    {
        cout << col(GREEN) << "Colors are now ON." << col(RESET) << endl;
    }
    else
    {
        cout << "Colors are now OFF." << endl;
    }
}

string getProvinceName(int number)
{
    switch (number)
    {
        case 1: return "Punjab";
        case 2: return "Sindh";
        case 3: return "Khyber Pakhtunkhwa";
        case 4: return "Balochistan";
        case 5: return "Gilgit-Baltistan";
        case 6: return "Azad Jammu & Kashmir";
    }
    return "Unknown";
}

string getIncomeGroup(double income)
{
    if (income <= 45000)
    {
        return "Low income";
    }
    if (income <= 100000)
    {
        return "Middle income";
    }
    return "Higher income";
}

void takeStudentInput()
{
    cout << endl;
    printBoxTitle("PLEASE ENTER YOUR INFORMATION");
    cout << "Level: Undergraduate (only undergraduate scholarships are shown)" << endl << endl;

    cout << col(BOLD) << "Your name: " << col(RESET);
    getline(cin, studentName);
    if (cin.fail())
    {
        clearBadInput();
    }
    if (studentName.length() == 0)
    {
        studentName = "Student";
    }
    if (studentName.length() > 40)
    {
        studentName = studentName.substr(0, 40);
    }

    cout << endl << "Province / Domicile:" << endl;
    cout << "  1) Punjab  2) Sindh  3) KP  4) Balochistan  5) Gilgit-Baltistan  6) AJK" << endl;
    province = readChoice("Enter your choice (1-6): ", 1, 6);

    familyIncome = readIncome("Family monthly income (Rs.): ");
    matricPercent = readPercentage("Matric / O-Level percentage (0-100): ");
    interPercent = readPercentage("Intermediate (HSSC) percentage (0-100): ");
    averagePercent = (matricPercent + interPercent) / 2;

    gender = readChoice("Gender (1 = Male, 2 = Female): ", 1, 2);
    disability = readChoice("Do you have a disability? (1 = Yes, 2 = No): ", 1, 2);
    admissionType = readChoice("Admission type (1 = Public university, 2 = Private university): ", 1, 2);

    if (admissionType == 1)
    {
        admissionMode = readChoice("Admission mode (1 = Merit, 2 = Self-finance): ", 1, 2);
    }
    else
    {
        admissionMode = 0;
    }

    otherScholarship = readChoice("Are you already receiving another scholarship? (1 = Yes, 2 = No): ", 1, 2);
    showDocs = readChoice("Show required documents with each scholarship? (1 = Yes, 2 = No): ", 1, 2);
}

void showProfileSummary()
{
    cout << endl;
    printBoxTitle("YOUR PROFILE");
    cardLine("Name         : " + studentName, NONE);
    cardLine("Province     : " + getProvinceName(province), NONE);
    cout << col(CYAN) << "| " << col(RESET) << "Family income: Rs. " << familyIncome
         << " (" << getIncomeGroup(familyIncome) << ")" << endl;
    cout << col(CYAN) << "| " << col(RESET) << "Marks        : Matric " << matricPercent << "%, Inter " << interPercent
         << "%, Average " << averagePercent << "%" << endl;
    cardLine(string("Gender       : ") + (gender == 1 ? "Male" : "Female"), NONE);
    cardLine(string("Disability   : ") + (disability == 1 ? "Yes" : "No"), NONE);
    if (admissionType == 1)
    {
        cardLine(string("University   : Public (") + (admissionMode == 1 ? "Merit" : "Self-finance") + ")", NONE);
    }
    else
    {
        cardLine("University   : Private", NONE);
    }
    endCard();
}

void showBonusMessages()
{
    if (gender == 2 || disability == 1)
    {
        cout << endl;
        printBoxTitle("SPECIAL INFORMATION FOR YOU");
        if (gender == 2)
        {
            cout << "- Ehsaas keeps 50% of its scholarships for female students." << endl;
            cout << "- IBA USAID Talent Hunt is a program for deserving female students." << endl;
        }
        if (disability == 1)
        {
            cout << "- Ehsaas keeps 2% of its scholarships for disabled students." << endl;
        }
    }
}

void showNoScholarshipMessage()
{
    cout << col(RED) << "Sorry " << studentName << ", we could not find a matching scholarship right now." << col(RESET) << endl;
    cout << "Please do not lose hope! Here are some tips:" << endl;
    cout << "  - Check the official websites of the universities you like." << endl;
    cout << "  - Ask the university Financial Aid Office about help for students." << endl;
    cout << "  - Keep your marks high; many scholarships depend on marks." << endl;
    cout << "  - Apply again next year because rules and limits change." << endl;
}

void countResultTypes(int &grantCount, int &loanCount, int &confirmCount)
{
    grantCount = 0;
    loanCount = 0;
    confirmCount = 0;
    for (int i = 0; i < eligibleCount; i++)
    {
        if (resultTags[i] == "GRANT")
        {
            grantCount = grantCount + 1;
        }
        else if (resultTags[i] == "LOAN")
        {
            loanCount = loanCount + 1;
        }
        else
        {
            confirmCount = confirmCount + 1;
        }
    }
}

void showQuickSummary()
{
    cout << endl;
    printBoxTitle("QUICK SUMMARY");
    for (int i = 0; i < eligibleCount; i++)
    {
        cout << " " << (i + 1) << ". " << resultNames[i] << " "
             << col(tagColor(resultTags[i])) << "[" << resultTags[i] << "]" << col(RESET) << endl;
    }
    cout << endl;
    int grantCount;
    int loanCount;
    int confirmCount;
    countResultTypes(grantCount, loanCount, confirmCount);
    cout << col(BOLD) << " Grants: " << grantCount << "  |  Loans: " << loanCount
         << "  |  To confirm: " << confirmCount << col(RESET) << endl << endl;
    cout << " [GRANT] = possible grant category; final award is not guaranteed" << endl;
    cout << " [LOAN] = amount may need to be repaid; read the agreement carefully" << endl;
    cout << " [CONDITIONAL / CONFIRM] = check the official website first" << endl;
}

void saveResultToFile()
{
    int grantCount;
    int loanCount;
    int confirmCount;
    countResultTypes(grantCount, loanCount, confirmCount);

    ofstream outFile("scholarship_result.txt");
    if (!outFile)
    {
        cout << col(RED) << "Sorry, the file could not be created." << col(RESET) << endl;
        return;
    }

    outFile << "PAKISTAN SCHOLARSHIP ELIGIBILITY FINDER - RESULT" << endl;
    outFile << "================================================" << endl;
    outFile << "Name         : " << studentName << endl;
    outFile << "Province     : " << getProvinceName(province) << endl;
    outFile << "Family income: Rs. " << familyIncome << " (" << getIncomeGroup(familyIncome) << ")" << endl;
    outFile << "Marks        : Matric " << matricPercent << "%, Inter " << interPercent << "%" << endl;
    outFile << "------------------------------------------------" << endl;
    outFile << "Possible scholarship matches: " << eligibleCount << endl;
    for (int i = 0; i < eligibleCount; i++)
    {
        outFile << (i + 1) << ". " << resultNames[i] << " [" << resultTags[i] << "]" << endl;
    }
    outFile << "------------------------------------------------" << endl;
    outFile << "Grants: " << grantCount << "  Loans: " << loanCount << "  To confirm: " << confirmCount << endl;
    outFile << "Income limits and percentages change every year." << endl;
    outFile << "Please check the official website for final confirmation." << endl;
    outFile.close();

    cout << col(GREEN) << "Result saved in the file scholarship_result.txt" << col(RESET) << endl;
}

void showSavedResult()
{
    string line;
    ifstream inFile("scholarship_result.txt");

    cout << endl;
    printBoxTitle("LAST SAVED RESULT");
    if (!inFile)
    {
        cout << col(YELLOW) << "No saved result found. Run option 1 and choose to save the result." << col(RESET) << endl;
        return;
    }
    while (getline(inFile, line))
    {
        cout << line << endl;
    }
    inFile.close();
}

void showEligibleScholarships()
{
    eligibleCount = 0;

    showProfileSummary();

    cout << endl;
    printBoxTitle("POSSIBLE SCHOLARSHIP MATCHES");
    showNote("A match is only a starting point. Confirm the latest official criteria before applying.");

    checkHecNeedBased();
    checkEhsaas();
    checkHecBalochistan();
    checkHecGilgitBaltistan();
    checkLumsNop();
    checkLumsFinancialAid();
    checkIbaNthp();
    checkIbaOgdcl();
    checkIbaSindhFoundation();
    checkIbaPeef();
    checkIbaUsaid();
    checkHabibUniversity();
    checkGiki();
    checkFastNuces();
    checkNustNeedBased();
    checkNustMerit();
    checkPeefBachelor();
    checkPeefSpecialQuota();
    checkHonhaar();
    checkSeef();
    checkBeef();
    checkCmeefKp();
    checkIhsanTrustLoan();

    if (eligibleCount == 0)
    {
        showNoScholarshipMessage();
    }
    else
    {
        showQuickSummary();
    }

    showBonusMessages();

    cout << endl;
    printBoxTitle("TOTAL POSSIBLE MATCHES: " + intToText(eligibleCount));
    cout << "Match: ";
    showProgressBar(eligibleCount, 23);
    cout << endl;
    cout << "NOTE: These are preliminary matches based on the rules currently coded." << endl;
    cout << "The program does not submit applications or contact scholarship providers." << endl;
    cout << "Check official sources for current eligibility, deadlines and required documents." << endl;
    showDisclaimer();

    cout << endl;
    if (readChoice("Save this result in a text file? (1 = Yes, 2 = No): ", 1, 2) == 1)
    {
        saveResultToFile();
    }
}

int main()
{
    int menuChoice;

    showWelcome();

    do
    {
        showMenu();
        menuChoice = readChoice("Enter your choice (1-9): ", 1, 9);

        switch (menuChoice)
        {
            case 1:
                takeStudentInput();
                showEligibleScholarships();
                waitForEnter();
                break;
            case 2:
                showAllScholarships();
                waitForEnter();
                break;
            case 3:
                showScholarshipDetails();
                waitForEnter();
                break;
            case 4:
                searchScholarships();
                waitForEnter();
                break;
            case 5:
                showDocumentChecklist();
                waitForEnter();
                break;
            case 6:
                showApplicationTips();
                waitForEnter();
                break;
            case 7:
                showSavedResult();
                waitForEnter();
                break;
            case 8:
                changeColors();
                break;
            case 9:
                cout << endl << "Thank you for using the program. Good luck!" << endl;
                break;
        }
    } while (menuChoice != 9);

    return 0;
}

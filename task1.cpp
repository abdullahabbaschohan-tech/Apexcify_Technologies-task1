#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

// Function to convert letter grade to grade points (4.0 scale)
double getGradePoints(string grade) {
    grade[0] = toupper(grade[0]);
    if (grade.length() > 1) {
        grade[1] = toupper(grade[1]);
    }

    if (grade == "A" || grade == "A+")  return 4.00;
    if (grade == "A-")                  return 3.70;
    if (grade == "B+")                  return 3.30;
    if (grade == "B")                   return 3.00;
    if (grade == "B-")                  return 2.70;
    if (grade == "C+")                  return 2.30;
    if (grade == "C")                   return 2.00;
    if (grade == "C-")                  return 1.70;
    if (grade == "D+")                  return 1.30;
    if (grade == "D")                   return 1.00;
    if (grade == "F")                   return 0.00;

    return -1; // Invalid grade
}

// Function to validate credit hours
bool isValidCredit(double credit) {
    return (credit > 0 && credit <= 6); // Most courses are 1–6 credits
}

int main() {
    int numCourses;
    vector<string> courseGrades;
    vector<double> courseCredits;
    vector<double> gradePoints;

    cout << "========================================\n";
    cout << "     CGPA CALCULATOR (4.0 SCALE)       \n";
    cout << "========================================\n\n";

    // Input number of courses
    while (true) {
        cout << "Enter the number of courses: ";
        if (cin >> numCourses && numCourses > 0 && numCourses <= 20) {
            cin.ignore(); // Clear buffer
            break;
        } else {
            cout << "Please enter a valid number (1-20).\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    double totalCredits = 0.0;
    double totalGradePoints = 0.0;

    cout << "\nEnter course details:\n";
    cout << string(50, '-') << endl;

    for (int i = 1; i <= numCourses; i++) {
        string grade;
        double credit;
        double points;

        cout << "\nCourse " << i << ":\n";

        // Input and validate grade
        while (true) {
            cout << "   Enter grade (e.g., A, A-, B+, C, F): ";
            cin >> grade;

            points = getGradePoints(grade);
            if (points >= 0) {
                break;
            } else {
                cout << "   Invalid grade! Please try again.\n";
            }
        }

        // Input and validate credit hours
        while (true) {
            cout << "   Enter credit hours (e.g., 3.0): ";
            if (cin >> credit && isValidCredit(credit)) {
                break;
            } else {
                cout << "   Invalid credit hours! Must be between 0.5 and 6.0\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }

        // Store data
        courseGrades.push_back(grade);
        courseCredits.push_back(credit);
        gradePoints.push_back(points);

        totalCredits += credit;
        totalGradePoints += points * credit;
    }

    // Calculate CGPA
    double cgpa = (totalCredits > 0) ? (totalGradePoints / totalCredits) : 0.0;

    // Display results
    cout << "\n" << string(60, '=') << endl;
    cout << "                RESULTS                  \n";
    cout << string(60, '=') << endl;

    cout << left << setw(12) << "Course"
         << setw(12) << "Grade"
         << setw(15) << "Credits"
         << setw(15) << "Grade Points"
         << "Quality Points\n";
    cout << string(60, '-') << endl;

    for (int i = 0; i < numCourses; i++) {
        double qualityPoints = gradePoints[i] * courseCredits[i];
        cout << left << setw(12) << (i + 1)
             << setw(12) << courseGrades[i]
             << setw(15) << fixed << setprecision(1) << courseCredits[i]
             << setw(15) << fixed << setprecision(2) << gradePoints[i]
             << fixed << setprecision(2) << qualityPoints << endl;
    }

    cout << string(60, '-') << endl;
    cout << right << setw(39) << "Total Credits: " << fixed << setprecision(1) << totalCredits << endl;
    cout << setw(39) << "Total Quality Points: " << fixed << setprecision(2) << totalGradePoints << endl;
    cout << string(60, '-') << endl;

    cout << setw(45) << "CGPA: " << fixed << setprecision(3) << cgpa << endl;
    cout << string(60, '=') << endl;

    // CGPA Classification
    cout << "\nCGPA Classification:\n";
    if (cgpa >= 3.85)      cout << "→ First Class Honours (Distinction)\n";
    else if (cgpa >= 3.50) cout << "→ First Class Honours\n";
    else if (cgpa >= 3.00) cout << "→ Second Class Upper\n";
    else if (cgpa >= 2.50) cout << "→ Second Class Lower\n";
    else if (cgpa >= 2.00) cout << "→ Third Class\n";
    else if (cgpa >= 1.00) cout << "→ Pass\n";
    else                   cout << "→ Fail\n";

    cout << "\nThank you for using CGPA Calculator!\n";

    return 0;
}

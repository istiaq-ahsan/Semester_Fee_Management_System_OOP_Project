#include<bits/stdc++.h>
#include <iomanip>
using namespace std;

// ABSTRACT BASE CLASS =====================================
class FeeCalculable {
public:
    
    virtual double calculateFee() const = 0;
    virtual void displayInfo() const = 0;
    virtual ~FeeCalculable() {} 
};

// COURSE CLASS ============================================
class Course : public FeeCalculable {
private:
    string courseCode;
    double creditHours;
    double costPerCreditHour;

public:
    Course(string code = "", double credits = 0, double cost = 0.0)
        : courseCode(code), creditHours(credits), costPerCreditHour(cost) {}

    string getCourseCode() const {
        return courseCode;
    }

    double getCreditHours() const {
        return creditHours;
    }

    double getCostPerCreditHour() const {
        return costPerCreditHour;
    }

    double calculateFee() const override {
        return creditHours * costPerCreditHour;
    }

    void displayInfo() const override {
        cout << left << setw(15) << courseCode
             << setw(15) << creditHours
             << setw(20) << fixed << setprecision(2) << costPerCreditHour
             << setw(15) << calculateFee() << endl;
    }
};

// STUDENT CLASS ============================================
class Student {
private:
    string studentName;
    string studentID;
    vector<Course*> registeredCourses;

public:
    Student(string name = "", string id = "")
        : studentName(name), studentID(id) {}

    ~Student() {
        for (Course* course : registeredCourses) {
            delete course;
        }
        registeredCourses.clear();
    }

    string getStudentName() const {
        return studentName;
    }

    string getStudentID() const {
        return studentID;
    }

    void addCourse(Course* course) {
        registeredCourses.push_back(course);
    }

    double getTotalCreditHours() const {
        double total = 0;
        for (const Course* course : registeredCourses) {
            total += course->getCreditHours();
        }
        return total;
    }

    double getTotalSemesterFee() const {
        double total = 0.0;
        for (const FeeCalculable* course : registeredCourses) {
            total += course->calculateFee();
        }
        return total;
    }

    void displaySummary() const {
        cout << "\n";
        cout << "========================================\n";
        cout << "    SEMESTER FEE SUMMARY REPORT\n";
        cout << "========================================\n\n";
        
        cout << "Student Name: " << getStudentName() << endl;
        cout << "Student ID:   " << getStudentID() << endl;
        cout << "\n----------------------------------------\n";
        cout << "REGISTERED COURSES:\n";
        cout << "----------------------------------------\n";
        
        cout << left << setw(15) << "Course Code"
             << setw(15) << "Credit Hours"
             << setw(20) << "Cost/Credit Hour"
             << setw(15) << "Course Fee" << endl;
        cout << string(65, '-') << endl;

        for (const FeeCalculable* course : registeredCourses) {
            course->displayInfo();
        }

        cout << string(65, '-') << endl;
        cout << "\nTotal Credit Hours: " << getTotalCreditHours() << endl;
        cout << fixed << setprecision(2);
        cout << "Total Semester Fee: " << getTotalSemesterFee() << " (BDT)" << endl;
        cout << "\n========================================\n";
    }
};

// MAIN FUNCTION ============================================
int main() {
    string name, id, courseCode;
    int numCourses;
    double credits, cost;

    cout << "========================================\n";
    cout << "  SEMESTER FEE MANAGEMENT SYSTEM\n";
    cout << "========================================\n\n";

    cout << "Enter Student Name: ";
    getline(cin, name);
    cout << "Enter Student ID: ";
    getline(cin, id);

    Student student(name, id);

    cout << "\nHow many courses do you want to register? ";
    cin >> numCourses;
    cin.ignore(); 

    for (int i = 0; i < numCourses; i++) {
        cout << "\n--- Course " << (i + 1) << " ---\n";
        
        cout << "Enter Course Code: ";
        getline(cin, courseCode);
        
        cout << "Enter Credit Hours: ";
        cin >> credits;
        
        cout << "Enter Cost per Credit Hour: (BDT) ";
        cin >> cost;
        cin.ignore(); 

        Course* course = new Course(courseCode, credits, cost);
        student.addCourse(course);
    }

    student.displaySummary();

    return 0;
}
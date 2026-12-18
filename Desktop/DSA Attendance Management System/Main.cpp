#include <iostream>
#include <string>
using namespace std;
struct AttendanceRecord {
    string studentName;
    int studentID;
    int totalClasses;
    int attendedClasses;
    string attendanceDate; 
   
    float getAttendancePercentage() {
        if (totalClasses <= 0) {
            return 0; 
        }
        return (attendedClasses / (float)totalClasses) * 100;
    }
};
//  another structure
struct Node {
    AttendanceRecord record;
    Node* next;
};
Node* head = NULL; 
const string TEACHER_PASSWORD = "teacher19";
const string STUDENT_PASSWORD = "student19";
const string DEPT_HEAD_PASSWORD = "head19"; 
//add stu 
void addStudent() {
	Node* newNode = new Node;
    cout << "Enter student name: ";
    cin >> ws; 
    getline(cin, newNode->record.studentName); 
    cout << "Enter student ID: ";
    cin >> newNode->record.studentID; 
    newNode->record.attendedClasses = 0; //  set attended class to 0

    // student is primary key
    Node* temp = head; 
    while (temp != NULL) {
        if (temp->record.studentID == newNode->record.studentID) {
            cout << "Student ID already exists! Please enter a unique ID.\n";
             delete newNode;// remove the the existed ids node
            return; 
        }
        temp = temp->next;
    }
    newNode->next = NULL; 

    if (head == NULL) {
        head = newNode; 
    } else {
        temp = head;
        while (temp->next != NULL) { 
            temp = temp->next;
        }
        temp->next = newNode; 
    }
    cout << "Student added successfully!\n";
}
// set the total class
void setTotalClasses() {
    cout << "Enter total number of classes: ";
    int total;
    cin >> total;

    Node* temp = head; 
    while (temp != NULL) {
        temp->record.totalClasses = total; // Set total classes for each student
        temp = temp->next; 
    }
    cout << "Total classes set for all students.\n";
}
// mark attendance
void markAttendance() {
    if (head == NULL) {
        cout << "No students available. Please add students first.\n";
        return;
    }
    // List all students
    cout << "\n--- Students List ---\n";
    Node* temp = head; 
    while (temp != NULL) {
        cout << "ID: " << temp->record.studentID << ", Name: " << temp->record.studentName << endl;
        temp = temp->next;
    }
//date of attendance marked
    string date;
    cout << "Enter the date (DD/MM/YYYY): ";
    cin >> date;

    // Mark attendance for each student
    temp = head; // Reset temp to head
    while (temp != NULL) {
        string response;
        cout << "\nIs student " << temp->record.studentName << " (ID: " << temp->record.studentID << ") present? (yes/no): ";
        cin >> response;

        if (response == "yes") {
            temp->record.attendedClasses++; 
            temp->record.attendanceDate = date; // Set attendance date for the present student
            cout << "Attendance marked as present for " << temp->record.studentName << " on " << date << ".\n";
        } else {
        	 temp->record.attendanceDate = date; 
            cout << "Attendance marked as absent for " << temp->record.studentName<< " on " << date  << ".\n";
        }
        temp = temp->next;
    }
}
// attendance percentages 
void calculateAttendancePercentage() {
    if (head == NULL) {
        cout << "No students available.\n";
        return;
    }
    cout << "\n--- Attendance Percentages ---\n";
    Node* temp = head; 
    while (temp != NULL) {
        cout << "Student ID: " << temp->record.studentID
             << ", Name: " << temp->record.studentName
             << ", Total Classes: " << temp->record.totalClasses
             << ", Attended Classes: " << temp->record.attendedClasses
             << ", Missed Classes: " << (temp->record.totalClasses - temp->record.attendedClasses)
             << ", Percentage: " << temp->record.getAttendancePercentage() << "%\n";
        temp = temp->next; 
    }
}
// view attendance records for dept_head
void viewAllAttendanceRecords() {
    if (head == NULL) {
        cout << "No students available.\n";
        return;
    }
    cout << "\n--- All Attendance Records ---\n";
    Node* temp = head; 
    while (temp != NULL) {
        cout << "Student ID: " << temp->record.studentID
             << ", Name: " << temp->record.studentName
             << ", Total Classes: " << temp->record.totalClasses
             << ", Attended Classes: " << temp->record.attendedClasses
             << ", Missed Classes: " << (temp->record.totalClasses - temp->record.attendedClasses)
             << ", Percentage: " << temp->record.getAttendancePercentage() << "%\n";
        temp = temp->next; 
    }
}
// edit student data
void editStudentDetails() {
    if (head == NULL) {
        cout << "No students available.\n";
        return;
    }
    cout << "Enter student ID to edit details: ";
    int id;
    cin >> id;

    Node* temp = head; 
    while (temp != NULL) {
        if (temp->record.studentID == id) {
            cout << "Enter new name: ";
            cin >> ws; 
            getline(cin, temp->record.studentName); 
            cout << "Student details updated successfully.\n";
            return; 
        }
        temp = temp->next; 
    }
    cout << "No student found with ID: " << id << "\n";
}
//  search student by  its ID
void searchStudentByID() {
    if (head == NULL) {
        cout << "No students available.\n";
        return;
    }
    cout << "Enter student ID to search: ";
    int id;
    cin >> id;
    Node* temp = head; 
    while (temp != NULL) {
        if (temp->record.studentID == id) {
            cout << "Student ID: " << temp->record.studentID
                 << ", Name: " << temp->record.studentName
                 << ", Total Classes: " << temp->record.totalClasses
                 << ", Attended Classes: " << temp->record.attendedClasses
                 << ", Missed Classes: " << (temp->record.totalClasses - temp->record.attendedClasses)
                 << ", Percentage: " << temp->record.getAttendancePercentage() << "%\n";
            return; 
        }
        temp = temp->next; 
    }
    cout << "No student found with ID: " << id << "\n";
}
//  teacher acces menu
void teacherMenu() {
    while (true) {
        cout << "\n--- Teacher Menu ---\n";
        cout << "1. Mark Attendance\n";
        cout << "2. Set Total Classes\n";
        cout << "3. Calculate Attendance Percentage\n";
        cout << "4. Edit Student Details\n";
        cout << "5. Search Student by ID\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;
        switch (choice) {
        case 1:
            markAttendance();
            break;
        case 2:
            setTotalClasses();
            break;
        case 3:
            calculateAttendancePercentage();
            break;
        case 4:
            editStudentDetails();
            break;
        case 5:
            searchStudentByID();
            break;
        case 6:
            return;
        default:
            cout << "Invalid choice!\n";
        }
    }
}
// student  acces menu
void studentMenu() {
    while (true) {
        cout << "\n--- Student Menu ---\n";
        cout << "1. View Attendance Records\n";
        cout << "2. Exit\n";
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;
        switch (choice) {
        case 1:
            searchStudentByID();
            break;
        case 2:
            return;
        default:
            cout << "Invalid choice!\n";
        }
    }
}
// dept_head access menu
void dept_headMenu() {
    while (true) {
        cout << "\n--- Head Menu ---\n";
        cout << "1. Add Student\n";
        cout << "2. View All Attendance Records\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;

        switch (choice) {
        case 1:
            addStudent();
            break;
        case 2:
            viewAllAttendanceRecords();
            break;
        case 3:
            return;
        default:
            cout << "Invalid choice!\n";
        }
    }
}
//authenticatation
void authenticate() {
    cout << "Enter password: ";
    string password;
    cin >> password;
    if (password == TEACHER_PASSWORD) {
        teacherMenu();
    } else if (password == STUDENT_PASSWORD) {
        studentMenu();
    } else if (password == DEPT_HEAD_PASSWORD) {
        dept_headMenu();
    } else {
        cout << "Incorrect password!\n";
    }}
int main(){
    while (true) {
        cout << "\n--- Attendance System ---\n";
        authenticate();
    }
    return 0;}
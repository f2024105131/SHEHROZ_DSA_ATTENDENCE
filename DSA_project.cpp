#include <iostream>
#include <string>
using namespace std;

// Student Node for Linked List
struct StudentNode {
    int roll;
    string name;
    bool present;
    StudentNode* next;
    
    StudentNode(int r, string system("clear");n) {
        roll = r;
        name = n;
        present = false;
        next = nullptr;
    }
};
system("clear");system("clear");
// Simplified Attendance System
class AttendanceSystem {
private:
    StudentNode* head;
    int total;
    
    void clearScreen() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }
    
    void pressEnter() {
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }
    
    StudentNode* findStudent(int roll) {
        StudentNode* current = head;
        while (current != nullptr) {
            if (current->roll == roll) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }
    
public:
    AttendanceSystem() {
        head = nullptr;
        total = 0;
    }
    
    ~AttendanceSystem() {
        // Clean up all nodes
        StudentNode* current = head;
        while (current != nullptr) {
            StudentNode* next = current->next;
            delete current;
            current = next;
        }
    }
    
    void showHeader(string title) {
        clearScreen();
        cout << "═══════════════════════════════════════\n";
        cout << "     STUDENT ATTENDANCE SYSTEM\n";
        cout << "═══════════════════════════════════════\n";
        cout << title << "\n";
        cout << "───────────────────────────────────────\n";
    }
    
    // Feature 1: Add Student
    void addStudent() {
        showHeader("ADD STUDENT");
        
        int roll;
        string name;
        
        cout << "Enter Roll Number: ";
        cin >> roll;
        cin.ignore();
        
        if (findStudent(roll) != nullptr) {
            cout << "\n✗ Student with this roll already exists!\n";
            pressEnter();
            return;
        }
        
        cout << "Enter Name: ";
        getline(cin, name);
        
        // Create new node
        StudentNode* newNode = new StudentNode(roll, name);
        
        // Add to beginning of linked list
        newNode->next = head;
        head = newNode;
        
        total++;
        cout << "\n✓ Student added successfully!\n";
        pressEnter();
    }
    
    // Feature 2: Mark Attendance
    void markAttendance() {
        showHeader("MARK ATTENDANCE");
        
        if (total == 0) {
            cout << "No students to mark attendance!\n";
            pressEnter();
            return;
        }
        
        cout << "Total Students: " << total << "\n\n";
        
        StudentNode* current = head;
        int count = 1;
        
        while (current != nullptr) {
            cout << count << ". Roll: " << current->roll << " | Name: " << current->name << "\n";
            cout << "   Current: " << (current->present ? "Present ✓" : "Absent ✗") << "\n";
            
            char choice;
            cout << "   Mark as Present? (Y/N): ";
            cin >> choice;
            current->present = (toupper(choice) == 'Y');
            cout << endl;
            
            current = current->next;
            count++;
        }
        
        cout << "\n✓ Attendance marked!\n";
        pressEnter();
    }
    
    // Feature 3: Delete Student
    void deleteStudent() {
        showHeader("DELETE STUDENT");
        
        if (total == 0) {
            cout << "No students to delete!\n";
            pressEnter();
            return;
        }
        
        int roll;
        cout << "Enter Roll Number to delete: ";
        cin >> roll;
        
        StudentNode* current = head;
        StudentNode* prev = nullptr;
        
        // Find the node to delete
        while (current != nullptr && current->roll != roll) {
            prev = current;
            current = current->next;
        }
        
        if (current == nullptr) {
            cout << "\n✗ Student not found!\n";
            pressEnter();
            return;
        }
        
        // Delete from beginning
        if (current == head) {
            head = head->next;
        }
        // Delete from middle or end
        else {
            prev->next = current->next;
        }
        
        delete current;
        total--;
        cout << "\n✓ Student deleted!\n";
        pressEnter();
    }
    
    // Feature 4: Show All Students
    void showAllStudents() {
        showHeader("ALL STUDENTS");
        
        if (total == 0) {
            cout << "No students in the system.\n";
        } else {
            cout << "Total Students: " << total << "\n\n";
            
            StudentNode* current = head;
            int index = 1;
            int presentCount = 0;
            
            while (current != nullptr) {
                cout << index << ". ";
                cout << "[" << current->roll << "] " << current->name;
                cout << " - " << (current->present ? "Present ✓" : "Absent ✗") << endl;
                
                if (current->present) presentCount++;
                current = current->next;
                index++;
            }
            
            cout << "\nSummary: " << presentCount << " Present | " 
                 << total - presentCount << " Absent\n";
        }
        pressEnter();
    }
    
    void showMenu() {
        clearScreen();
        cout << "═══════════════════════════════════════\n";
        cout << "     STUDENT ATTENDANCE SYSTEM\n";
        cout << "═══════════════════════════════════════\n";
        cout << "Total Students: " << total << "\n\n";
        
        cout << "1. Add Student\n";
        cout << "2. Mark Attendance\n";
        cout << "3. Delete Student\n";
        cout << "4. Show All Students\n";
        cout << "0. Exit\n\n";
        
        cout << "Enter choice: ";
    }
    
    void run() {
        int choice;
        
        do {
            showMenu();
            cin >> choice;
            
            switch (choice) {
                case 1: addStudent(); break;
                case 2: markAttendance(); break;
                case 3: deleteStudent(); break;
                case 4: showAllStudents(); break;
                case 0: 
                    showHeader("GOODBYE!");
                    cout << "Thank you for using the system!\n";
                    break;
                default: 
                    cout << "\nInvalid choice! Please try again.\n";
                    pressEnter();
                    break;
            }
            
        } while (choice != 0);
    }
};

// Main Function
int main() {
    AttendanceSystem system;
    system.run();
    return 0;
}
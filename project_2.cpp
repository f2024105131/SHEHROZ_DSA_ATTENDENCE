#include <iostream>
#include <string>
//#include <conio.h>  // ADD THIS LINE for _getch()
using namespace std;

// Structure for a Station/Stop
struct Station {
    string name;
    int stopTime;
    int travelTimeToNext;
    Station* next;
    
    // Constructor
    Station(string n, int st, int tt) {
        name = n;
        stopTime = st;
        travelTimeToNext = tt;
        next = nullptr;
    }
};

// Route Planner Class
class RoutePlanner {
private:
    Station* head;
    Station* tail;
    string routeName;
    
public:
    // Constructor
    RoutePlanner(string name) {
        head = nullptr;
        tail = nullptr;
        routeName = name;
    }
    
    // Destructor
    ~RoutePlanner() {
        Station* current = head;
        while (current != nullptr) {
            Station* nextStation = current->next;
            delete current;
            current = nextStation;
        }
    }
    
    // 1. Add station to end
    void addStation() {
        string name;
        int stopTime, travelTime;
        
        cout << "\n--- Add Station ---\n";
        cout << "Station name: ";
        cin >> name;
        cout << "Stop time (minutes): ";
        cin >> stopTime;
        cout << "Travel to next (minutes): ";
        cin >> travelTime;
        
        Station* newStation = new Station(name, stopTime, travelTime);
        
        if (head == nullptr) {
            head = newStation;
            tail = newStation;
        } else {
            tail->next = newStation;
            tail = newStation;
        }
        
        cout << "? Station '" << name << "' added!\n";
    }
    
    // 2. Display route
    void displayRoute() {
        if (head == nullptr) {
            cout << "\nRoute is empty!\n";
            return;
        }
        
        cout << "\n=== " << routeName << " ===\n";
        cout << "-----------------------------\n";
        
        int num = 1;
        for (Station* current = head; current != nullptr; current = current->next) {
            cout << num << ". " << current->name;
            cout << " [Stop: " << current->stopTime << " min]";
            
            if (current->next != nullptr) {
                cout << " --(" << current->travelTimeToNext << " min)--> ";
            }
            
            cout << endl;
            num++;
        }
        cout << "-----------------------------\n";
    }
    
    // 3. Calculate total time
    void calculateTotalTime() {
        if (head == nullptr) {
            cout << "\nRoute is empty!\n";
            return;
        }
        
        int totalTime = 0;
        int stations = 0;
        
        for (Station* current = head; current != nullptr; current = current->next) {
            totalTime += current->stopTime;
            
            if (current->next != nullptr) {
                totalTime += current->travelTimeToNext;
            }
            
            stations++;
        }
        
        cout << "\n=== Journey Summary ===\n";
        cout << "Stations: " << stations << endl;
        cout << "Total time: " << totalTime << " minutes\n";
        cout << "  (" << totalTime/60 << "h " << totalTime%60 << "m)\n";
    }
    
    // 4. Find station
    void findStation() {
        if (head == nullptr) {
            cout << "\nRoute is empty!\n";
            return;
        }
        
        string name;
        cout << "\n--- Find Station ---\n";
        cout << "Enter station name: ";
        cin >> name;
        
        int pos = 1;
        bool found = false;
        
        for (Station* current = head; current != nullptr; current = current->next) {
            if (current->name == name) {
                cout << "\n? Station Found!\n";
                cout << "Name: " << current->name << endl;
                cout << "Position: #" << pos << endl;
                cout << "Stop time: " << current->stopTime << " min\n";
                
                if (current->next != nullptr) {
                    cout << "Next: " << current->next->name << endl;
                    cout << "Travel to next: " << current->travelTimeToNext << " min\n";
                } else {
                    cout << "Last station\n";
                }
                
                found = true;
                break;
            }
            pos++;
        }
        
        if (!found) {
            cout << "\n? Station not found!\n";
        }
    }
    
// 5. Space function 
void space() {
    cout << "\nPress ENTER to continue...\n";
    
    // Clear any remaining input
    cin.clear();
    
    // Read and discard everything until newline
    while (cin.get() != '\n') {
        // Just keep reading
    }
    
    // Now wait for Enter key
    cin.get();  
    
    system("cls");
}


    // 6. Count stations
    void countStations() {
        int count = 0;
        
        for (Station* current = head; current != nullptr; current = current->next) {
            count++;
        }
        
        cout << "\nTotal stations: " << count << endl;
    }
    
    // 7. Clear route
    void clearRoute() {
        int removed = 0;
        
        for (Station* current = head; current != nullptr;) {
            Station* nextStation = current->next;
            delete current;
            current = nextStation;
            removed++;
        }
        
        head = nullptr;
        tail = nullptr;
        cout << "\n? Route cleared! (" << removed << " stations removed)\n";
    }
    
    // 8. Function to add sample data
    void addSampleData() {
        // Create sample stations
        head = new Station("Central", 5, 10);
        head->next = new Station("Downtown", 3, 15);
        head->next->next = new Station("Airport", 7, 0);
        tail = head->next->next;
        
        cout << "\n? Sample route created with 3 stations!\n";
    }
    
    // 9. Display menu
    void showMenu() {
        cout << "\n========== MENU ==========\n";
        cout << "1. Display route\n";
        cout << "2. Add station\n";
        cout << "3. Find station\n";
        cout << "4. Calculate journey time\n";
        cout << "5. Count stations\n";
        cout << "6. Clear route\n";
        cout << "7. Add sample data\n";
        cout << "8. Exit\n";
        cout << "=========================\n";
        cout << "Choice: ";
    }
    
    // 10. Main program loop function
    void runProgram() {
        int choice;
        bool running = true;
        
        // Clear screen at start
        system("cls");
        
        // Main program loop
        while (running) {
            // Show menu
            cout << "===============================\n";
            cout << "   TRAIN/BUS ROUTE PLANNER\n";
            cout << "===============================\n";
            showMenu();
            cin >> choice;
            
            // Handle user choice
            if (choice == 1) {
                displayRoute();
                space();
            } 
            else if (choice == 2) {
                addStation();
                space();
            }
            else if (choice == 3) {
                findStation();
                space();
            }
            else if (choice == 4) {
                calculateTotalTime();
                space();
            }
            else if (choice == 5) {
                countStations();
                space();
            }
            else if (choice == 6) {
                clearRoute();
                space();
            }
            else if (choice == 7) {
                addSampleData();
                space();
            }
            else if (choice == 8) {
                cout << "\nGoodbye!\n";
                running = false;
            }
            else {
                cout << "\nInvalid choice! (1-8)\n";
                space();
            }
        }
    }
};

// Main function
int main() {
    // Create route planner object
    RoutePlanner route("City Express");
    
    // Just call ONE function to run the whole program
    route.runProgram();
    
    return 0;
}
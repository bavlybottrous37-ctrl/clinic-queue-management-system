#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

// ============================================================================
// 1. Node Structure (Single Patient in the Singly Linked List)
// ============================================================================
struct PatientNode {
    int patientID;
    string fullName;
    int age;
    string department;
    PatientNode* next;

    PatientNode(int id, const string& name, int patientAge, const string& dept)
        : patientID(id),
        fullName(name),
        age(patientAge),
        department(dept),
        next(nullptr) {
    }
};

// ============================================================================
// 2. Custom Dynamic FIFO Queue Class (Implemented from scratch without STL)
// ============================================================================
class ClinicQueue {
private:
    PatientNode* front;
    PatientNode* rear;
    int count;

public:
    ClinicQueue() : front(nullptr), rear(nullptr), count(0) {}

    // Prevent accidental shallow copying (Rule of Three)
    ClinicQueue(const ClinicQueue&) = delete;
    ClinicQueue& operator=(const ClinicQueue&) = delete;

    ~ClinicQueue() {
        while (!isEmpty()) {
            PatientNode* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
        count = 0;
    }

    bool isEmpty() const { return front == nullptr; }
    int getCount() const { return count; }

    bool idExists(int id) const {
        PatientNode* current = front;
        while (current != nullptr) {
            if (current->patientID == id) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    // Add a new patient to the rear of the queue
    void enqueue(int id, const string& name, int age, const string& dept) {
        if (idExists(id)) {
            cout << "\n[Error] Patient ID " << id << " is already in the waiting list!\n";
            return;
        }

        PatientNode* newNode = new PatientNode(id, name, age, dept);

        if (isEmpty()) {
            front = rear = newNode;
        }
        else {
            rear->next = newNode;
            rear = newNode;
        }

        count++;
        cout << "\n[Success] Patient '" << name << "' (ID: " << id << ") added to queue.\n";
        cout << "Current Position in Queue: #" << count << "\n";
    }

    // Serve and remove the patient at the front of the queue (FIFO) - O(1)
    void dequeue() {
        if (isEmpty()) {
            cout << "\n[Notice] The waiting queue is currently empty. No patients to call.\n";
            return;
        }

        PatientNode* temp = front;

        cout << "\n========================================\n";
        cout << "         CALLING NEXT PATIENT           \n";
        cout << "========================================\n";
        cout << "ID         : " << temp->patientID << "\n";
        cout << "Name       : " << temp->fullName << "\n";
        cout << "Age        : " << temp->age << "\n";
        cout << "Department : " << temp->department << "\n";
        cout << "========================================\n";

        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
        count--;
        cout << "[Info] Remaining patients in queue: " << count << "\n";
    }

    // View the next patient without removing them - O(1)
    void peek() const {
        if (isEmpty()) {
            cout << "\n[Notice] No patients are currently waiting.\n";
            return;
        }

        cout << "\n--- Next Patient in Line ---\n";
        cout << "ID: " << front->patientID
            << " | Name: " << front->fullName
            << " | Age: " << front->age
            << " | Dept: " << front->department << "\n";
    }

    // Search for a patient by ID - O(n)
    void searchByID(int targetID) const {
        if (isEmpty()) {
            cout << "\n[Notice] Queue is empty.\n";
            return;
        }

        PatientNode* current = front;
        int position = 1;

        while (current != nullptr) {
            if (current->patientID == targetID) {
                cout << "\n[Patient Found at Position #" << position << "]\n";
                cout << "ID         : " << current->patientID << "\n";
                cout << "Name       : " << current->fullName << "\n";
                cout << "Age        : " << current->age << "\n";
                cout << "Department : " << current->department << "\n";
                return;
            }
            current = current->next;
            position++;
        }

        cout << "\n[Not Found] No patient with ID " << targetID << " in the waiting list.\n";
    }

    // Search for patients by Name (partial match) - O(n)
    void searchByName(const string& targetName) const {
        if (isEmpty()) {
            cout << "\n[Notice] Queue is empty.\n";
            return;
        }

        PatientNode* current = front;
        int position = 1;
        bool found = false;

        while (current != nullptr) {
            if (current->fullName.find(targetName) != string::npos) {
                if (!found) {
                    cout << "\n--- Search Results ---\n";
                }
                cout << "Position #" << position
                    << " | ID: " << current->patientID
                    << " | Name: " << current->fullName
                    << " | Age: " << current->age
                    << " | Dept: " << current->department << "\n";
                found = true;
            }
            current = current->next;
            position++;
        }

        if (!found) {
            cout << "\n[Not Found] No patient matching '" << targetName << "'.\n";
        }
    }

    // Traverse and print the entire dynamic waiting list - O(n)
    void displayQueue() const {
        if (isEmpty()) {
            cout << "\n[Notice] The clinic waiting list is currently empty.\n";
            return;
        }

        cout << "\n===================================================================\n";
        cout << "           CURRENT CLINIC WAITING LIST (Total: " << count << ")\n";
        cout << "===================================================================\n";
        cout << left << setw(6) << "Pos"
            << setw(10) << "ID"
            << setw(25) << "Patient Name"
            << setw(8) << "Age"
            << setw(18) << "Department" << "\n";
        cout << "-------------------------------------------------------------------\n";

        PatientNode* current = front;
        int position = 1;

        while (current != nullptr) {
            cout << left << setw(6) << position
                << setw(10) << current->patientID
                << setw(25) << current->fullName
                << setw(8) << current->age
                << setw(18) << current->department << "\n";

            current = current->next;
            position++;
        }
        cout << "===================================================================\n";
    }
};

// ============================================================================
// 3. Input Validation Helper
// ============================================================================
int getValidInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "[Invalid Input] Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void printMenu() {
    cout << "\n---------------- MAIN MENU ----------------\n";
    cout << "1. Register New Patient  \n";
    cout << "2. Call Next Patient      \n";
    cout << "3. View Next Patient     \n ";
    cout << "4. Display Waiting List  \n";
    cout << "5. Search Patient by ID   \n";
    cout << "6. Search Patient by Name \n";
    cout << "7. Check Total Waiting Count\n";
    cout << "0. Exit System\n";
    cout << "-------------------------------------------\n";
}

// ============================================================================
// 4. Main Console Application
// ============================================================================
int main() {
    ClinicQueue clinic;
    int choice;

    cout << "====================================================\n";
    cout << "     CLINIC QUEUE MANAGEMENT SYSTEM (FIFO Queue)    \n";
    cout << "     Innovation University - Data Structures        \n";
    cout << "====================================================\n";

    do {
        printMenu();
        choice = getValidInt("Enter your choice: ");

        switch (choice) {
        case 1: {
            int id = getValidInt("Enter Patient ID: ");

            string name;
            cout << "Enter Patient Full Name: ";
            getline(cin, name);

            int age = getValidInt("Enter Patient Age: ");

            string dept;
            cout << "Enter Department (e.g., Dental, General, Pediatrics): ";
            getline(cin, dept);

            clinic.enqueue(id, name, age, dept);
            break;
        }
        case 2:
            clinic.dequeue();
            break;

        case 3:
            clinic.peek();
            break;

        case 4:
            clinic.displayQueue();
            break;

        case 5: {
            int searchID = getValidInt("Enter Patient ID to search: ");
            clinic.searchByID(searchID);
            break;
        }
        case 6: {
            string searchName;
            cout << "Enter Patient Name (or part of name) to search: ";
            getline(cin, searchName);
            clinic.searchByName(searchName);
            break;
        }
        case 7:
            cout << "\nTotal Patients Waiting: " << clinic.getCount() << "\n";
            break;

        case 0:
            cout << "\nShutting down system and freeing allocated memory...\n";
            cout << "Goodbye!\n";
            break;

        default:
            cout << "\n[Invalid Choice] Please select a number between 0 and 7.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
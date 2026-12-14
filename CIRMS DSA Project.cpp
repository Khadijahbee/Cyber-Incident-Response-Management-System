#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <limits>

using namespace std;

// ============================================================
// HELPER FUNCTIONS
// ============================================================
string numberToString(int value) {
    stringstream ss;
    ss << value;
    return ss.str();
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool validSeverity(string s) {
    return s == "Low" || s == "Medium" || s == "High" || s == "Critical";
}

bool validStatus(string s) {
    return s == "Pending" || s == "Investigating" || s == "Resolved";
}

bool validCategory(string s) {
    return s == "Phishing" || s == "Malware" || s == "Unauthorized Access" ||
           s == "Data Breach" || s == "Suspicious Activity";
}

// ============================================================
// MEMBER 1: MALAIKA ASIM
// INCIDENT REGISTRATION AND MANAGEMENT
// Singly Linked List: add, display, search, update, delete
// ============================================================

struct Incident {
    int id;
    string title;
    string category;
    string severity;
    string status;
};

struct IncidentNode {
    Incident data;
    IncidentNode* next;
};

class IncidentList {
private:
    IncidentNode* head;

public:
    IncidentList() { head = NULL; }

    // MEMBER 3 - AFREEN: Linear Search algorithm implementation.
    // MEMBER 1 - MALAIKA uses this method in the incident search feature.
    IncidentNode* search(int id, int &comparisons) {
        IncidentNode* current = head;
        comparisons = 0;
        while (current != NULL) {
            comparisons++;
            cout << "Comparing search ID " << id << " with incident ID "
                 << current->data.id << "...";
            if (current->data.id == id) {
                cout << " MATCH FOUND\n";
                return current;
            }
            cout << " not a match\n";
            current = current->next;
        }
        return NULL;
    }

    IncidentNode* searchQuiet(int id) {
        IncidentNode* current = head;
        while (current != NULL) {
            if (current->data.id == id) return current;
            current = current->next;
        }
        return NULL;
    }

    bool addIncident(Incident inc) {
        if (searchQuiet(inc.id) != NULL) return false;
        IncidentNode* newNode = new IncidentNode;
        newNode->data = inc;
        newNode->next = NULL;
        if (head == NULL) head = newNode;
        else {
            IncidentNode* current = head;
            while (current->next != NULL) current = current->next;
            current->next = newNode;
        }
        return true;
    }

    void displayIncidents() {
        if (head == NULL) {
            cout << "\nNo incidents registered.\n";
            return;
        }
        IncidentNode* current = head;
        cout << "\n========== ALL INCIDENTS ==========" << endl;
        while (current != NULL) {
            cout << "\nID: " << current->data.id
                 << "\nTitle: " << current->data.title
                 << "\nCategory: " << current->data.category
                 << "\nSeverity: " << current->data.severity
                 << "\nStatus: " << current->data.status
                 << "\n----------------------------------\n";
            current = current->next;
        }
    }

    void visualizeLinkedList() {
        cout << "\nLINKED LIST VISUALIZATION\nHEAD -> ";
        if (head == NULL) {
            cout << "NULL (empty list)\n";
            return;
        }
        IncidentNode* current = head;
        while (current != NULL) {
            cout << "[ID: " << current->data.id << "] -> ";
            current = current->next;
        }
        cout << "NULL\n";
        cout << "Each node stores an incident record and a pointer to the next node.\n";
    }

    bool updateIncident(int id) {
        int comparisons = 0;
        IncidentNode* found = search(id, comparisons);
        if (found == NULL) return false;

        string value;
        cout << "Enter new title: ";
        getline(cin, value);
        if (value.length() > 0) found->data.title = value;

        cout << "Enter category (Phishing/Malware/Unauthorized Access/Data Breach/Suspicious Activity): ";
        getline(cin, value);
        if (value.length() > 0) {
            if (!validCategory(value)) {
                cout << "Invalid category. Keeping previous category.\n";
            } else found->data.category = value;
        }

        cout << "Enter severity (Low/Medium/High/Critical): ";
        getline(cin, value);
        if (value.length() > 0) {
            if (!validSeverity(value)) cout << "Invalid severity. Keeping previous severity.\n";
            else found->data.severity = value;
        }

        cout << "Enter status (Pending/Investigating/Resolved): ";
        getline(cin, value);
        if (value.length() > 0) {
            if (!validStatus(value)) cout << "Invalid status. Keeping previous status.\n";
            else found->data.status = value;
        }
        return true;
    }

    bool updateStatus(int id, string status) {
        IncidentNode* found = searchQuiet(id);
        if (found == NULL) return false;
        found->data.status = status;
        return true;
    }

    bool deleteIncident(int id) {
        if (head == NULL) return false;
        if (head->data.id == id) {
            IncidentNode* temp = head;
            head = head->next;
            delete temp;
            return true;
        }
        IncidentNode* current = head;
        while (current->next != NULL) {
            if (current->next->data.id == id) {
                IncidentNode* temp = current->next;
                current->next = temp->next;
                delete temp;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    int severityRank(string severity) {
        if (severity == "Critical") return 4;
        if (severity == "High") return 3;
        if (severity == "Medium") return 2;
        return 1;
    }

    int count() {
        int total = 0;
        IncidentNode* current = head;
        while (current != NULL) { total++; current = current->next; }
        return total;
    }

    // MEMBER 3 - AFREEN: BUBBLE SORT ALGORITHM
    // Sorts by severity or incident ID and displays before/after results.
    void bubbleSort(int sortChoice) {
        int n = count();
        if (n < 2) {
            cout << "Not enough records to sort.\n";
            return;
        }
        cout << "\nBEFORE SORTING:\n";
        displayIncidents();
        bool swapped;
        int pass = 1;
        do {
            swapped = false;
            IncidentNode* current = head;
            cout << "\nBubble Sort Pass " << pass << ":\n";
            while (current != NULL && current->next != NULL) {
                bool shouldSwap = false;
                if (sortChoice == 1) {
                    shouldSwap = severityRank(current->data.severity) <
                                 severityRank(current->next->data.severity);
                } else {
                    shouldSwap = current->data.id > current->next->data.id;
                }
                cout << "Compare ID " << current->data.id << " and ID "
                     << current->next->data.id;
                if (shouldSwap) {
                    Incident temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                    swapped = true;
                    cout << " -> swapped\n";
                } else cout << " -> no swap\n";
                current = current->next;
            }
            pass++;
        } while (swapped);
        cout << "\nAFTER SORTING:\n";
        displayIncidents();
        cout << "Optimized Bubble Sort uses a swap flag to stop early if no swaps occur.\n";
    }

    // MEMBER 3 - AFREEN: DASHBOARD AND REPORTING
    void dashboard() {
        int total = 0, pending = 0, investigating = 0, resolved = 0;
        int low = 0, medium = 0, high = 0, critical = 0;
        IncidentNode* current = head;
        while (current != NULL) {
            total++;
            if (current->data.status == "Pending") pending++;
            else if (current->data.status == "Investigating") investigating++;
            else if (current->data.status == "Resolved") resolved++;
            if (current->data.severity == "Low") low++;
            else if (current->data.severity == "Medium") medium++;
            else if (current->data.severity == "High") high++;
            else if (current->data.severity == "Critical") critical++;
            current = current->next;
        }
        cout << "\n========== DASHBOARD AND REPORT =========="
             << "\nTotal incidents: " << total
             << "\nStatus-wise counts:"
             << "\nPending: " << pending
             << "\nInvestigating: " << investigating
             << "\nResolved: " << resolved
             << "\nSeverity-wise counts:"
             << "\nLow: " << low
             << "\nMedium: " << medium
             << "\nHigh: " << high
             << "\nCritical: " << critical << endl;
    }

    // File handling support: save all incident records.
    void saveToFile(string fileName) {
        ofstream file(fileName.c_str());
        if (!file) {
            cout << "Unable to open file for saving.\n";
            return;
        }
        IncidentNode* current = head;
        while (current != NULL) {
            file << current->data.id << "|"
                 << current->data.title << "|"
                 << current->data.category << "|"
                 << current->data.severity << "|"
                 << current->data.status << endl;
            current = current->next;
        }
        file.close();
    }

    // File handling support: load saved records at startup.
    void loadFromFile(string fileName) {
        ifstream file(fileName.c_str());
        if (!file) return;
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string idText, title, category, severity, status;
            if (!getline(ss, idText, '|')) continue;
            if (!getline(ss, title, '|')) continue;
            if (!getline(ss, category, '|')) continue;
            if (!getline(ss, severity, '|')) continue;
            if (!getline(ss, status, '|')) continue;
            stringstream idStream(idText);
            Incident inc;
            idStream >> inc.id;
            inc.title = title;
            inc.category = category;
            inc.severity = severity;
            inc.status = status;
            if (validSeverity(inc.severity) && validStatus(inc.status)) addIncident(inc);
        }
        file.close();
    }

    int nextAvailableID() {
        int largest = 0;
        IncidentNode* current = head;
        while (current != NULL) {
            if (current->data.id > largest) largest = current->data.id;
            current = current->next;
        }
        return largest + 1;
    }

    ~IncidentList() {
        while (head != NULL) {
            IncidentNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ============================================================
// MEMBER 2: KHADIJAH SHAFIQ
// INVESTIGATION QUEUE AND INCIDENT HISTORY STACK
// ============================================================

struct QueueNode {
    int incidentID;
    QueueNode* next;
};

class InvestigationQueue {
private:
    QueueNode* front;
    QueueNode* rear;
public:
    InvestigationQueue() { front = NULL; rear = NULL; }

    void displayQueue() {
        if (front == NULL) { cout << "Queue: EMPTY\n"; return; }
        QueueNode* current = front;
        cout << "FRONT -> ";
        while (current != NULL) {
            cout << "[" << current->incidentID << "] -> ";
            current = current->next;
        }
        cout << "NULL <- REAR\n";
    }

    void enqueue(int id) {
        cout << "\nQueue BEFORE enqueue:\n";
        displayQueue();
        QueueNode* newNode = new QueueNode;
        newNode->incidentID = id;
        newNode->next = NULL;
        if (rear == NULL) front = rear = newNode;
        else { rear->next = newNode; rear = newNode; }
        cout << "Queue AFTER enqueue of incident " << id << ":\n";
        displayQueue();
    }

    int dequeue() {
        cout << "\nQueue BEFORE dequeue:\n";
        displayQueue();
        if (front == NULL) return -1;
        QueueNode* temp = front;
        int id = temp->incidentID;
        front = front->next;
        if (front == NULL) rear = NULL;
        delete temp;
        cout << "Queue AFTER dequeue of incident " << id << ":\n";
        displayQueue();
        return id;
    }

    bool contains(int id) {
        QueueNode* current = front;
        while (current != NULL) {
            if (current->incidentID == id) return true;
            current = current->next;
        }
        return false;
    }

    ~InvestigationQueue() {
        while (front != NULL) {
            QueueNode* temp = front;
            front = front->next;
            delete temp;
        }
    }
};

struct ActionNode {
    string action;
    ActionNode* next;
};

class ActionStack {
private:
    ActionNode* top;
public:
    ActionStack() { top = NULL; }

    void displayHistory() {
        if (top == NULL) { cout << "Stack: EMPTY\n"; return; }
        ActionNode* current = top;
        cout << "TOP\n |\n";
        while (current != NULL) {
            cout << "[" << current->action << "]\n |\n";
            current = current->next;
        }
        cout << "BOTTOM\n";
    }

    void push(string action) {
        cout << "\nStack BEFORE push:\n";
        displayHistory();
        ActionNode* newNode = new ActionNode;
        newNode->action = action;
        newNode->next = top;
        top = newNode;
        cout << "Stack AFTER push:\n";
        displayHistory();
    }

    bool pop() {
        cout << "\nStack BEFORE pop:\n";
        displayHistory();
        if (top == NULL) {
            cout << "Stack is empty. Nothing to pop.\n";
            return false;
        }
        ActionNode* temp = top;
        cout << "Popped action: " << temp->action << endl;
        top = top->next;
        delete temp;
        cout << "Stack AFTER pop:\n";
        displayHistory();
        return true;
    }

    ~ActionStack() {
        while (top != NULL) {
            ActionNode* temp = top;
            top = top->next;
            delete temp;
        }
    }
};

// ============================================================
// MEMBER 3: AFREEN FIAZ
// ALGORITHMS, DASHBOARD, FILE HANDLING AND MAIN INTEGRATION.
// Linear Search is implemented in the IncidentList search method above
// and is used by Member 1's incident-management search feature.
// ============================================================

void showComplexity() {
    cout << "\n========== COMPLEXITY ANALYSIS =========="
         << "\nOperation                         Best       Average      Worst"
         << "\nLinear Search                     O(1)       O(n)         O(n)"
         << "\nOptimized Bubble Sort             O(n)       O(n^2)       O(n^2)"
         << "\nLinked List Search                O(1)       O(n)         O(n)"
         << "\nQueue Enqueue (rear pointer)      O(1)       O(1)         O(1)"
         << "\nQueue Dequeue (front pointer)     O(1)       O(1)         O(1)"
         << "\nStack Push (top pointer)          O(1)       O(1)         O(1)"
         << "\nStack Pop (top pointer)           O(1)       O(1)         O(1)"
         << "\n\nSpace complexity: Linked List O(n), Queue O(n), Stack O(n),"
         << "\nBubble Sort auxiliary space O(1), Linear Search auxiliary space O(1).\n";
}

int main() {
    IncidentList incidents;
    InvestigationQueue investigationQueue;
    ActionStack actionHistory;
    const string FILE_NAME = "incidents.txt";

    incidents.loadFromFile(FILE_NAME);
    cout << "CIRMS: Cyber Incident Response Management System\n";
    cout << "Saved incident records loaded from file (if available).\n";

    int choice = -1;
    do {
        cout << "\n============================================"
             << "\n CYBER INCIDENT RESPONSE MANAGEMENT SYSTEM"
             << "\n============================================"
             << "\n1. Register New Incident"
             << "\n2. View All Incidents"
             << "\n3. Search Incident (Linear Search)"
             << "\n4. Update Incident Information"
             << "\n5. Delete Incident"
             << "\n6. Add Incident to Investigation Queue"
             << "\n7. Process Next Investigation"
             << "\n8. View Investigation Queue"
             << "\n9. View Recent Actions (Stack)"
             << "\n10. Pop Most Recent Action"
             << "\n11. Sort Incidents by Severity"
             << "\n12. Sort Incidents by ID"
             << "\n13. View Dashboard and Reports"
             << "\n14. Visualize Singly Linked List"
             << "\n15. View Complexity Analysis"
             << "\n16. Save Incidents to File"
             << "\n0. Save and Exit"
             << "\nEnter your choice: ";

        cin >> choice;
        if (cin.fail()) {
            clearInput();
            cout << "Invalid input. Enter a menu number.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1: {
            Incident inc;
            inc.id = incidents.nextAvailableID();
            cout << "Generated Incident ID: " << inc.id << endl;
            cout << "Enter incident title: ";
            getline(cin, inc.title);
            cout << "Category (Phishing/Malware/Unauthorized Access/Data Breach/Suspicious Activity): ";
            getline(cin, inc.category);
            if (!validCategory(inc.category)) {
                cout << "Invalid category. Incident not registered.\n";
                break;
            }
            cout << "Severity (Low/Medium/High/Critical): ";
            getline(cin, inc.severity);
            if (!validSeverity(inc.severity)) {
                cout << "Invalid severity. Incident not registered.\n";
                break;
            }
            inc.status = "Pending";
            if (incidents.addIncident(inc)) {
                cout << "Incident registered successfully.\n";
                actionHistory.push("Registered incident ID " + numberToString(inc.id));
                incidents.saveToFile(FILE_NAME);
            }
            break;
        }
        case 2:
            incidents.displayIncidents();
            break;
        case 3: {
            int id, comparisons = 0;
            cout << "Enter incident ID to search: ";
            cin >> id;
            if (cin.fail()) { clearInput(); cout << "Invalid ID.\n"; break; }
            IncidentNode* found = incidents.search(id, comparisons);
            cout << "Total comparisons: " << comparisons << endl;
            if (found != NULL) {
                cout << "Incident found: " << found->data.title
                     << " | " << found->data.category
                     << " | " << found->data.severity
                     << " | " << found->data.status << endl;
            } else cout << "Incident not found.\n";
            break;
        }
        case 4: {
            int id;
            cout << "Enter incident ID to update: ";
            cin >> id;
            if (cin.fail()) { clearInput(); cout << "Invalid ID.\n"; break; }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (incidents.updateIncident(id)) {
                cout << "Incident information updated.\n";
                actionHistory.push("Updated incident ID " + numberToString(id));
                incidents.saveToFile(FILE_NAME);
            } else cout << "Incident not found.\n";
            break;
        }
        case 5: {
            int id;
            cout << "Enter incident ID to delete: ";
            cin >> id;
            if (cin.fail()) { clearInput(); cout << "Invalid ID.\n"; break; }
            if (incidents.deleteIncident(id)) {
                cout << "Incident deleted.\n";
                actionHistory.push("Deleted incident ID " + numberToString(id));
                incidents.saveToFile(FILE_NAME);
            } else cout << "Incident not found.\n";
            break;
        }
        case 6: {
            int id;
            cout << "Enter incident ID to add to queue: ";
            cin >> id;
            if (cin.fail()) { clearInput(); cout << "Invalid ID.\n"; break; }
            if (incidents.searchQuiet(id) == NULL) cout << "Incident does not exist.\n";
            else if (investigationQueue.contains(id)) cout << "Incident is already in the queue.\n";
            else {
                investigationQueue.enqueue(id);
                actionHistory.push("Added incident ID " + numberToString(id) + " to queue");
            }
            break;
        }
        case 7: {
            int id = investigationQueue.dequeue();
            if (id == -1) cout << "No incidents are waiting in the queue.\n";
            else if (incidents.updateStatus(id, "Investigating")) {
                cout << "Incident " << id << " is now marked Investigating.\n";
                actionHistory.push("Started investigation for incident ID " + numberToString(id));
                incidents.saveToFile(FILE_NAME);
            } else cout << "That queued incident no longer exists.\n";
            break;
        }
        case 8:
            investigationQueue.displayQueue();
            break;
        case 9:
            actionHistory.displayHistory();
            break;
        case 10:
            if (actionHistory.pop()) { /* pop visualization is shown inside pop() */ }
            break;
        case 11:
            incidents.bubbleSort(1);
            incidents.saveToFile(FILE_NAME);
            actionHistory.push("Sorted incidents by severity");
            break;
        case 12:
            incidents.bubbleSort(2);
            incidents.saveToFile(FILE_NAME);
            actionHistory.push("Sorted incidents by ID");
            break;
        case 13:
            incidents.dashboard();
            break;
        case 14:
            incidents.visualizeLinkedList();
            break;
        case 15:
            showComplexity();
            break;
        case 16:
            incidents.saveToFile(FILE_NAME);
            cout << "Incident records saved to " << FILE_NAME << ".\n";
            break;
        case 0:
            incidents.saveToFile(FILE_NAME);
            cout << "All incident records saved. Exiting CIRMS.\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}

#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <fstream>
#include <cstring>
using namespace std;

const int MAX_VISITORS = 100;
const char DATA_FILE[] = "../data/visitors.dat";
const double ADULT_FARE = 200.0;   // full ticket price
const int CHILD_MAX_AGE = 17;      // age 1-17 = child, 18-70 = adult

// Fixed-size record for binary file storage (same as CA2)
struct VisitorRecord {
    int ticketID;
    char visitorName[50];
    int age;
    char rideName[50];
};

// Accept a valid integer (same as CA2)
int readInteger(string message) {
    string input;
    int value;
    char extra;
    while (true) {
        cout << message;
        getline(cin, input);
        stringstream ss(input);
        if (ss >> value && !(ss >> extra)) return value;
        cout << "Invalid input! Please enter a valid number.\n";
    }
}

// Select a ride from available options (same as CA2)
string selectRide() {
    const char *rides[5] = {"Roller Coaster", "Ferris Wheel", "Bumper Cars",
                            "Water Splash", "Haunted House"};
    cout << "\nAvailable Rides:\n";
    for (int i = 0; i < 5; i++) cout << i + 1 << ". " << rides[i] << endl;

    while (true) {
        int choice = readInteger("Select Ride: ");
        if (choice >= 1 && choice <= 5) return rides[choice - 1];
        cout << "Invalid ride selection! Please select 1-5.\n";
    }
}

// Ask for confirmation. Only Y or y means yes.
bool confirmAction(string message) {
    string answer;
    cout << message;
    getline(cin, answer);
    return (answer == "Y" || answer == "y");
}

// ================= BASE CLASS =================
class Visitor {
private:
    int ticketID;
    string visitorName;
    int age;
    string rideName;
    static int totalVisitors;

public:
    // Default, Parameterized and Copy Constructors
    Visitor() : ticketID(0), visitorName(""), age(0), rideName("") {}

    Visitor(int id, string name, int visitorAge, string ride)
        : ticketID(id), visitorName(name), age(visitorAge), rideName(ride) {}

    Visitor(const Visitor &v)
        : ticketID(v.ticketID), visitorName(v.visitorName), age(v.age), rideName(v.rideName) {}

    // Virtual Destructor (derived objects are deleted correctly through a Visitor pointer)
    virtual ~Visitor() {}

    // Virtual functions: derived classes give their own version
    virtual string getCategory() const { return "Visitor"; }
    virtual double calculateFare() const { return ADULT_FARE; }
    virtual void display() const {
        cout << "Ticket ID: " << ticketID << endl;
        cout << "Visitor Name: " << visitorName << endl;
        cout << "Age: " << age << endl;
        cout << "Ride Name: " << rideName << endl;
        cout << "Category: " << getCategory() << endl;
        cout << "Fare: Rs. " << calculateFare() << endl;
    }

    // Validate details: name must fit in the record (49 chars), age 1-70
    bool isValid() const {
        return ticketID > 0 &&
               visitorName.find_first_not_of(" \t") != string::npos && visitorName.length() <= 49 &&
               age >= 1 && age <= 70 &&
               rideName.find_first_not_of(" \t") != string::npos;
    }

    // Getter functions (inline)
    int getTicketID() const { return ticketID; }
    string getVisitorName() const { return visitorName; }
    int getAge() const { return age; }
    string getRideName() const { return rideName; }

    // Static functions
    static void incrementTotalVisitors() { totalVisitors++; }
    static void decrementTotalVisitors() { totalVisitors--; }
    static int getTotalVisitors() { return totalVisitors; }
    static void setTotalVisitors(int count) { totalVisitors = count; }

    // ---- Operator overloading ----
    bool operator==(const Visitor &other) const { return this->ticketID == other.ticketID; }
    bool operator<(const Visitor &other) const { return this->ticketID < other.ticketID; }
    double operator+(const Visitor &other) const { return calculateFare() + other.calculateFare(); }

    // ---- Type conversion (class type to basic type): Visitor -> fare ----
    operator double() const { return calculateFare(); }

    // << and >> are friend functions (they need private data)
    friend ostream &operator<<(ostream &out, const Visitor &v);
    friend istream &operator>>(istream &in, Visitor &v);
};

int Visitor::totalVisitors = 0;

// Output operator: calls the virtual display()
ostream &operator<<(ostream &out, const Visitor &v) {
    v.display();
    return out;
}

// Input operator: reads visitor details
istream &operator>>(istream &in, Visitor &v) {
    v.ticketID = readInteger("Enter Ticket ID: ");
    cout << "Enter Visitor Name: ";
    getline(in, v.visitorName);
    v.age = readInteger("Enter Age: ");
    v.rideName = selectRide();
    return in;
}

// ================= DERIVED CLASSES =================
class ChildVisitor : public Visitor {
public:
    ChildVisitor(int id, string name, int age, string ride) : Visitor(id, name, age, ride) {}
    string getCategory() const { return "Child"; }
    double calculateFare() const { return ADULT_FARE / 2; }   // half price
};

class AdultVisitor : public Visitor {
public:
    AdultVisitor(int id, string name, int age, string ride) : Visitor(id, name, age, ride) {}
    string getCategory() const { return "Adult"; }
    double calculateFare() const { return ADULT_FARE; }       // full price
};

// Create Child or Adult object with new (depends on age).
// new (nothrow) gives NULL if memory is not available.
Visitor *createVisitor(int id, string name, int age, string ride) {
    if (age <= CHILD_MAX_AGE) return new (nothrow) ChildVisitor(id, name, age, ride);
    return new (nothrow) AdultVisitor(id, name, age, ride);
}

// Convert Visitor object to fixed-size binary record
VisitorRecord createRecord(const Visitor &visitor) {
    VisitorRecord record{};
    record.ticketID = visitor.getTicketID();
    record.age = visitor.getAge();
    strncpy(record.visitorName, visitor.getVisitorName().c_str(), sizeof(record.visitorName) - 1);
    strncpy(record.rideName, visitor.getRideName().c_str(), sizeof(record.rideName) - 1);
    return record;
}

// Load records from binary file: each record becomes a Visitor object on the heap
int loadVisitors(Visitor *visitors[]) {
    fstream file(DATA_FILE, ios::in | ios::binary);
    if (!file) return 0;

    VisitorRecord record;
    int count = 0;

    while (count < MAX_VISITORS && file.read(reinterpret_cast<char *>(&record), sizeof(record))) {
        visitors[count] = createVisitor(record.ticketID, string(record.visitorName),
                                        record.age, string(record.rideName));
        if (visitors[count] == NULL) {
            cout << "Memory allocation failed while loading!\n";
            break;
        }
        count++;
    }
    return count;
}

// Free all objects created with new (prevents memory leak)
void freeVisitors(Visitor *visitors[], int count) {
    for (int i = 0; i < count; i++) delete visitors[i];
}

// Write all visitors to the file again (used after Delete)
bool saveAllVisitors(Visitor *visitors[], int count) {
    fstream file(DATA_FILE, ios::out | ios::trunc | ios::binary);
    if (!file) return false;

    for (int i = 0; i < count; i++) {
        VisitorRecord record = createRecord(*visitors[i]);
        file.write(reinterpret_cast<char *>(&record), sizeof(record));
    }
    return true;
}

// Search visitor in the file using seekg() (same as CA2)
bool searchVisitorByID(int ticketID) {
    fstream file(DATA_FILE, ios::in | ios::binary);
    if (!file) {
        cout << "\nError opening data file!\n";
        return false;
    }

    VisitorRecord record;

    for (int position = 0; ; position++) {
        file.seekg(position * sizeof(VisitorRecord), ios::beg);   // jump to record number
        if (!file.read(reinterpret_cast<char *>(&record), sizeof(record))) break;

        if (record.ticketID == ticketID) {
            cout << "\n----- Visitor Found -----\n";
            cout << "Ticket ID: " << record.ticketID << endl;
            cout << "Visitor Name: " << record.visitorName << endl;
            cout << "Age: " << record.age << endl;
            cout << "Ride Name: " << record.rideName << endl;
            return true;
        }
    }

    cout << "\nVisitor with Ticket ID " << ticketID << " not found.\n";
    return false;
}

// Position of a visitor in the array (-1 if not found)
int findVisitor(Visitor *visitors[], int count, int id) {
    for (int i = 0; i < count; i++)
        if (visitors[i]->getTicketID() == id) return i;
    return -1;
}

// Ask for a Ticket ID and find it (prints a message if not found)
int askVisitor(Visitor *visitors[], int count, string message) {
    int id = readInteger(message);
    int index = findVisitor(visitors, count, id);
    if (index == -1) cout << "\nVisitor with Ticket ID " << id << " not found.\n";
    return index;
}

// Register a visitor
void addVisitor(Visitor *visitors[], int &count) {
    if (count >= MAX_VISITORS) {
        cout << "\nVisitor storage is full!\n";
        return;
    }

    Visitor temp;
    cout << "\n----- Visitor Registration -----\n";
    cin >> temp;   // overloaded >>

    if (!temp.isValid()) {
        cout << "\nInvalid visitor details! Registration failed.\n";
        return;
    }
    if (findVisitor(visitors, count, temp.getTicketID()) != -1) {
        cout << "\nTicket ID already exists! Registration failed.\n";
        return;
    }

    Visitor *v = createVisitor(temp.getTicketID(), temp.getVisitorName(),
                               temp.getAge(), temp.getRideName());
    if (v == NULL) {
        cout << "\nMemory allocation failed! Registration cancelled.\n";
        return;
    }

    // Save to binary file (append)
    VisitorRecord record = createRecord(*v);
    fstream file(DATA_FILE, ios::out | ios::app | ios::binary);
    if (!file) {
        cout << "\nError opening data file!\n";
        delete v;
        return;
    }
    file.write(reinterpret_cast<char *>(&record), sizeof(record));
    file.close();

    visitors[count++] = v;
    Visitor::incrementTotalVisitors();

    cout << "\nVisitor registered successfully! Category: " << v->getCategory() << endl;
    cout << "Visitor record saved to file successfully!\n";
}

// Display all visitors
void displayVisitors(Visitor *visitors[], int count) {
    if (count == 0) {
        cout << "\nNo visitor records available.\n";
        return;
    }

    cout << "\n===== ALL REGISTERED VISITORS =====\n";
    for (int i = 0; i < count; i++) {
        cout << "\n----- Visitor " << i + 1 << " -----\n";
        cout << *visitors[i];   // virtual display() is called
    }
    cout << "\nTotal Visitors: " << Visitor::getTotalVisitors() << endl;
}

// Safe update: show old and new details, ask confirmation
void updateVisitor(Visitor *visitors[], int count) {
    int index = askVisitor(visitors, count, "\nEnter Ticket ID to update: ");
    if (index == -1) return;

    cout << "\n----- Current Visitor Details -----\n" << *visitors[index];

    int newAge = readInteger("\nEnter New Age: ");
    while (newAge <= 0 || newAge > 70) {
        cout << "Invalid age! Please enter age between 1 and 70.\n";
        newAge = readInteger("Enter New Age: ");
    }
    string newRide = selectRide();

    // Age may change the category, so create a new object
    Visitor *updated = createVisitor(visitors[index]->getTicketID(),
                                     visitors[index]->getVisitorName(), newAge, newRide);
    if (updated == NULL) {
        cout << "\nMemory allocation failed! Update cancelled.\n";
        return;
    }

    cout << "\n----- New Visitor Details (not saved yet) -----\n" << *updated;

    if (!confirmAction("\nSave these changes? (Y/N): ")) {
        delete updated;
        cout << "\nUpdate cancelled. No changes were made.\n";
        return;
    }

    // Write the record at its position using seekp()
    fstream file(DATA_FILE, ios::in | ios::out | ios::binary);
    VisitorRecord record = createRecord(*updated);
    file.seekp(index * sizeof(VisitorRecord), ios::beg);
    file.write(reinterpret_cast<char *>(&record), sizeof(record));

    if (!file) {
        delete updated;
        cout << "\nError updating visitor record! No changes were made.\n";
        return;
    }
    file.close();

    // File updated, now replace the object in memory
    delete visitors[index];
    visitors[index] = updated;
    cout << "\nVisitor record updated successfully!\n";
}

// Safe delete: show record, ask confirmation, then delete
void deleteVisitor(Visitor *visitors[], int &count) {
    int index = askVisitor(visitors, count, "\nEnter Ticket ID to delete: ");
    if (index == -1) return;

    cout << "\n----- Visitor To Be Deleted -----\n" << *visitors[index];

    if (!confirmAction("\nThis cannot be undone. Delete this visitor? (Y/N): ")) {
        cout << "\nDelete cancelled. No changes were made.\n";
        return;
    }

    // Free the object and move the remaining pointers one step left
    delete visitors[index];
    for (int i = index; i < count - 1; i++) visitors[i] = visitors[i + 1];
    visitors[--count] = NULL;
    Visitor::decrementTotalVisitors();

    // Write the remaining records back to the file
    if (!saveAllVisitors(visitors, count))
        cout << "\nError updating data file!\n";
    else
        cout << "\nVisitor deleted successfully!\n";
}

// Compare two visitors using the overloaded operators ==, < and +
void compareVisitors(Visitor *visitors[], int count) {
    int i1 = findVisitor(visitors, count, readInteger("\nEnter first Ticket ID: "));
    int i2 = findVisitor(visitors, count, readInteger("Enter second Ticket ID: "));

    if (i1 == -1 || i2 == -1) {
        cout << "\nOne or both Ticket IDs were not found.\n";
        return;
    }

    Visitor &a = *visitors[i1];
    Visitor &b = *visitors[i2];

    cout << "\nSame visitor (==): " << (a == b ? "Yes" : "No") << endl;
    cout << "First Ticket ID is smaller (<): " << (a < b ? "Yes" : "No") << endl;
    cout << "Combined fare (+): Rs. " << (a + b) << endl;
}

// Totals. Uses the type conversion: Visitor -> double
void showSummary(Visitor *visitors[], int count) {
    int children = 0, adults = 0;
    double totalFare = 0;

    for (int i = 0; i < count; i++) {
        if (visitors[i]->getCategory() == "Child") children++;
        else adults++;
        double fare = *visitors[i];   // conversion operator
        totalFare += fare;
    }

    cout << "\n===== SUMMARY =====\n";
    cout << "Total Registered Visitors: " << Visitor::getTotalVisitors() << endl;
    cout << "Child Visitors: " << children << endl;
    cout << "Adult Visitors: " << adults << endl;
    cout << "Total Fare: Rs. " << totalFare << endl;
}

int main() {
    cout << fixed << setprecision(2);   // fares with 2 decimals

    Visitor *visitors[MAX_VISITORS] = {NULL};   // array of pointers
    int count = loadVisitors(visitors);
    Visitor::setTotalVisitors(count);

    int choice;
    do {
        cout << "\n====================================\n";
        cout << " AMUSEMENT PARK RIDE QUEUE SIMULATOR\n";
        cout << "====================================\n";
        cout << "1. Add Visitor\n2. Display Visitors\n3. Search Visitor\n4. Update Visitor\n";
        cout << "5. Delete Visitor\n6. Compare Two Visitors\n7. Summary\n8. Exit\n";

        choice = readInteger("\nEnter your choice: ");

        switch (choice) {
            case 1: addVisitor(visitors, count); break;
            case 2: displayVisitors(visitors, count); break;
            case 3: searchVisitorByID(readInteger("\nEnter Ticket ID to search: ")); break;
            case 4: updateVisitor(visitors, count); break;
            case 5: deleteVisitor(visitors, count); break;
            case 6: compareVisitors(visitors, count); break;
            case 7: showSummary(visitors, count); break;
            case 8: cout << "\nThank you for using the system!\n"; break;
            default: cout << "\nInvalid choice! Try again.\n";
        }
    } while (choice != 8);

    freeVisitors(visitors, count);   // release memory
    return 0;
}
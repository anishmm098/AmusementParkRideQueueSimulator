#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <fstream>
#include <cstring>
#include <vector>
#include <list>
#include <algorithm>
#include <stdexcept>
#include <memory>
#include <cstdio>
#include <cerrno>
using namespace std;

class VisitorException : public runtime_error {
public:
    explicit VisitorException(const string &message) : runtime_error(message) {}
};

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
template <class T>
T readValue(string message) {
    string input;
    T value;
    char extra;
    while (true) {
        cout << message;
        if (!getline(cin, input)) throw runtime_error("Input closed");
        stringstream ss(input);
        if (ss >> value && !(ss >> extra)) return value;
        cout << "Invalid input! Please enter a valid number.\n";
    }
}

int readInteger(string message) { return readValue<int>(message); }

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
    virtual void display(ostream &out = cout) const {
        out << "Ticket ID: " << ticketID << endl;
        out << "Visitor Name: " << visitorName << endl;
        out << "Age: " << age << endl;
        out << "Ride Name: " << rideName << endl;
        out << "Category: " << getCategory() << endl;
        out << "Fare: Rs. " << calculateFare() << endl;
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
    v.display(out);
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

// Generic owning record collection: class template and STL vector.
template<class T>
class RecordStore {
public:
    vector<unique_ptr<T>> records;
    T* find(int id) const {
        auto it = find_if(records.begin(), records.end(), [id](const unique_ptr<T>& v) {
            return v->getTicketID() == id;
        });
        return it == records.end() ? nullptr : it->get();
    }
};
using Store = RecordStore<Visitor>;
const char BACKUP_FILE[] = "../data/visitors_backup.dat";
const char QUEUE_FILE[] = "../data/queue.dat";
const char BACKUP_QUEUE[] = "../data/queue_backup.dat";
const char* RIDES[] = {"Roller Coaster", "Ferris Wheel", "Bumper Cars", "Water Splash", "Haunted House"};

unique_ptr<Visitor> makeVisitor(int id, string name, int age, string ride) {
    unique_ptr<Visitor> v(createVisitor(id, name, age, ride));
    if (!v) throw VisitorException("Memory allocation failed");
    if (!v->isValid() || find(begin(RIDES), end(RIDES), ride) == end(RIDES))
        throw VisitorException("Invalid visitor details");
    return v;
}

// Keep the CA2/CA3 binary record layout unchanged.
Store loadVisitors(const char* path, bool optional = false) {
    Store result;
    errno = 0;
    ifstream file(path, ios::binary);
    if (!file) {
        if (optional && errno == ENOENT) return result;
        throw VisitorException("Cannot open visitor data file");
    }
    VisitorRecord r{};
    while (file.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        if (!memchr(r.visitorName, 0, sizeof(r.visitorName)) ||
            !memchr(r.rideName, 0, sizeof(r.rideName)) || result.find(r.ticketID) ||
            result.records.size() >= MAX_VISITORS) throw VisitorException("Invalid data file");
        result.records.push_back(makeVisitor(r.ticketID, r.visitorName, r.age, r.rideName));
    }
    if (!file.eof() || file.gcount()) throw VisitorException("Incomplete visitor record");
    return result;
}

// Stage a file before replacing it; preserve the old file if writing fails.
void replaceFile(const string& path, const string& temp) {
    string old = path + ".old";
    ifstream existing(path, ios::binary);
    bool hadOld = existing.good(); existing.close();
    if (hadOld && rename(path.c_str(), old.c_str()) != 0)
        throw VisitorException("Cannot protect existing file");
    if (rename(temp.c_str(), path.c_str()) != 0) {
        if (hadOld) rename(old.c_str(), path.c_str());
        throw VisitorException("Cannot replace data file");
    }
    if (hadOld) remove(old.c_str());
}
void saveVisitors(const Store& s, const char* path = DATA_FILE) {
    string temp = string(path) + ".tmp";
    ofstream file(temp, ios::binary | ios::trunc);
    for (const auto& v : s.records) {
        VisitorRecord r = createRecord(*v);
        file.write(reinterpret_cast<char*>(&r), sizeof(r));
    }
    file.close();
    if (!file) throw VisitorException("Cannot write visitor data");
    replaceFile(path, temp);
}

// A list stores waiting ticket IDs in FIFO order, separately from registration.
list<int> loadQueue(const Store& s, const char* path, bool optional) {
    list<int> q;
    errno = 0;
    ifstream f(path, ios::binary);
    if (!f) {
        if (!optional || errno != ENOENT) throw VisitorException("Cannot open queue file");
        for (const auto& v : s.records) q.push_back(v->getTicketID());
        return q;
    }
    int id;
    while (f.read(reinterpret_cast<char*>(&id), sizeof(id))) {
        if (!s.find(id) || find(q.begin(), q.end(), id) != q.end())
            throw VisitorException("Invalid queue data");
        q.push_back(id);
    }
    if (!f.eof() || f.gcount()) throw VisitorException("Incomplete queue file");
    return q;
}
void saveQueue(const list<int>& q, const char* path = QUEUE_FILE) {
    string temp = string(path) + ".tmp";
    ofstream f(temp, ios::binary | ios::trunc);
    for (int id : q) f.write(reinterpret_cast<char*>(&id), sizeof(id));
    f.close();
    if (!f) throw VisitorException("Cannot write queue data");
    replaceFile(path, temp);
}
Visitor& askVisitor(const Store& s, string prompt) {
    Visitor* v = s.find(readInteger(prompt));
    if (!v) throw VisitorException("Visitor not found");
    return *v;
}
// Copy records for a proposed change; original objects remain valid until saved.
Store cloneStore(const Store& s) {
    Store copy;
    for (const auto& v : s.records)
        copy.records.push_back(makeVisitor(v->getTicketID(), v->getVisitorName(), v->getAge(), v->getRideName()));
    return copy;
}
void commit(Store& s, list<int>& q, Store next, list<int> nextQueue) {
    saveVisitors(next);
    try { saveQueue(nextQueue); }
    catch (...) { saveVisitors(s); throw; } // rethrow after rollback attempt
    s = move(next); q = move(nextQueue);
    Visitor::setTotalVisitors(static_cast<int>(s.records.size()));
}
void addVisitor(Store& s, list<int>& q) {
    if (s.records.size() >= MAX_VISITORS) throw VisitorException("Visitor storage is full");
    Visitor temp; cin >> temp;
    if (s.find(temp.getTicketID())) throw VisitorException("Ticket ID already exists");
    Store next = cloneStore(s); auto nq = q;
    next.records.push_back(makeVisitor(temp.getTicketID(), temp.getVisitorName(), temp.getAge(), temp.getRideName()));
    nq.push_back(temp.getTicketID());
    commit(s,q,move(next),move(nq));
    cout << "Visitor registered successfully!\n";
}
void displayVisitors(const Store& s) {
    if (s.records.empty()) cout << "No visitor records available.\n";
    for (auto it = s.records.begin(); it != s.records.end(); ++it) cout << **it << '\n';
    cout << "Total Visitors: " << s.records.size() << '\n';
}
void updateVisitor(Store& s, list<int>& q) {
    Visitor& v = askVisitor(s,"Enter Ticket ID to update: "); cout << v;
    int age = readInteger("Enter New Age: "); string ride = selectRide();
    auto updated = makeVisitor(v.getTicketID(),v.getVisitorName(),age,ride);
    cout << *updated;
    if (!confirmAction("Save these changes? (Y/N): ")) return;
    Store next = cloneStore(s); auto nq = q;
    if (ride != v.getRideName() && find(nq.begin(),nq.end(),v.getTicketID()) != nq.end()) {
        nq.remove(v.getTicketID()); nq.push_back(v.getTicketID());
    }
    for (auto& item : next.records) if (item->getTicketID()==v.getTicketID()) { item=move(updated); break; }
    commit(s,q,move(next),move(nq)); cout << "Visitor updated successfully!\n";
}
void deleteVisitor(Store& s, list<int>& q) {
    Visitor& v = askVisitor(s,"Enter Ticket ID to delete: "); cout << v;
    if (!confirmAction("Delete this visitor? (Y/N): ")) return;
    int id=v.getTicketID(); Store next=cloneStore(s); auto nq=q;
    auto it=find_if(next.records.begin(),next.records.end(),[id](const unique_ptr<Visitor>& x){return x->getTicketID()==id;});
    next.records.erase(it); nq.remove(id);
    commit(s,q,move(next),move(nq)); cout << "Visitor deleted successfully!\n";
}
void compareVisitors(const Store& s) {
    Visitor& a=askVisitor(s,"Enter first Ticket ID: "); Visitor& b=askVisitor(s,"Enter second Ticket ID: ");
    cout << "Same visitor (==): " << (a==b?"Yes":"No") << "\nFirst Ticket ID is smaller (<): " << (a<b?"Yes":"No") << "\nCombined fare (+): Rs. " << a+b << '\n';
}
void showSummary(const Store& s) {
    auto children=count_if(s.records.begin(),s.records.end(),[](const unique_ptr<Visitor>& v){return v->getCategory()=="Child";});
    double fare=0; for(const auto& v:s.records) fare+=static_cast<double>(*v);
    cout << "Total Registered Visitors: " << s.records.size() << "\nChild Visitors: " << children << "\nAdult Visitors: " << s.records.size()-children << "\nTotal Fare: Rs. " << fare << '\n';
}
void sortVisitors(const Store& s) {
    Store sorted=cloneStore(s);
    sort(sorted.records.begin(),sorted.records.end(),[](const unique_ptr<Visitor>& a,const unique_ptr<Visitor>& b){return *a<*b;});
    displayVisitors(sorted); // sorted view only; queue order is unchanged
}
void displayQueue(const Store& s,const list<int>& q) {
    string ride=selectRide(); int pos=0;
    for(int id:q) { Visitor* v=s.find(id); if(v->getRideName()==ride) cout << ++pos << ". " << id << " - " << v->getVisitorName() << '\n'; }
    cout << "Total Waiting Visitors: " << pos << '\n';
}
void serveNext(const Store& s,list<int>& q) {
    string ride=selectRide(); auto it=find_if(q.begin(),q.end(),[&](int id){return s.find(id)->getRideName()==ride;});
    if(it==q.end()) throw VisitorException("No waiting visitors for this ride");
    int id=*it; auto next=q; next.remove(id); saveQueue(next); q=move(next);
    cout << "Served: " << s.find(id)->getVisitorName() << '\n';
}
string csvField(const string& value) {
    string result="\""; for(char c:value) { if(c=='\"') result+='\"'; result+=c; } return result+'\"';
}
void exportCSV(const Store& s) {
    ofstream f("../data/visitors.csv");
    f << "Ticket ID,Name,Age,Ride,Category,Fare\n";
    for(const auto& v:s.records) f << v->getTicketID() << ',' << csvField(v->getVisitorName()) << ',' << v->getAge() << ',' << csvField(v->getRideName()) << ',' << v->getCategory() << ',' << v->calculateFare() << '\n';
    f.close(); if(!f) throw VisitorException("CSV export failed"); cout << "CSV exported successfully!\n";
}
int main() {
    cout << fixed << setprecision(2);
    try {
        Store s=loadVisitors(DATA_FILE,true); list<int> q=loadQueue(s,QUEUE_FILE,true);
        Visitor::setTotalVisitors(static_cast<int>(s.records.size()));
        while(cin) {
            cout << "\n====================================\n AMUSEMENT PARK RIDE QUEUE SIMULATOR\n====================================\n"
                 << "1. Add Visitor\n2. Display Visitors\n3. Search Visitor\n4. Update Visitor\n5. Delete Visitor\n6. Compare Two Visitors\n7. Summary\n8. Sort Visitors\n9. Ride-wise Queue\n10. Serve Next Visitor\n11. Export to CSV\n12. Backup Data\n13. Restore Backup\n14. Exit\n";
            try {
                switch(readInteger("Enter your choice: ")) {
                    case 1: addVisitor(s,q); break;
                    case 2: displayVisitors(s); break;
                    case 3: cout << askVisitor(s,"Enter Ticket ID to search: "); break;
                    case 4: updateVisitor(s,q); break;
                    case 5: deleteVisitor(s,q); break;
                    case 6: compareVisitors(s); break;
                    case 7: showSummary(s); break;
                    case 8: sortVisitors(s); break;
                    case 9: displayQueue(s,q); break;
                    case 10: serveNext(s,q); break;
                    case 11: exportCSV(s); break;
                    case 12: saveVisitors(s,BACKUP_FILE); saveQueue(q,BACKUP_QUEUE); cout << "Backup created successfully!\n"; break;
                    case 13: if(confirmAction("Replace current data with backup? (Y/N): ")) { Store b=loadVisitors(BACKUP_FILE); auto bq=loadQueue(b,BACKUP_QUEUE,false); commit(s,q,move(b),move(bq)); cout << "Backup restored successfully!\n"; } break;
                    case 14: cout << "Thank you for using the system!\n"; return 0;
                    default: throw VisitorException("Invalid menu choice");
                }
            } catch(const exception& e) { cerr << "Error: " << e.what() << '\n'; }
        }
    } catch(const exception& e) { cerr << "Startup error: " << e.what() << '\n'; return 1; }
}

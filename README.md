# Amusement Park Ride Queue Simulator

## Project Information

Student Name: Anish Kumar
Registration / Roll Number: 12626434 / 57
Course: CAP455 – Object-Oriented Programming Using C++
Project: Amusement Park Ride Queue Simulator
Phase: CA4 – Phase 4 (Final Application)
Language: C++

## Project Description

A C++ console application that manages visitor registration in an amusement park.

CA4 extends CA3 with exception handling, templates, STL containers and ride-wise FIFO queues. It retains inheritance, operator overloading, fare calculation and safe CRUD operations. CSV export, backup and restore are added. The visitor binary record layout remains unchanged; waiting ticket IDs are stored separately.

## What Is New in CA4 (Unit VI)

| Topic | How it is used |
|---|---|
| Exception handling | `try`, `catch` and `throw` handle invalid operations and file errors |
| Custom exception | `VisitorException` derives from `runtime_error` |
| Re-throwing | `commit()` attempts rollback and rethrows if queue saving fails |
| Function templates | `readValue<T>()` and `saveBinary()` provide reusable input and file writing |
| Class template | `RecordStore<T>` manages records and searches by Ticket ID |
| STL vector | Stores visitor objects through `unique_ptr` |
| STL list | Stores waiting ticket IDs in FIFO order |
| STL iterators | Used for display, search and queue traversal |
| STL algorithms | `sort()`, `find_if()` and `count_if()` support sorting, search and summary |
| Dynamic memory | `unique_ptr` automatically releases visitor objects |
| Advanced features | Ride-wise queue, serving visitors, CSV export, backup and restore |

## Class Design

```
              Visitor (base class)
   ticketID, visitorName, age, rideName
   virtual: getCategory(), calculateFare(), display(), ~Visitor()
               /                    \
        ChildVisitor            AdultVisitor
        age 1-17                age 18-70
        fare = Rs. 100          fare = Rs. 200
```

The category is not stored in the file. It is decided from the age when the record is loaded.

## Fare Rules

- Adult ticket (age 18 and above): Rs. 200.
- Child ticket (age 1-17): half price, Rs. 100.

## Main Menu

1. Add Visitor
2. Display Visitors
3. Search Visitor
4. Update Visitor
5. Delete Visitor
6. Compare Two Visitors (uses `==`, `<`, `+`)
7. Summary (uses the type conversion)
8. Sort Visitors
9. Ride-wise Queue
10. Serve Next Visitor
11. Export to CSV
12. Backup Data
13. Restore Backup
14. Exit

## How Update and Delete Stay Safe

**Update (Age and Ride)**
1. The Ticket ID must exist.
2. The current record is shown.
3. The new age (1-70) and ride are entered.
4. The new record is shown as "not saved yet".
5. Only `Y` saves. Anything else cancels and nothing changes.
6. Proposed records and queue are saved before memory is updated. A waiting visitor who changes rides moves to the end of the queue.

**Delete**
1. The Ticket ID must exist.
2. The record is shown.
3. Only `Y` deletes. Anything else cancels.
4. The record and its waiting ticket ID are removed from the proposed collections, then saved.

## Queue and Advanced Features

- Sort Visitors displays records by ascending Ticket ID without changing queue order.
- Ride-wise Queue displays waiting visitors for the selected ride.
- Serve Next Visitor removes the first waiting ticket for that ride, not the registration.
- CSV export writes visitor details, category and fare to `data/visitors.csv`.
- Backup saves both visitor records and queue IDs; Restore asks for confirmation before replacing current data.

## Validation

- Ticket ID must be greater than 0 and not already used.
- Name cannot be empty and can have at most 49 characters.
- Age must be between 1 and 70.
- Ride must be chosen from the list of 5 rides.

## Folder Structure

```
AmusementParkRideQueueSimulator/
├── docs/
│   └── Project_Report.docx
├── src/
│   └── 57_CAP455_CA4_AmusementParkRideQueueSimulator.cpp
├── data/
│   ├── visitors.dat
│   ├── queue.dat
│   ├── visitors.csv (after export)
│   ├── visitors_backup.dat (after backup)
│   └── queue_backup.dat (after backup)
├── tests/
│   └── CA4_Edge_Case_Test_Table.md
└── README.md
```

## How to Compile and Run

Compile and run from the `src` folder (Windows PowerShell):

```
cd src
g++ -std=c++11 -Wall -Wextra 57_CAP455_CA4_AmusementParkRideQueueSimulator.cpp -o main.exe
.\main.exe
```

Keep the `data` folder alongside `src`. The program uses relative paths beginning with `../data/`.

## Features by Phase

- **CA1:** entity class, static / inline / friend, array of objects, pointers, `this`, strings, create and display.
- **CA2:** constructors, destructor, binary file, `seekg()` search, `seekp()` update, persistence.
- **CA3:** inheritance, operator overloading, type conversion, dynamic memory, virtual functions, safe Update and Delete.
- **CA4:** full CRUD, exceptions, templates, STL, advanced feature.

## CA3 Feedback Addressed

Faculty feedback for CA3: *(not provided; add actual feedback here)*

Changes made in CA4 to the CA3 code:
- Added reusable templates, STL containers and exception handling.
- Added ride-wise queue management, CSV export, backup and restore.
- Retained visitor record layout and confirmation for Update and Delete.

## Testing

See `tests/CA4_Edge_Case_Test_Table.md` (CA3 regression cases and CA4-specific tests). Results distinguish independently verified checks from tests awaiting confirmation.

## Not Used in CA4

Multiple inheritance and virtual base classes (Unit 4) and pure virtual functions (Unit 5) are not needed for this design, so they are not used.

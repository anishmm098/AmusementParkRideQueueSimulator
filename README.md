# Amusement Park Ride Queue Simulator

## Project Information

Student Name: Anish Kumar
Registration / Roll Number: 12626434 / 57
Course: CAP455 – Object-Oriented Programming Using C++
Project: Amusement Park Ride Queue Simulator
Phase: CA3 – Phase 3 (Reuse & Delete)
Language: C++

## Project Description

A C++ console application that manages visitor registration in an amusement park.

CA3 extends CA2. The `Visitor` class now has two derived classes, operators are overloaded, visitors are created with `new`, virtual functions choose the behaviour at run time, and Update and Delete ask for confirmation. The binary file format is the same as CA2, so the CA2 `visitors.dat` file still works.

## What Is New in CA3 (Units IV and V)

| Topic | How it is used |
|---|---|
| Inheritance | Base class `Visitor`; derived classes `ChildVisitor` (age 1-17) and `AdultVisitor` (age 18-70), both public inheritance |
| Overriding member functions | `getCategory()` and `calculateFare()` are overridden in each derived class |
| Constructor / destructor order | Derived constructor calls the base constructor first; the base destructor runs last |
| Operator overloading (binary) | `==` (same Ticket ID), `<` (smaller Ticket ID), `+` (combined fare) |
| Stream operators | `<<` and `>>` as friend functions |
| Type conversion | `operator double()` converts a `Visitor` to its fare (class type to basic type) |
| Dynamic memory | Visitors are created with `new` and released with `delete`; `delete` is also used in Update and Delete |
| Allocation failure | `new (nothrow)` returns `NULL` and the program checks it |
| Memory leak prevention | `freeVisitors()` deletes every object before the program ends |
| Virtual functions | `getCategory()`, `calculateFare()`, `display()` |
| Virtual destructor | `~Visitor()` is virtual |
| Early / late binding | Visitors are stored as `Visitor *`; the correct derived function is chosen at run time |
| Safe Update | Shows old and new data, asks Y/N, writes the file, then changes memory |
| Safe Delete | Shows the record, asks Y/N, deletes, then saves the remaining records to the file |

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
8. Exit

## How Update and Delete Stay Safe

**Update (Age and Ride)**
1. The Ticket ID must exist.
2. The current record is shown.
3. The new age (1-70) and ride are entered.
4. The new record is shown as "not saved yet".
5. Only `Y` saves. Anything else cancels and nothing changes.
6. The record is written to the file with `seekp()`, then memory is updated.

**Delete**
1. The Ticket ID must exist.
2. The record is shown.
3. Only `Y` deletes. Anything else cancels.
4. The object is deleted, the array is closed up, and the remaining records are written back to the file.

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
│   └── 57_CAP455_CA3_AmusementParkRideQueueSimulator.cpp
├── data/
│   └── visitors.dat
├── tests/
│   └── CA3_Edge_Case_Test_Table.md
└── README.md
```

## How to Compile and Run

Compile from the project folder:

```
g++ src/57_CAP455_CA3_AmusementParkRideQueueSimulator.cpp -o main
```

The program reads `../data/visitors.dat` (same as CA2), so run it from inside the `src` folder, as you did in CA2:

```
cd src
..\main.exe
```

## Features by Phase

- **CA1:** entity class, static / inline / friend, array of objects, pointers, `this`, strings, create and display.
- **CA2:** constructors, destructor, binary file, `seekg()` search, `seekp()` update, persistence.
- **CA3:** inheritance, operator overloading, type conversion, dynamic memory, virtual functions, safe Update and Delete.
- **CA4 (planned):** full CRUD, exceptions, templates, STL, advanced feature.

## CA2 Feedback Addressed

Faculty feedback for CA2: *(write it here and tick off each point)*

Changes made in CA3 to the CA2 code:
- Update now also changes the data in memory (in CA2 the display was stale until restart).
- Update and Delete ask for confirmation.
- Names longer than 49 characters are rejected instead of being cut off in the file.

## Testing

See `tests/CA3_Edge_Case_Test_Table.md` (33 cases covering validation, boundary ages, duplicates, update, delete, persistence, operators, conversion and memory).

## Not Used in CA3

Multiple inheritance and virtual base classes (Unit 4) and pure virtual functions (Unit 5) are not needed for this design, so they are not used.

## Academic Integrity Note

Books, online documentation and AI tools were used for learning and clarification only. 
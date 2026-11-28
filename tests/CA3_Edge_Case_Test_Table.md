# CA3 Edge-Case Test Table

Project: Amusement Park Ride Queue Simulator | Roll No: 57 | Phase: CA3
Compiled with `g++ -Wall -Wextra` (no warnings). Also run with AddressSanitizer: no memory errors or leaks.

Starting data: 101 Ravi Sharma (30, Adult), 102 Tiny Tim (8, Child), 103 Grandpa Joe (65, Adult).

| # | Area | Test case | Input | Expected result | Actual result | Status |
|---|------|-----------|-------|-----------------|---------------|--------|
| 1 | Add | Duplicate Ticket ID | 101 | Rejected | "Ticket ID already exists!" | Pass |
| 2 | Add | Ticket ID 0 | 0 | Rejected | "Invalid visitor details!" | Pass |
| 3 | Add | Non-numeric Ticket ID | abc | Asks again | "Invalid input! Please enter a valid number." | Pass |
| 4 | Add | Blank name | spaces | Rejected | "Invalid visitor details!" | Pass |
| 5 | Add | Name of 50 characters | 50 x 'A' | Rejected (record holds 49) | "Invalid visitor details!" | Pass |
| 6 | Add | Name of 49 characters | 49 x 'B' | Accepted | Registered | Pass |
| 7 | Add | Age 0 | 0 | Rejected | "Invalid visitor details!" | Pass |
| 8 | Add | Age 71 | 71 | Rejected | "Invalid visitor details!" | Pass |
| 9 | Add | Ride choice out of range | 9 | Asks again | "Invalid ride selection! Please select 1-5." | Pass |
| 10 | Category | Age 1 and 17 | 1, 17 | Child | Child, Child | Pass |
| 11 | Category | Age 18 and 70 | 18, 70 | Adult | Adult, Adult | Pass |
| 12 | Fare | Total fare for the 4 boundary visitors + 3 start visitors | Summary | 3 Child x 100 + 4 Adult x 200 = Rs. 1100 | Rs. 1100.00 | Pass |
| 13 | Search | Existing ID (seekg) | 102 | Record shown | Found | Pass |
| 14 | Search | Non-existing ID | 999 | "not found" | "Visitor with Ticket ID 999 not found." | Pass |
| 15 | Update | Non-existing ID | 999 | "not found" | As expected | Pass |
| 16 | Update | Invalid new age | 0, 71, abc | Asks again | Asked again each time | Pass |
| 17 | Update | Answer N at confirmation | 101, age 40, Ferris Wheel, N | No change | "Update cancelled." Old data still shown | Pass |
| 18 | Update | Answer Y; Adult becomes Child | 101, age 10, Bumper Cars, Y | Saved, category and fare change | Child, Rs. 100.00 | Pass |
| 19 | Update | Update survives restart | 103 -> age 10, Haunted House, Y; restart | Same data after restart | Age 10, Haunted House, Child | Pass |
| 20 | Delete | Non-existing ID | 555 | "not found" | As expected | Pass |
| 21 | Delete | Answer N | 102, N | Nothing deleted | "Delete cancelled." | Pass |
| 22 | Delete | Blank answer | Enter | Treated as No | "Delete cancelled." | Pass |
| 23 | Delete | Unclear answer | maybe | Treated as No | "Delete cancelled." | Pass |
| 24 | Delete | Answer Y (middle record) | 102, Y | Removed; file has one record less | File 336 -> 224 bytes; after restart only 101 and 103 | Pass |
| 25 | Delete | Delete all records | 101, 102, 103 | "No visitor records", Add still works | As expected | Pass |
| 26 | Delete | Re-use a deleted Ticket ID | delete 101, add 101 | Accepted | Registered | Pass |
| 27 | Operators | Compare two visitors (==, <, +) | 101 and 102 | No, Yes, Rs. 300.00 | As expected | Pass |
| 28 | Operators | Compare same visitor | 101 and 101 | Yes, No, Rs. 400.00 | As expected | Pass |
| 29 | Operators | Compare with unknown ID | 101 and 999 | Error message | "One or both Ticket IDs were not found." | Pass |
| 30 | Conversion | Visitor -> double in Summary | Menu 7 | Total = sum of fares | Rs. 500.00 for start data (200 + 100 + 200) | Pass |
| 31 | Memory | Leak check | Delete, update, exit | No leaks | None reported | Pass |
| 32 | Compatibility | CA2 data file | CA2 `visitors.dat` | Loads without conversion | All records loaded | Pass |
| 33 | Menu | Invalid menu choice | 99 | Message, menu again | As expected | Pass |

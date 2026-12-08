# Campus Club Membership Manager (CS212 – Project 106)

A menu-driven C++ console application that manages university clubs and their members.
It uses four data structures implemented **manually**, with no STL containers:

| Structure | File | Role in the system |
|---|---|---|
| **Linked list** (singly linked) | `MemberList.*`, `ClubList.*` | Primary storage of member records and of club records. The member list **owns** the memory of every member. |
| **BST** | `MemberBST.*` | Index of members by unique ID. Each node holds a **pointer** to the record in the linked list (no duplicate copies). |
| **Queue** (circular array, capacity 10) | `ApplicationQueue.*` | Membership applications waiting for review, handled first-come first-served (FIFO). |
| **Stack** (linked nodes) | `ActionStack.*` | Recent membership changes stored as action records (before/after snapshots), used for **Undo** (LIFO). |
| **Insertion sort** | `Sorting.*` | Sorted member report by name, or by club then name. |

## Team

| Name | University ID |
|---|---|
| Abdelrahman Antar Mohamed Ali | 200069048 |
| Omar Mohamed Abdulghany | 200069009 |
| Sayed Radwan Elsayed | 200069196 |
| Yousef Mohamed Mohamed Elkady | 200069200 |
| Ali Mohamed Thabit | 200066696 |

Practical section: **7199** • Team number: **106**

Project link: https://github.com/AliThabit111/CS212-Campus-Club-Membership-Manager

## Requirements

- Any C++11 compiler: `g++` 4.8.1 or later (MinGW on Windows, GCC on Linux, clang/g++ on macOS)
- No external libraries

## Compile and run

**Linux / macOS**

```bash
cd Source_Code
g++ -std=c++11 -Wall -Wextra -pedantic *.cpp -o club_manager
./club_manager
```

**Windows (MinGW g++ in Command Prompt or PowerShell)**

```bat
cd Source_Code
g++ -std=c++11 -Wall -Wextra -pedantic *.cpp -o club_manager.exe
club_manager.exe
```

**Code::Blocks / Dev-C++:** create an empty console project, add every `.cpp` and `.h` file from `Source_Code/`, enable C++11 (`-std=c++11`) in the compiler settings, then build and run.

## Quick demo (2 minutes)

1. Run the program and choose **22** (load sample data: 3 clubs, 6 members, 3 pending applications).
2. **3** list clubs → **12** list members (linked list order) → **13** BST traversals.
3. **16** view the queue → **17** approve (application #1 joins the Debate Club) → **17** again: #2 is refused because the Chess Club is full and **stays at the front** → **18** reject it.
4. **11** change ID `2024015` → `2024099`, then **6** search both IDs (the BST was re-indexed).
5. **19** view history → **20** undo → **6** search `2024015` again.
6. **14** sorted report (insertion sort) → **21** statistics and consistency check.

## Menu

| No. | Option | Structure(s) used | Undoable |
|---|---|---|---|
| 1 / 2 / 3 | Add / remove / list clubs | Club list | No |
| 4 | Add member directly | Member list + BST + Stack | Yes |
| 5 | Remove member | BST + member list + Stack | Yes |
| 6 | Search by ID | BST | – |
| 7 | Search by name (partial, case-insensitive) | Member list (linear search) | – |
| 8 / 9 / 10 | Update name / status / role | BST lookup, record updated in place, Stack | Yes |
| 11 | Change member ID | BST remove + insert, Stack | Yes |
| 12 | Display members (insertion order) | Member list traversal | – |
| 13 | Inorder / preorder / postorder | BST | – |
| 14 | Sorted report | Insertion sort on an array of pointers | – |
| 15 | Submit application | Queue | No |
| 16 | View pending applications | Queue | – |
| 17 | Approve next application | Queue → member list + BST + Stack | Yes (removes the member; the application is not re-queued) |
| 18 | Reject next application | Queue | No |
| 19 | View recent changes | Stack | – |
| 20 | Undo last change | Stack → member list + BST | – |
| 21 | Statistics and consistency check | All | – |
| 22 | Load sample data (empty system only) | All | No |
| 0 | Exit (all memory freed by destructors) | – | – |

## Data synchronization rules

1. **Add:** insert into the member list (owner) → insert the pointer into the BST → increase the club counter.
2. **Remove:** remove from the BST first → then delete from the list → decrease the club counter. This way the BST never holds a pointer to freed memory.
3. **ID change:** remove the old key from the BST → change the ID in the record → insert again with the new key.
4. **Name, status and role updates** change the single record in place, so the list and the BST see the change at once.
5. **Applications** are dequeued only after every validation passes and the member has been inserted.
6. **Every member change** pushes an action record (before/after snapshot) onto the Stack.
7. **Undo** checks first that the reversal is safe (ID free, club exists, club not full). If it isn't, the record is dropped with a clear message and no data changes.

## Folder layout

```
CS212_Campus_Club_Membership_Manager/
  README.md                 this file
  Source_Code/              .h and .cpp files
  Report/                   project report (DOCX + PDF) and oral defense guide
  Screenshots/              labeled screenshots from real runs
  Tests/                    test_cases.md, unit_tests.cpp, inputs/, outputs/, transcripts/, run_all_tests.sh
  Submission_Text_Files/    one .txt per student for eLearning
```

## Running the tests

```bash
bash Tests/run_all_tests.sh            # Linux / macOS: builds and runs everything
./Source_Code/club_manager < Tests/inputs/test_05_undo.txt     # one scenario
```

See `Tests/test_cases.md` for the test table, with expected and actual results.

## Known limitations

- Data is kept in memory only; it is lost when the program exits (there is no file saving).
- The BST is not self-balancing. If IDs are inserted in sorted order, it becomes a chain and search degrades to O(n).
- There is no redo, and approving or rejecting applications cannot be reversed back into the queue.

## Academic integrity

This project was prepared with the help of an AI assistant (Claude, by Anthropic). In line with the course policy, every team member reviewed the code and must be able to explain all of it.

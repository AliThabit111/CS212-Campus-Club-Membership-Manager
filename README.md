# Campus Club Membership Manager (CS212 – Project 106)

A menu-driven C++ console program that manages club members. It uses four data structures written by hand, with no STL containers:

| Structure | Class | Role |
|---|---|---|
| Linked list | `MemberList` | Stores all member records |
| BST | `MemberBST` | Finds members by ID. Each node points to the record in the linked list. |
| Queue (circular array, size 5) | `ApplicationQueue` | Membership applications, first come, first served |
| Stack (linked) | `ActionStack` | Recent changes, used for Undo |
| Insertion sort | `insertionSort` | Members sorted by name |

Misr University for Science and Technology (MUST) – Faculty of Information Technology

## Team (Practical Section 7199, Team 106)

| Name | University ID |
|---|---|
| Abdelrahman Antar Mohamed Ali | 200069048 |
| Omar Mohamed Abdulghany | 200069009 |
| Sayed Radwan Elsayed | 200069196 |
| Yousef Mohamed Mohamed Elkady | 200069200 |
| Ali Mohamed Thabit | 200066696 |

Project link: https://github.com/AliThabit111/CS212-Campus-Club-Membership-Manager

## Compile and run

Requires a C++11 compiler (g++ / MinGW). There are no external libraries.

```bash
cd Source_Code
g++ -std=c++11 club_manager.cpp -o club_manager
./club_manager            # Windows: club_manager.exe
```

Code::Blocks / Dev-C++: open `club_manager.cpp`, enable C++11 in the compiler settings, then Build & Run.

## Menu

| No. | Option | Structures used |
|---|---|---|
| 1 | Add member | Linked list + BST + Stack |
| 2 | Remove member | BST + linked list + Stack |
| 3 | Search by ID | BST |
| 4 | Update role / status | BST + Stack |
| 5 | Show members | Linked list |
| 6 | Show BST traversals (inorder / preorder) | BST |
| 7 | Show members sorted by name | Insertion sort |
| 8 | Submit application | Queue |
| 9 | Show applications | Queue |
| 10 | Process next application (approve / reject) | Queue → linked list + BST + Stack |
| 11 | Show recent changes | Stack |
| 12 | Undo last change | Stack → linked list + BST |
| 0 | Exit | – |

## Main rules

- **Add:** the record is stored in the linked list, and its address is inserted into the BST.
- **Remove:** the record is removed from the BST first, then deleted from the linked list.
- **Approve:** the application is removed from the queue only **after** the member has been added successfully. If the ID is a duplicate, the application stays in the queue.
- **Undo:** add, remove, and update (role / status) can be undone, last change first (LIFO).

## Folders

The whole program is one `.cpp` file, so there are no separate `.h` header files.

```
Source_Code/club_manager.cpp     the complete program
Report/                          project report (DOCX + PDF) and the program explanation in Arabic
Screenshots/                     screenshots of real runs
Tests/                           test_cases.md, inputs/, outputs/, transcripts/
Submission_Text_Files/           one .txt file per student
```

## Limitations

- The data is not saved to a file and is lost when the program closes.
- The BST is not balanced. If IDs are entered in increasing order, it becomes a straight line and search becomes O(n).
- Name sorting is case-sensitive: lowercase names come after uppercase ones.

## Academic integrity

This project was prepared with the help of an AI assistant (Claude, by Anthropic). The team reviewed and tested all of it and can explain every part.

# Test Cases – Campus Club Membership Manager

All tests below were **actually executed** on Linux with g++ 13.3 (`-std=c++11 -Wall -Wextra -pedantic`), and every run was also checked with Valgrind (`--leak-check=full`): **0 memory leaks and 0 invalid memory accesses** in all 12 runs.

- Input files: `Tests/inputs/` (one input line = one keyboard entry)
- Raw program output: `Tests/outputs/`
- Console transcripts with the typed input shown: `Tests/transcripts/`

> If you re-run a test on another machine and get a different result, update the "Actual" and "Outcome" columns. Do not copy these results without running them.

## How to reproduce

```bash
cd Source_Code
g++ -std=c++11 -Wall -Wextra -pedantic *.cpp -o club_manager
./club_manager < ../Tests/inputs/test_05_undo.txt          # Windows: club_manager.exe < ..\Tests\inputs\test_05_undo.txt
```

Unit tests (each data structure on its own):

```bash
cd Tests
g++ -std=c++11 -Wall unit_tests.cpp ../Source_Code/Records.cpp ../Source_Code/MemberList.cpp ../Source_Code/ClubList.cpp ../Source_Code/MemberBST.cpp ../Source_Code/ApplicationQueue.cpp ../Source_Code/ActionStack.cpp ../Source_Code/Sorting.cpp -o unit_tests
./unit_tests
```

On Linux/macOS, `bash Tests/run_all_tests.sh` builds and runs everything.

---

## Part A – Unit tests (`Tests/unit_tests.cpp`) – 47 checks, 47 PASS

| Group | Checks | What is verified | Result |
|---|---|---|---|
| Stack (S1–S6) | 6 | empty state, pop/peek on empty (underflow), single element, LIFO order 3-2-1 | 6/6 PASS |
| Queue (Q1–Q11) | 11 | empty state, dequeue/front on empty, full at 10, enqueue on full refused, FIFO order, circular wrap-around, containsApplicant/containsClub, drain | 11/11 PASS |
| Member list (L1–L9) | 9 | remove/find on empty, single node, remove head, remove tail (tail pointer updated), remove middle, nonexistent ID | 9/9 PASS |
| Club list (C1–C4) | 4 | empty list, find, full-capacity flag, remove | 4/4 PASS |
| BST (B1–B13) | 13 | empty search/remove, insert 8 keys (height 4), duplicate key refused, BST points to the same record as the list, **delete leaf (20)**, **delete one-child nodes (80, 30)**, **delete two-children root (50)**, nonexistent key, root-only tree | 13/13 PASS |
| Insertion sort (T1–T4) | 4 | empty array, by name (case-insensitive, stable), by club then name, already-sorted input uses n−1 comparisons | 4/4 PASS |

Evidence: `Tests/outputs/unit_tests_output.txt`, `Screenshots/18_unit_tests.png`.

---

## Part B – Application tests through the menu

| TC | Category | Input (file / steps) | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| TC01 | Empty structures | `test_01_empty_states.txt`: list clubs, list members, traversals, search 5, view queue, approve, reject, history, undo, sort, remove 5, check | Every operation prints a safe message, nothing crashes, check says CONSISTENT | "(No clubs registered.)", "(BST is empty.)", "Member 5 not found.", "No pending applications.", "Nothing to undo (history stack is empty).", "(No members to sort.)", "RESULT: CONSISTENT" | PASS |
| TC02-a | Invalid menu input | `abc`, `99`, `-1`, empty line, `7x` | Each refused with a message, menu shown again | "Invalid input" or "Out of range 0–22" for all five | PASS |
| TC02-b | Invalid range | capacity `0`, `600`, `ten`, then `5` | Asked again until a valid value | Three refusals, then "Club 10 (Robotics Club) added." | PASS |
| TC02-c | Duplicate club ID | add club 10 again | Refused | "Club ID 10 already exists (duplicate ID)." | PASS |
| TC02-d | Nonexistent key | add member to club 77 | Refused, nothing stored | "Club 77 not found." | PASS |
| TC02-e | Empty / too-long name, bad role | name empty, 56-char name, role `9` | Asked again each time, then member added | "cannot be empty", "Too long: maximum 40", "between 1 and 4", then "Member 124 (Mona) added" | PASS |
| TC02-f | Duplicate member ID | add member 124 again | Refused right after the ID is typed | "Member ID 124 already exists (duplicate ID)." | PASS |
| TC02-g | Non-numeric / too-long number | search `abc`, `999999999999`, then `124` | Two refusals, then found | Two "Invalid input" messages, then member 124 shown | PASS |
| TC03 | Normal operation | `test_03_normal_operations.txt`: load sample data, list, search 2024007, rename, status, role, name search "an", "zzz" | Changes visible in search; 2 name matches; check CONSISTENT; 3 history entries | Name "Laila Samir Mostafa" shown by BST search; status Suspended→Active; role Member→Officer; 2 matches; "zzz" not found; CONSISTENT; history 3 | PASS |
| TC04-a | Queue FIFO / approve | `test_04_queue_workflow.txt`: view queue, approve | First application (#1, Salma) is approved first, queue shrinks to 2 | "#1 (ID 2024040) approved"; queue front becomes #2 | PASS |
| TC04-b | Approval blocked | approve #2 for full Chess Club | Refused and **not dequeued** | "club 30 is full … stays at the front of the queue (not dequeued)"; queue still shows #2 at front, 2/10 | PASS |
| TC04-c | Reject | reject, then approve | #2 removed; #3 approved | "#2 … rejected"; "#3 (ID 2024045) approved" | PASS |
| TC04-d | Application validation | apply with existing member ID, with already-pending ID, with club 99 | All refused | "already a member", "already has a pending application", "Club 99 not found." | PASS |
| TC04-e | Integration | list members, history, check | Approved members in list + BST, 2 ADD entries marked [approved application], CONSISTENT | 8 members, BST nodes 8, history shows #2 and #1, CONSISTENT | PASS |
| TC05-a | ID change | change 2024015 → 2024099, search both | Old ID not found, new ID found (BST re-indexed) | "2024015 not found", 2024099 found | PASS |
| TC05-b | Undo (LIFO) | role, status, remove 2024001, then 4 × undo | Undone in order: remove → status → role → ID | #4, #3, #2, #1 undone in that order; Mona restored as President/Active; 2024015 found again, 2024099 not found | PASS |
| TC05-c | Undo on empty stack | 5th undo | Safe message | "Nothing to undo (history stack is empty)." | PASS |
| TC05-d | Consistency after undo | check | 6 members, BST 6, CONSISTENT | "List size == BST size == 6", CONSISTENT | PASS |
| TC06-a | BST traversals | add 50,30,70,20,40,60,80,90; traversals | In: 20…90; Pre: 50 30 20 40 70 60 80 90; Post: 20 40 30 60 90 80 70 50 | Same as expected | PASS |
| TC06-b | BST delete leaf | remove 20 | removed | "Member 20 … removed." | PASS |
| TC06-c | BST delete one child | remove 80 (child 90) | 90 moves up | removed; 90 still found in traversals | PASS |
| TC06-d | BST delete two children | remove root 50 | Successor 60 becomes root | Pre-order starts with 60: 60 30 40 70 90 | PASS |
| TC06-e | Delete nonexistent | remove 50 again | Refused | "Member 50 not found." | PASS |
| TC07 | Full capacity (fixed array) | `test_07_queue_full.txt`: 11 applications | 10 accepted, 11th refused | Applications #1–#10 accepted; 11th: "Application queue is full (10 pending)"; view shows 10/10 | PASS |
| TC08 | Sorting algorithm | `test_08_sorting.txt`: sort by name, by club then name, invalid choice 3 then 1 | Correct order, comparisons shown, invalid choice refused | By name: Hany, Karim, Laila, Mona, Nour, Ziad (6 comparisons, worst 15); by club: 10,10,20,20,30,30 (8 comparisons); `3` refused | PASS |
| TC09-a | Undo that is no longer possible | add member to club 40, remove member, remove club 40, undo | Undo refused with reason, no data changed | "not possible: club 40 no longer exists … no data was changed." | PASS |
| TC09-b | Undo of an approval | submit, approve, undo | Member removed from list and BST; application not returned to the queue | "member 7 removed from list and BST. (The application is NOT returned to the queue.)"; queue empty; CONSISTENT | PASS |
| TC10-a | Boundary: capacity 1 | club capacity 1, add 2 members | 2nd refused | "Club 1 is full (1 members)." | PASS |
| TC10-b | Boundary: max values | club 9999, capacity 500, member ID 999999999 | Accepted | Added | PASS |
| TC10-c | Boundary: over max | member ID 1000000000 | Refused | "between 1 and 999999999" | PASS |
| TC10-d | Single element | remove first member, remove club, check | BST height 1 with one member, CONSISTENT | "BST nodes: 1 \| BST height: 1", CONSISTENT | PASS |
| TC11 | Input ends during an operation | `test_11_eof.txt` (input stops after member ID) | Program exits safely, no crash or leak | "Input ended. Exiting safely."; Valgrind clean | PASS |

## Part C – Memory checks

| Check | Command | Result |
|---|---|---|
| Leaks / invalid access, unit tests | `valgrind --leak-check=full ./unit_tests` | 0 errors, 0 leaks |
| Leaks / invalid access, TC01–TC11 | `valgrind --leak-check=full ./club_manager < inputs/<file>` | 0 errors, 0 leaks in all 11 runs |

## Not tested

| Item | Reason |
|---|---|
| Compilation with MinGW / Dev-C++ / Code::Blocks on Windows | Not available in our test environment. The code uses only standard C++11, so it is expected to work, but each team member should compile it on their own machine before the discussion and record the result here. |

# Test Cases – Campus Club Membership Manager

Every test below was **actually run** with g++ 13.3 (`-std=c++11 -Wall -Wextra -pedantic`, no warnings) on Linux. Each run was also checked with Valgrind (`--leak-check=full`): **0 memory leaks and 0 memory errors in all 8 runs.**

- `inputs/`: the exact keyboard input for each test (one line = one entry)
- `outputs/`: the program's raw output
- `transcripts/`: console sessions with the typed input shown

## How to reproduce

```bash
cd Source_Code
g++ -std=c++11 -Wall club_manager.cpp -o club_manager
./club_manager < ../Tests/inputs/test_05_stack_undo.txt
```

On Windows: `club_manager.exe < ..\Tests\inputs\test_05_stack_undo.txt`
On Linux/macOS: `bash Tests/run_all_tests.sh` runs all tests.

## Results

| TC | Category | Steps | Expected | Actual | Outcome |
|---|---|---|---|---|---|
| TC01 | Empty structures | Options 5, 6, 7, 9, 10, 11, 12, then remove / search / update ID 5 | Safe message, no crash | "No members.", empty traversals, "No pending applications.", "No changes.", "Nothing to undo.", "Not found." | PASS |
| TC02-a | Invalid menu input | `abc`, `99`, `-1`, empty line, `7x` | Refused, menu asks again | "Invalid input (0-12)." five times | PASS |
| TC02-b | Invalid ID | `x`, `0`, `1000000000` | Refused | "Invalid input (1-999999999)." three times | PASS |
| TC02-c | Empty name, invalid role | Empty name, role `5` | Asked again | "This field cannot be empty.", "Invalid input (1-3)." | PASS |
| TC02-d | Boundary IDs | IDs 999999999 and 1 | Accepted | Both members added and shown | PASS |
| TC02-e | Duplicate ID | Add 999999999 again | Refused | "Error: duplicate ID." | PASS |
| TC03-a | Linked List insert / traversal | Add 50, 30, 70, 20, 60, 80; option 5 | 6 members shown, newest first (insertion at head) | 80, 60, 20, 70, 30, 50; Total 6 | PASS |
| TC03-b | BST traversals | Option 6 | Inorder 20 30 50 60 70 80; Preorder 50 30 20 70 60 80 | Same | PASS |
| TC03-c | BST search | Search 30, search 99 | 30 found, 99 not found | Same | PASS |
| TC03-d | BST delete: leaf | Remove 80 | Preorder 50 30 20 70 60 | Same | PASS |
| TC03-e | BST delete: one child | Remove 30 (only child 20) | Preorder 50 20 70 60 | Same | PASS |
| TC03-f | BST delete: two children | Remove root 50 | Successor 60 becomes root: preorder 60 20 70 | Same | PASS |
| TC03-g | Delete missing ID | Remove 50 again | "Not found." | Same; list shows 3 members | PASS |
| TC04-a | Queue enqueue | 5 applications (100–104) | Pending 1 … 5 | Same | PASS |
| TC04-b | Queue duplicate check | Apply with member ID 20 | Refused | "Error: duplicate ID." | PASS |
| TC04-c | Queue full | 6th application (105) | Refused | "Error: queue is full." | PASS |
| TC04-d | FIFO + integration | Approve front, then reject next | 100 approved (joins list, BST, stack); 101 rejected; 102 becomes front | Same; history shows "ADD member 100" | PASS |
| TC05-a | Stack push | Add 50, 30; update 30 (President, Suspended); remove 50; option 11 | History top to bottom: REMOVE 50, UPDATE 30, ADD 30, ADD 50 | Same | PASS |
| TC05-b | Undo remove | Undo; search 50 | 50 restored | "50 \| Ali \| Robotics \| Member \| Active" | PASS |
| TC05-c | Undo update | Undo; search 30 | Back to Officer / Active | Same | PASS |
| TC05-d | Undo add | Undo twice | Both members removed | "No members." | PASS |
| TC05-e | Undo on empty stack | Undo; option 11 | Safe message | "Nothing to undo.", "No changes." | PASS |
| TC06 | Insertion sort | Names sara, Ziad, Mona, Ahmed, Karim; option 7 | Sorted by name | Ahmed, Karim, Mona, Ziad, sara (lowercase sorts after uppercase: string comparison is case-sensitive) | PASS |
| TC07 | Approval blocked | Apply with ID 200, then add member 200 directly, approve | Approval refused, application **not dequeued**; then rejected | "Cannot approve: duplicate ID. Application stays in queue."; queue still shows 200; after reject: "No pending applications." | PASS |
| TC08 | Input ends mid-operation | Input stops after the name | Program exits without crash or leak | Exits normally; Valgrind clean | PASS |

## Not tested

| Item | Reason |
|---|---|
| Compiling on Windows (MinGW, Code::Blocks, Dev-C++) | Not available in our test environment. Each member should compile on their own machine before the discussion and update this row. |

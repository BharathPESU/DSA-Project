# Sensor Data Logger - DSA Project
## Priority Queue Implementation (Railway Time Format)

This C project implements a **Sensor Data Logger** using a **Priority Queue** data structure. Priority is based on **railway time format (HH:MM)** where earlier times have higher priority.

**Key Features:**
- ✅ No `time.h` header used - custom time implementation
- ✅ Railway time format: 0:00 to 23:59
- ✅ Integer sensor values
- ✅ Priority queue with sorted insertion
- ✅ Multi-file approach (header + source + main)
- ✅ Dynamic memory allocation
- ✅ No global variables

---

## � Quick Start - How to Compile and Run

### **Method 1: Using Makefile (Recommended)**

```bash
# Navigate to project directory
cd /home/bharath/studyMaterial/DSA/project2.0

# Compile the project
make

# Run the application
./sensor_logger

# OR compile and run in one command
make run
```

**Additional Makefile commands:**
```bash
make clean      # Remove compiled files
make test       # Run automated tests
make memcheck   # Check for memory leaks (requires valgrind)
make help       # Show all available commands
```

### **Method 2: Manual Compilation with GCC**

```bash
# Navigate to project directory
cd /home/bharath/studyMaterial/DSA/project2.0

# Compile all source files
gcc -std=c11 -Wall -Wextra -O2 sensor.c main.c -o sensor_logger

# Run the compiled program
./sensor_logger
```

**Compilation flags explained:**
- `-std=c11`: Use C11 standard
- `-Wall -Wextra`: Enable all warnings
- `-O2`: Optimization level 2
- `-o sensor_logger`: Output executable name

### **Expected Output on Start:**

```
╔════════════════════════════════════════╗
║   SENSOR DATA LOGGER - DSA PROJECT    ║
║    Priority Queue Implementation      ║
╚════════════════════════════════════════╝

Type 'help' for available commands

> 
```

---

## 📁 Project Structure

```
project2.0/
├── sensor.h         - Header file with declarations
├── sensor.c         - Implementation of all functions
├── main.c           - Main program with interactive interface
├── Makefile         - Build automation
├── test_demo.sh     - Automated test script
└── README.md        - This file
```

---

## 📋 Available Commands

| Command | Description | Example |
|---------|-------------|---------|
| `add <value> <hour> <minute>` | Add sensor data with timestamp | `add 25 14 30` |
| `avg` | Show average of all values | `avg` |
| `size` | Show queue size | `size` |
| `peek` | View highest priority without removing | `peek` |
| `dequeue` | Remove highest priority element | `dequeue` |
| `delete <hour> <minute>` | Delete all data before given time | `delete 12 0` |
| `display` | Display all elements in priority order | `display` |
| `help` | Show command list | `help` |
| `quit` | Exit program | `quit` |

---

## 👥 Team Responsibilities (3 Students)

### **Student 1: Add Data & Queue Size Management**

#### **Functions to Explain:**

**1. Create Queue** - `sensor_queue_create()`
- **File:** `sensor.c` (lines 33-44)
- **Functionality:**
  - Allocates memory for priority queue
  - Initializes head pointer, size, and sum
  - Returns pointer to new queue or NULL on failure

**2. Add Data (Priority Queue Insert)** - `sensor_enqueue()`
- **File:** `sensor.c` (lines 46-86)
- **Functionality:**
  - Validates input (time format: 0-23 hours, 0-59 minutes)
  - Creates new node with sensor value and timestamp
  - **Inserts in sorted order** (priority based on time)
  - Earlier times have higher priority (min-heap concept)
  - Maintains sorted linked list
  - Updates size and running sum

**Code Logic:**
```c
// Priority Queue Insert Algorithm:
// 1. Validate time format (0:00 to 23:59)
// 2. Create new node
// 3. Find correct position in sorted list
// 4. Insert while maintaining priority order
// 5. Update queue metadata (size++, sum += value)
```

**Time Complexity:**
- Insert: O(n) worst case - needs to find correct position
- Better than unsorted queue which needs O(n) to find min

**Demo Commands:**
```bash
> add 25 8 30      # Add value 25 at 08:30
> add 30 14 45     # Add value 30 at 14:45
> add 20 6 15      # Add value 20 at 06:15 (becomes highest priority)
> size             # Shows: 3
```

**3. Queue Size** - `sensor_queue_size()`
- **File:** `sensor.c` (lines 88-91)
- **Functionality:**
  - Returns current number of elements
  - O(1) time complexity

**Key Concepts:**
- Priority Queue ADT
- Sorted insertion
- Railway time format (24-hour)
- Time comparison logic
- Dynamic memory allocation

---

### **Student 2: Average Calculation & Peek Operation**

#### **Functions to Explain:**

**1. Calculate Average** - `sensor_get_average()`
- **File:** `sensor.c` (lines 96-102)
- **Functionality:**
  - Computes average of all sensor values
  - Uses **running sum** for O(1) efficiency
  - Returns -1.0 if queue is empty
  - **Optimization:** No traversal needed!

**Code Logic:**
```c
// Average Calculation:
// average = sum / size
// Running sum is maintained during:
//   - Insert: sum += value
//   - Delete: sum -= value
// Time Complexity: O(1)
```

**Demo Commands:**
```bash
> add 20 8 0       # Add value 20 at 08:00
> add 30 10 0      # Add value 30 at 10:00
> add 40 12 0      # Add value 40 at 12:00
> avg              # Shows: 30.00 (90/3)
```

**2. Peek Operation** - `sensor_peek()`
- **File:** `sensor.c` (lines 104-115)
- **Functionality:**
  - Views highest priority element **without removing**
  - Returns earliest time entry (head of queue)
  - Does not modify queue structure
  - Returns sensor value and timestamp through pointers

**Code Logic:**
```c
// Peek Operation:
// 1. Check if queue is empty
// 2. Return head element data via output parameters
// 3. Do NOT modify queue
// Time Complexity: O(1)
```

**Demo Commands:**
```bash
> add 25 8 30
> add 30 14 45
> peek             # Shows: Time: 08:30, Value: 25
> peek             # Still shows: Time: 08:30, Value: 25 (not removed)
> size             # Still 2 (unchanged)
```

**Key Concepts:**
- Running sum optimization (O(1) vs O(n))
- Peek vs Dequeue difference
- Priority queue properties
- Pointer parameters for multiple return values
- Constant time access to highest priority

**Why Peek is Important:**
- Check next element without committing to removal
- Useful for conditional processing
- Non-destructive observation

---

### **Student 3: Delete Operations & Display**

#### **Functions to Explain:**

**1. Dequeue (Remove Highest Priority)** - `sensor_dequeue()`
- **File:** `sensor.c` (lines 120-137)
- **Functionality:**
  - Removes highest priority element (earliest time)
  - Removes from head of linked list
  - Updates size and sum
  - Frees memory to prevent memory leaks
  - Returns 0 on success, -1 if empty

**Code Logic:**
```c
// Dequeue Operation:
// 1. Check if queue is empty
// 2. Store head pointer in temp
// 3. Move head to next node
// 4. Update: size--, sum -= value
// 5. Free memory of removed node
// Time Complexity: O(1)
```

**Demo Commands:**
```bash
> add 20 6 0
> add 25 8 0
> add 30 10 0
> display          # Shows all 3 entries
> dequeue          # Removes 6:00 entry
> display          # Shows remaining 2 entries
```

**2. Delete Outdated Data** - `sensor_delete_before()`
- **File:** `sensor.c` (lines 139-165)
- **Functionality:**
  - Deletes all entries before specified time
  - Removes outdated sensor readings
  - Useful for maintaining recent data only
  - Updates size and sum for each deletion
  - Returns count of deleted entries

**Code Logic:**
```c
// Delete Before Time Algorithm:
// 1. Validate threshold time
// 2. While head exists AND head time < threshold:
//    a. Remove head node
//    b. Update size and sum
//    c. Free memory
//    d. Increment counter
// 3. Return count of deleted nodes
// Time Complexity: O(k) where k = deleted nodes
```

**Demo Commands:**
```bash
> add 20 6 0
> add 25 8 0
> add 30 10 0
> add 35 14 0
> delete 10 0      # Deletes all before 10:00 (removes 6:00 and 8:00)
> display          # Shows only 10:00 and 14:00
```

**3. Display All Elements** - `sensor_display_all()`
- **File:** `sensor.c` (lines 167-195)
- **Functionality:**
  - Displays all sensor data in priority order
  - Shows: index, timestamp (HH:MM), sensor value
  - Traverses entire linked list
  - Formatted table output
  - Does not modify queue

**Demo Commands:**
```bash
> display
========================================
  Sensor Data (Priority Order - Earliest First)
========================================
Index  Time       Sensor Value
----------------------------------------
1      06:15      20
2      08:30      25
3      14:45      30
========================================
Total entries: 3
========================================
```

**4. Destroy Queue** - `sensor_queue_destroy()`
- **File:** `sensor.c` (lines 197-210)
- **Functionality:**
  - Frees all nodes in linked list
  - Frees queue structure itself
  - Prevents memory leaks
  - Called at program exit

**Key Concepts:**
- Dequeue operation (O(1) removal)
- Time-based filtering
- Memory management (malloc/free)
- Preventing memory leaks
- Linked list traversal
- Formatted output

**Memory Management:**
- Every `malloc()` must have corresponding `free()`
- Check for NULL pointers before dereferencing
- Avoid dangling pointers
- Clean up at program exit

---

## 🎯 Sample Demo Flow (For Presentation)

```bash
$ ./sensor_logger

╔════════════════════════════════════════╗
║   SENSOR DATA LOGGER - DSA PROJECT    ║
║    Priority Queue Implementation      ║
╚════════════════════════════════════════╝

Type 'help' for available commands

> help
[Shows command list]

# ===== STUDENT 1 DEMONSTRATION =====
> add 25 14 30
✓ Added: Value=25, Time=14:30

> add 20 8 15
✓ Added: Value=20, Time=08:15

> add 30 10 45
✓ Added: Value=30, Time=10:45

> add 35 20 0
✓ Added: Value=35, Time=20:00

> size
Current queue size: 4

# ===== STUDENT 2 DEMONSTRATION =====
> avg
Current average: 27.50

> peek
Highest priority (earliest time):
  Time: 08:15
  Sensor Value: 20

> display
========================================
  Sensor Data (Priority Order - Earliest First)
========================================
Index  Time       Sensor Value
----------------------------------------
1      08:15      20
2      10:45      30
3      14:30      25
4      20:00      35
========================================
Total entries: 4
========================================

# ===== STUDENT 3 DEMONSTRATION =====
> dequeue
✓ Removed: Value=20, Time=08:15

> display
========================================
Index  Time       Sensor Value
----------------------------------------
1      10:45      30
2      14:30      25
3      20:00      35
========================================
Total entries: 3
========================================

> add 15 7 30
✓ Added: Value=15, Time=07:30

> add 28 9 0
✓ Added: Value=28, Time=09:00

> display
========================================
Index  Time       Sensor Value
----------------------------------------
1      07:30      15
2      09:00      28
3      10:45      30
4      14:30      25
5      20:00      35
========================================
Total entries: 5
========================================

> delete 10 0
✓ Deleted 2 entries before 10:00

> display
========================================
Index  Time       Sensor Value
----------------------------------------
1      10:45      30
2      14:30      25
3      20:00      35
========================================
Total entries: 3
========================================

> avg
Current average: 30.00

> quit
Exiting program...

Final queue size: 3
Memory cleaned up. Goodbye!
```

---

## 📚 Key Data Structure Concepts

### 1. **Priority Queue ADT**
- Elements have associated priority
- Highest priority element accessed first
- In this project: **Earlier time = Higher priority**
- Operations: Insert, Remove-Min, Peek

### 2. **Implementation: Sorted Linked List**
- Maintains elements in sorted order
- Insert: O(n) - find correct position
- Remove-Min: O(1) - always at head
- Peek: O(1) - just view head

### 3. **Railway Time Format**
- 24-hour format: 0:00 to 23:59
- Hour: 0-23, Minute: 0-59
- Custom time structure (no `time.h` dependency)
- Time comparison: hours first, then minutes

### 4. **Optimization Techniques**
- **Running Sum:** O(1) average calculation
- **Head/Tail Pointers:** Quick access to ends
- **Sorted Insertion:** Maintains priority order

### 5. **Memory Management**
- Dynamic allocation with `malloc()`
- Proper deallocation with `free()`
- Check return values
- No memory leaks

---

## 📊 Time Complexity Analysis

| Operation | Time Complexity | Explanation |
|-----------|----------------|-------------|
| Create Queue | O(1) | Simple allocation |
| Enqueue (Insert) | O(n) | Find position in sorted list |
| Dequeue (Remove-Min) | O(1) | Remove from head |
| Peek | O(1) | Access head element |
| Get Average | O(1) | Use running sum |
| Get Size | O(1) | Stored as variable |
| Delete Before Time | O(k) | k = nodes deleted |
| Display All | O(n) | Traverse all nodes |
| Destroy Queue | O(n) | Free all nodes |

---

## 🎓 Presentation Tips

### **Student 1:**
- Explain priority queue concept
- Draw diagram showing sorted insertion
- Show time comparison logic
- Demonstrate validation checks
- Explain railway time format

### **Student 2:**
- Emphasize O(1) average optimization
- Compare with O(n) traversal approach
- Explain peek vs dequeue difference
- Show how running sum is maintained
- Demonstrate non-destructive observation

### **Student 3:**
- Show dequeue operation at head
- Explain memory cleanup importance
- Demonstrate time-based filtering
- Show formatted display output
- Emphasize memory leak prevention

---

## ✅ Project Requirements Met

- ✅ **Data Structure:** Priority Queue (Sorted Linked List)
- ✅ **Operations:** Add, Query Average, Delete Outdated
- ✅ **Multi-file Approach:** sensor.h, sensor.c, main.c
- ✅ **No time.h:** Custom time implementation
- ✅ **Railway Time:** HH:MM format (0:00 to 23:59)
- ✅ **Integer Sensor Values**
- ✅ **Dynamic Memory Allocation**
- ✅ **No Global Variables**
- ✅ **Boundary Condition Handling**
- ✅ **Return Value Checking**
- ✅ **Memory Leak Prevention**
- ✅ **Proper Naming Conventions**

---

## 🧪 Testing Scenarios

### Test Case 1: Basic Operations
```
add 25 10 0
add 30 8 0
add 20 12 0
display  → Should show: 08:00, 10:00, 12:00 (sorted)
avg      → Should show: 25.00
```

### Test Case 2: Priority Order
```
add 50 23 59
add 10 0 0
add 30 12 30
peek     → Should show: 00:00, Value=10 (earliest)
```

### Test Case 3: Delete Operations
```
add 10 6 0
add 20 8 0
add 30 10 0
add 40 14 0
delete 10 0  → Removes 6:00 and 8:00
display      → Shows only 10:00 and 14:00
```

### Test Case 4: Edge Cases
```
add 25 0 0      → Valid (midnight)
add 30 23 59    → Valid (last minute of day)
add 40 24 0     → Invalid (out of range)
add 50 10 60    → Invalid (minute > 59)
```

---

## 📖 Learning Outcomes

By completing this project, students will understand:
1. ✅ Priority Queue implementation
2. ✅ Sorted insertion algorithms
3. ✅ Time-based data management
4. ✅ Dynamic memory allocation in C
5. ✅ Multi-file project organization
6. ✅ Memory leak prevention
7. ✅ Algorithm optimization (running sum)
8. ✅ Custom data type design (Time structure)
9. ✅ Linked list operations
10. ✅ Real-world sensor data logging

---

## 🔍 Code Quality Features

- ✅ Comprehensive error checking
- ✅ Input validation
- ✅ Clear error messages
- ✅ Consistent naming conventions
- ✅ Detailed comments
- ✅ Modular design
- ✅ Separation of concerns
- ✅ No magic numbers
- ✅ Proper indentation
- ✅ Memory safety

---

## 📝 Notes

- Priority is based on **earliest time first** (min-heap concept)
- Time format is **24-hour railway format** (HH:MM)
- **No external time libraries** used (`time.h` not included)
- All sensor values are **integers**
- Queue maintains **sorted order** at all times
- Average calculation uses **running sum** for efficiency
- All memory is **properly freed** to prevent leaks

---

**End of Documentation**

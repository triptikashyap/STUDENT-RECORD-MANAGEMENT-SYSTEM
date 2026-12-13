# Student Record Management System in C

A modular, console-based **Student Record Management System** built in **C** using **Singly Linked Lists** and **File Handling**. It allows users to manage student records dynamically in memory and persist them across sessions.

---

## Features

- **Add Record (`a/A`):** Insert new student details (Roll Number, Name, Marks) dynamically using linked list nodes.
- **Delete Record (`d/D`):** Remove a specific student record or delete all records (`l/L`) with proper memory deallocation (`free()`).
- **Show Records (`s/S`):** Display all stored student records in a structured tabular format.
- **Modify Record (`m/M`):** Update existing student details by searching via Roll Number or Name.
- **Sort & Reverse (`t/T`, `r/R`):** Sort the student list or reverse the linked list order in place.
- **Persistent Storage (`v/V`):** Save records to a file and automatically reload them when the program starts again.

---

## Project Structure

| File | Description |
| :--- | :--- |
| `student.h` | Structure definition (`struct st`), macros, and function prototypes |
| `stud_main.c` | Menu-driven interface, file loading on startup, and exit handling |
| `stud_add.c` | Logic to allocate and insert new student nodes |
| `stud_del.c` | Logic to delete individual or all student nodes safely |
| `stud_show.c` | Displays all student records in the linked list |
| `stud_mod.c` | Searches and updates student information |
| `stud_save.c` | Writes the linked list data to a persistent file |

---

## How to Compile & Run

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/triptikashyap/STUDENT-RECORD-MANAGEMENT-SYSTEM.git](https://github.com/triptikashyap/STUDENT-RECORD-MANAGEMENT-SYSTEM.git)
   cd STUDENT-RECORD-MANAGEMENT-SYSTEM

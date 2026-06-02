Academic Student Management System (C)
A robust and highly efficient Academic Data Management System built entirely in C. This project is designed to handle comprehensive student records, academic performance tracking, and data persistence using advanced data structures and memory management techniques.

🧠 Data Structures & Technical Highlights
Unlike basic management systems, this project is engineered for performance and scalability, utilizing core computer science concepts:

Binary Search Trees (BST): Implemented for lightning-fast student retrieval and searching operations.

Heaps: Utilized for efficient sorting algorithms and instantly extracting top-performing students based on academic metrics.

Linked Lists: Handled dynamic memory allocation for flexible, size-independent record keeping.

Persistent File Storage: Engineered to securely save and load all system states via text/binary files, ensuring no data loss between sessions.

✨ 16 Core Features
Add New Student: Dynamically allocate memory and register a new student with personal and academic details.

Delete Student: Safely remove a student record from the system and free allocated memory without memory leaks.

Update Records: Modify existing student information, such as contact details or enrolled department.

Search by ID (O(log n)): Rapidly locate a specific student using Binary Search Tree traversal.

Search by Name: Find students based on string matching and alphabetical sorting.

Display All Students: Print a formatted, tabular list of all currently registered students.

Add Course Grades: Insert specific course scores and credits for individual students.

Automated GPA Calculation: Dynamically compute and update the Grade Point Average whenever new grades are added.

Sort by GPA (Heap Sort): Utilize a Max-Heap to efficiently sort the student database from highest to lowest GPA.

Top Performers View: Instantly extract the top N students for academic honors or scholarship lists.

Filter by Department: Group and display students based on their specific engineering or academic faculty.

Save State to File: Serialize the current tree/list structures and export them to a persistent data file.

Load State from File: Parse the storage file upon system startup to rebuild the database seamlessly.

Academic Report Generation: Export a clean, formatted text file containing a summary of student statistics and system data.

Waitlist/Queue Management: Manage registration queues for specific courses using structured lists.

System Wipe & Reset: Securely traverse all data structures to free all pointers, clearing the database completely while preventing segmentation faults.

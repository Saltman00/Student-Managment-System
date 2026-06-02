#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "students.h"
#include "course.h"
#include "sorting.h"
#include "heap.h"
#include "stack.h"
#include "queue.h"
#include "file_io.h"
#include "benchmark.h"


void display_menu() {
    printf("\n==============================================\n");
    printf("   UMinho - ACADEMIC DATA MANAGEMENT SYSTEM\n");
    printf("==============================================\n");
    printf("1. Register Student\n");
    printf("2. Search by ID (Binary Search)\n");
    printf("3. Search by Name (Sequential Search)\n");
    printf("4. View All Students\n");
    printf("5. Delete Student\n");
    printf("6. Add Course/Grade Entry\n");
    printf("7. View Student Details (Report Card & GPA)\n");
    printf("8. View Course Average\n");
    printf("9. Sort by Name Alphabetically (Bubble Sort )\n");
    printf("10. Sort by Grade (Quick Sort )\n");
    printf("11. Top N Academic Ranking (Max-Heap )\n");
    printf("12. Undo Last Operation (Undo )\n");
    printf("13. Create Administrative Request (Enqueue )\n");
    printf("14. Process Next Request (Dequeue )\n");
    printf("15. Save Data to File (Manual Save )\n");
    printf("16. Run Performance Benchmark (Time )\n");
    printf("0. Exit\n");
    printf("----------------------------------------------\n");
    printf("Your Selection: ");
}

int main() {
    SystemData *mySystem = initialize_system(10); /* Initial dynamcly array*/
    Node* root = NULL;                             /* root for BST */
    StackNode* undoStack = NULL;                   /* Stacks: History log  */
    AdminQueue* myQueue = init_queue();            /* Queues: Administrative requests queue */
    int choice = -1;
    int searchID;
    char tempName[100];
    Student tempStudent;

    /* automatic load from txt*/
    load_data_from_file(&root, "academic_data.txt");

    while (choice != 0) {
        display_menu();
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); 
            continue;
        }
        /* register student*/
        switch (choice) {
            case 1: 
                printf("\nID : ");
                scanf("%d", &searchID);
                
                
                if (search_student(root, searchID) != NULL) {
                    printf("\n>>> [Warning] Student with ID %d is already registered!\n", searchID);
                } else {
                    tempStudent.student_id = searchID;
                    printf("Full Name: ");
                    scanf(" %[^\n]", tempStudent.name); 
                    tempStudent.final_grade = 0.0f; 
                    insert_student(&root, tempStudent);
                    
                    
                    push_operation(&undoStack, OP_INSERT, tempStudent);
                    printf(">>> Student registered successfully.\n");
                }
                break;

            case 2: /* Binary Search */
                {
                    printf("\nEnter ID to search: ");
                    scanf("%d", &searchID);
                    Node* fID = search_student(root, searchID);
                    if (fID) printf(">>> Found: %s\n", fID->student.name);
                    else printf(">>> Student not found.\n");
                }
                break;

            case 3: /* Sequential Search */
                {
                    printf("\nEnter Full Name to search: ");
                    scanf(" %[^\n]", tempName); 
                    Node* fName = search_student_by_name(root, tempName);
                    if (fName) printf(">>> Found! ID: %d | GPA: %.2f\n", fName->student.student_id, fName->student.final_grade);
                    else printf(">>> No student found with this name.\n");
                }
                break;

            case 4: /* listing according to BST	 */
                printf("\n--- ALL REGISTERED STUDENTS LIST ---\n");
                print_in_order(root);
                break;

            case 5: /* Delete student */
                {
                    printf("\nEnter ID to delete: ");
                    scanf("%d", &searchID);
                    Node* found = search_student(root, searchID);
                    if (found != NULL) {
                        push_operation(&undoStack, OP_DELETE, found->student);
                        delete_student(&root, searchID);
                        printf(">>> Student record deleted successfully.\n");
                    } else {
                        printf("\n>>> Student not found, deletion aborted.\n");
                    }
                }
                break;

            case 6: /* Grade entry for specified lecture */
                {
                    printf("\nStudent ID: ");
                    scanf("%d", &searchID);
                    Node* st = search_student(root, searchID);
                    if (st) {
                        float g;
                        printf("Course Name: ");
                        scanf(" %[^\n]", tempName); 
                        printf("Grade: ");
                        scanf("%f", &g);
                        add_course_to_student(&(st->courses), tempName, g);
                        st->student.final_grade = calculate_student_average(st->courses); /* Recalculate dynamic GPA */
                        printf(">>> Grade saved successfully and student GPA updated.\n");
                    } else {
                        printf(">>> Student not found.\n");
                    }
                }
                break;

            case 7: /* showing grades*/
                {
                    printf("\nEnter Student ID: ");
                    scanf("%d", &searchID);
                    Node* d = search_student(root, searchID);
                    if (d) {
                        printf("\nSTUDENT: %s\n", d->student.name);
                        print_courses(d->courses);
                        printf("GPA: %.2f\n", d->student.final_grade);
                    } else {
                        printf(">>> Student not found.\n");
                    }
                }
                break;

            case 8: /* course avarages */
                printf("\nCourse Name: ");
                scanf(" %[^\n]", tempName); 
                print_course_average(root, tempName);
                break;

            case 9: /* Bubble sort by grade */
                {
                    int total_st = count_students(root);
                    if (total_st > 0) {
                        Student* arr = (Student*)malloc(total_st * sizeof(Student));
                        if (arr != NULL) {
                            int idx = 0;
                            flatten_tree(root, arr, &idx);
                            bubble_sort_by_name(arr, total_st);
                            printf("\n--- STUDENT LIST SORTED BY NAME (Bubble Sort) ---\n");
                            print_student_array(arr, total_st);
                            free(arr);
                        }
                    } else {
                        printf("\n>>> No students available in the system for sorting.\n");
                    }
                }
                break;

            case 10: /* quick sort by grade */
                {
                    int total_st = count_students(root);
                    if (total_st > 0) {
                        Student* arr = (Student*)malloc(total_st * sizeof(Student));
                        if (arr != NULL) {
                            int idx = 0;
                            flatten_tree(root, arr, &idx);
                            quick_sort_by_grade(arr, 0, total_st - 1);
                            printf("\n--- STUDENT LIST SORTED BY GRADE (Quick Sort) ---\n");
                            print_student_array(arr, total_st);
                            free(arr);
                        }
                    } else {
                        printf("\n>>> No students available in the system for sorting.\n");
                    }
                }
                break;

            case 11: /* ranking max N */
                {
                    int top_n;
                    int total_st = count_students(root);
                    
                    if (total_st > 0) {
                        printf("\nHow many students do you want to display (Top N)? : ");
                        scanf("%d", &top_n);

                        Student* arr = (Student*)malloc(total_st * sizeof(Student));
                        if (arr != NULL) {
                            int idx = 0;
                            flatten_tree(root, arr, &idx); 
                            print_top_n(arr, total_st, top_n);
                            free(arr); 
                        }
                    } else {
                        printf("\n>>> No students available in the system for ranking.\n");
                    }
                }
                break;

            case 12: /* Undo the last add or delete operation*/
                {
                    OpType undoneType;
                    Student undoneStudent;
                    
                    if (pop_operation(&undoStack, &undoneType, &undoneStudent)) {
                        printf("\n>>> Performing undo operation...\n");
                        if (undoneType == OP_INSERT) {
                            delete_student(&root, undoneStudent.student_id);
                            printf(">>> UNDONE: Student record with ID %d removed from the system.\n", undoneStudent.student_id);
                        } else if (undoneType == OP_DELETE) {
                            insert_student(&root, undoneStudent);
                            printf(">>> UNDONE: Student \"%s\" restored back to the system.\n", undoneStudent.name);
                        }
                    } else {
                        printf("\n>>> No operation history available to undo!\n");
                    }
                }
                break;

            case 13: /* adminstrative ask */
                printf("\nRequesting Student ID: ");
                scanf("%d", &searchID);
                
                if (search_student(root, searchID)) {
                    printf("Requested Document (e.g., Certificate, Transcript): ");
                    scanf(" %[^\n]", tempName); 
                    enqueue(myQueue, searchID, tempName);
                    printf(">>> Request added to queue! Please wait for your turn.\n");
                } else {
                    printf(">>> [Error] Student with this ID was not found!\n");
                }
                break;

            case 14: /* adminstirative request process*/
                printf("\n--- Next Administrative Request (Processed on a First-Come, First-Served Basis) ---\n");
                dequeue(myQueue);
                break;

            case 15: /*file saving*/
                save_data_to_file(root, "academic_data.txt");
                break;

            case 16: /* time benchmark*/
                {
                    int test_size;
                    printf("\nEnter the number of random students to test (e.g., 10000, 50000): ");
                    if (scanf("%d", &test_size) == 1 && test_size > 0) {
                        run_sorting_benchmark(test_size);
                    } else {
                        printf(">>> Please enter a valid positive integer.\n");
                        while(getchar() != '\n'); /* Clear invalid input buffer */
                    }
                }
                break;

            case 0:
                printf("\nClosing the program, saving data automatically...\n");
                save_data_to_file(root, "academic_data.txt");
                break;
        }
    }

    /* Dynamic Memory Cleanup and Management */
    free_tree(root);       
    free_stack(undoStack); 
    free_queue(myQueue);   
    free_system(mySystem); 
    return 0;
}

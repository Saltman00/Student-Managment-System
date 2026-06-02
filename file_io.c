#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_io.h"

//gemini helped
/* Implemented for Extra Requirement 6 - Data Persistence in TXT Format */

/**
 * Traverses the BST nodes using a Pre-Order scheme (Root-Left-Right) 
 * and writes data systematically into a text file using tag blocks.
 */
void save_node_to_file(Node* root, FILE* file) {
    CourseNode* curr_course; /* Variable declaration pulled to top for strict C89 compliance */
    if (root == NULL) return;

    /* 1. Write core Student structure metadata */
    fprintf(file, "[STUDENT]\n");
    fprintf(file, "%d\n", root->student.student_id);
    fprintf(file, "%s\n", root->student.name);
    fprintf(file, "%.2f\n", root->student.final_grade);

    /* 2. Linearly traverse and write all enrolled courses right underneath the student block */
    curr_course = root->courses;
    while (curr_course != NULL) {
        fprintf(file, "[COURSE]\n");
        fprintf(file, "%s\n", curr_course->course_name);
        fprintf(file, "%.2f\n", curr_course->grade);
        curr_course = curr_course->next;
    }

    /* 3. Recursively continue traversal downwards through the Left and Right tree branches */
    save_node_to_file(root->left, file);
    save_node_to_file(root->right, file);
}

/**
 * Master Function: Public interface that initializes file pointers and triggers the save pipeline.
 */
void save_data_to_file(Node* root, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf(">>> [Error] Targeted data file could not be opened for writing!\n");
        return;
    }
    save_node_to_file(root, file);
    fclose(file);
    printf(">>> [SYSTEM] All academic data records successfully persisted to '%s'.\n", filename);
}

/**
 * Parses the persistent data text file upon application boot, reconstructed 
 * structural node payloads, and populates the complete student BST back into memory.
 */
void load_data_from_file(Node** root, const char* filename) {
    FILE* file;
    char buffer[256];
    Student tempStudent;
    Node* lastInserted = NULL;
    char courseName[50];
    float grade;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf(">>> [SYSTEM] No existing data storage file found. Starting with a clean database layout.\n");
        return;
    }

    /* Line-by-line tokenization loop parsing text layout blocks */
    while (fgets(buffer, sizeof(buffer), file)) {
        buffer[strcspn(buffer, "\n")] = 0; /* Strip the trailing newline character for clean evaluations */

        if (strcmp(buffer, "[STUDENT]") == 0) {
            /* Read Student ID */
            fgets(buffer, sizeof(buffer), file);
            tempStudent.student_id = atoi(buffer);
            
            /* Read Student Full Name */
            fgets(buffer, sizeof(buffer), file);
            buffer[strcspn(buffer, "\n")] = 0;
            strcpy(tempStudent.name, buffer);
            
            /* Read Dynamic Final Grade Metric */
            fgets(buffer, sizeof(buffer), file);
            tempStudent.final_grade = atof(buffer);

            /* Insert the extracted student node structure into the main tree */
            insert_student(root, tempStudent);
            
            /* Retrieve its operational tree address to safely append downstream course blocks */
            lastInserted = search_student(*root, tempStudent.student_id);
        } 
        else if (strcmp(buffer, "[COURSE]") == 0) {
            /* Read Course Name */
            fgets(buffer, sizeof(buffer), file);
            buffer[strcspn(buffer, "\n")] = 0;
            strcpy(courseName, buffer);

            /* Read Achieved Grade Value */
            fgets(buffer, sizeof(buffer), file);
            grade = atof(buffer);

            /* If an active master student record block context exists, append the course details node */
            if (lastInserted != NULL) {
                add_course_to_student(&(lastInserted->courses), courseName, grade);
            }
        }
    }
    fclose(file);
    printf(">>> [SYSTEM] Data records loaded and initialized from '%s' successfully.\n", filename);
}

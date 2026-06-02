#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "students.h"
#include "course.h"


/* Inserts a new student record into the Binary Search Tree (BST).
 */
void insert_student(Node** rootptr, Student newStudent) {
    Node* root = *rootptr;

    /* Base Case when it is NULL */
    if (root == NULL) {
        *rootptr = (Node*)malloc(sizeof(Node));
        if (*rootptr == NULL) {
            printf("[Error] Failed to allocate dynamic memory for student insertion!\n");
            return;
        }
        (*rootptr)->student = newStudent;
        (*rootptr)->courses = NULL;
        (*rootptr)->left = NULL;
        (*rootptr)->right = NULL;
        return;
    }

    /* Search for the coorect place */
    if (newStudent.student_id < root->student.student_id) {
      insert_student(&(root->left), newStudent);
    } 
    else if (newStudent.student_id > root->student.student_id) {
       insert_student(&(root->right), newStudent);
    } 
    else {
        printf("\n[Warning] Student with ID %d is already registered in the system!\n", newStudent.student_id);
    }
}

/*searching student
 */
Node* search_student(Node* root, int studentID) {
    /* Base Case*/
    if (root == NULL || root->student.student_id == studentID) {
        return root;
    }

    /* Standart BS algorithm*/
    if (studentID < root->student.student_id) {
        return search_student(root->left, studentID);
    }
    return search_student(root->right, studentID);
}

/*
printing in order recrusive alghoirtim first goes diretcly left to find minimum then prints steps on NULL return ...
 */
void print_in_order(Node* root) {
	/*base case*/
    if (root == NULL) {
        return;
    }

    print_in_order(root->left);

    /* Step 2: Process and display the current node data */
    printf("Student ID: %-8d | Name: %-25s | dynamic GPA: %.2f\n", 
           root->student.student_id, 
           root->student.name, 
           root->student.final_grade);

    print_in_order(root->right);
}

/*
frees BS recrusive alghorithm 
 */
void free_tree(Node* root) {
    if (root == NULL) {
        return;
    }

    free_tree(root->left);
    free_tree(root->right);

    if (root->courses != NULL) {
        free_courses(root->courses);
    }

    free(root);
}

/*
 * Helper function locates minimum USED GEMINI FOR THE DELETE FUNCTION
 */
Node* find_min(Node* root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

/**
 * Permanently deletes a student node from the BST while preserving structural integrity.

 */
void delete_student(Node** rootptr, int studentID) {
    Node* root = *rootptr;
    Node* temp = NULL;
    Node* replacement = NULL;

    /* Base Case: The target student was not found in the binary search path */
    if (root == NULL) {
        printf("\n[Error] Student with ID %d could not be found in the system!\n", studentID);
        return;
    }

    /* Navigation: Locate the position of the target node within the tree branches */
    if (studentID < root->student.student_id) {
        delete_student(&(root->left), studentID);
    } 
    else if (studentID > root->student.student_id) {
        delete_student(&(root->right), studentID);
    } 
    
    /* Target Found: Execute node removal protocols depending on child presence */
    else {
        /* SCENARIO A & B: The target node has either zero children or only one child */
        if (root->left == NULL) {
            temp = root->right;
            if (root->courses != NULL) free_courses(root->courses);
            free(root);
            *rootptr = temp; /* Link the remaining child branch directly to the parent node */
        } 
        else if (root->right == NULL) {
            temp = root->left;
            if (root->courses != NULL) free_courses(root->courses);
            free(root);
            *rootptr = temp; /* Link the remaining child branch directly to the parent node */
        }
        
        /* SCENARIO C: The target node contains two active child branches (The Succession Strategy) */
        else {
            /* Locate the in-order successor (smallest item in the right neighborhood) */
            replacement = find_min(root->right);
            
            /* Overwrite current record data values with the successor's attributes */
            root->student = replacement->student;
            
            /* Retain the original course list pointer metadata link layout or update if needed */
            
            /* Recursively isolate and clear the duplicate structural node from the right tree branch */
            delete_student(&(root->right), replacement->student.student_id);
        }
    }
}

/* similir to print in order goes to every node and in every node goes to every course
 */
void calculate_course_total(Node* root, char* targetCourse, float* totalGrade, int* studentCount) {
    CourseNode* current;
    if (root == NULL) return;

    calculate_course_total(root->left, targetCourse, totalGrade, studentCount);

    current = root->courses;
    /*goes to every course in the stuent*/
    while (current != NULL) {
        if (strcmp(current->course_name, targetCourse) == 0) {
            *totalGrade += current->grade;
            (*studentCount)++;
            break; 
        }
        current = current->next;
    }

    calculate_course_total(root->right, targetCourse, totalGrade, studentCount);
}

/**
 * Master Function: Public interface tasked with displaying computing results for course tracking.
 */
void print_course_average(Node* root, char* courseName) {
    float total = 0.0f;
    int count = 0;
    float avg;

    /* Invoke worker thread operation explicitly bypassing values using explicit address mapping */
    calculate_course_total(root, courseName, &total, &count);

    if (count == 0) {
        printf("\n>>> No enrolled students found for the course unit: '%s'\n", courseName);
    } else {
        avg = total / count;
        printf("\n>>> Overall Academic Average for '%s': %.2f (Total Enrolled: %d)\n", 
               courseName, avg, count);
    }
}

/*
sequantial search based on students name */
Node* search_student_by_name(Node* root, char* name) {
    Node* found_in_left = NULL;

    if (root == NULL) {
        return NULL;
    }

    if (strcmp(root->student.name, name) == 0) {
        return root;
    }

    found_in_left = search_student_by_name(root->left, name);
    if (found_in_left != NULL) {
        return found_in_left;
    }

    return search_student_by_name(root->right, name);
}

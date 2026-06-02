#ifndef STUDENTS_H
#define STUDENTS_H

#include "structures.h"
#include "course.h" 


/*
create a BS structure for student
 */
typedef struct Node {
    Student student;
    CourseNode* courses;
    struct Node *left;
    struct Node *right;
} Node;

/* named funcs*/
void insert_student(Node** root, Student newStudent);

Node* search_student(Node* root, int studentID);

Node* search_student_by_name(Node* root, char* name);

void print_in_order(Node* root);

void delete_student(Node** rootptr, int studentID);

void print_course_average(Node* root, char* courseName);

void free_tree(Node* root);

#endif /* STUDENTS_H */

#ifndef SORTING_H
#define SORTING_H

#include "structures.h"
#include "students.h"


/*functions*/

int count_students(Node* root);

void flatten_tree(Node* root, Student* arr, int* index);

void bubble_sort_by_name(Student* arr, int n);

void quick_sort_by_grade(Student* arr, int low, int high);

void print_student_array(Student* arr, int n);

#endif /* SORTING_H */

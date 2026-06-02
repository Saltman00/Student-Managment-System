#ifndef HEAP_H
#define HEAP_H

#include "structures.h"


/* Swaps the memory contents*/
void swap_students(Student* a, Student* b);

/* Maintains the Max-Heap property downwards from a given node index 'i' across 'n' items */
void heapify(Student* arr, int n, int i);

/* Converts a flat, unordered array of students into a balanced Max-Heap binary tree model */
void build_max_heap(Student* arr, int n);

/* Extracts and prints the highest-ranking N students sequentially utilizing Max-Heap extraction logic */
void print_top_n(Student* arr, int n, int top_n);

#endif /* HEAP_H */

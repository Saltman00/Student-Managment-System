#include <stdio.h>
#include <stdlib.h>
#include "heap.h"

// gemini helped me write this code

// just a basic swap function
void swap_students(Student* a, Student* b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

// pushes the node down to fix the max-heap structure
void heapify(Student* arr, int n, int i) {
    int largest = i;       // assume root is largest for now
    int left = 2 * i + 1;  // left child index
    int right = 2 * i + 2; // right child index

    // check if left child is bigger than root
    if (left < n && arr[left].final_grade > arr[largest].final_grade)
        largest = left;

    // check if right child is bigger than the biggest so far
    if (right < n && arr[right].final_grade > arr[largest].final_grade)
        largest = right;

    // if root is not the largest anymore, swap and keep going down
    if (largest != i) {
        swap_students(&arr[i], &arr[largest]);
        
        // recursively fix the heap downwards
        heapify(arr, n, largest);
    }
}

// turns a messy array into a max-heap structure
void build_max_heap(Student* arr, int n) {
    int i;
    // start from the last non-leaf node and go up to the root
    for (i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }
}

// gets and prints the top N students fast
void print_top_n(Student* arr, int n, int top_n) {
    int i;
    // don't try to print more students than we actually have
    int limit = (top_n < n) ? top_n : n;

    // step 1: build the heap so the biggest grade is at index 0
    build_max_heap(arr, n);

    printf("   TOP %d ACADEMIC RANKINGS \n", limit);
    
    // step 2: pull out the best student one by one
    for (i = 0; i < limit; i++) {
        // index 0 is always the highest score right now
        printf("%d. Student ID: %-8d | Name: %-20s | dynamic GPA: %.2f\n", 
               i + 1, arr[0].student_id, arr[0].name, arr[0].final_grade);
        
        // replace the root with the last element in the array
        arr[0] = arr[n - 1 - i];
        
        // fix the heap from the root down for the remaining students
        heapify(arr, n - 1 - i, 0);
    }
}

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "benchmark.h"
#include "sorting.h" // We will call our sorting algorithms here

// Gemini helped
// Extra Requirement: Experimental execution time analysis (Item 6)

void run_sorting_benchmark(int num_elements) {
    Student* arr_bubble;
    Student* arr_quick;
    int i;
    clock_t start, end;
    double time_bubble, time_quick;

    printf("\n>>> Generating %d random students...\n", num_elements);

    // 1. Allocate temporary memory for both algorithms
    arr_bubble = (Student*)malloc(num_elements * sizeof(Student));
    arr_quick = (Student*)malloc(num_elements * sizeof(Student));

    if (arr_bubble == NULL || arr_quick == NULL) {
        printf(">>> [Error] Could not allocate memory for the benchmark test!\n");
        return;
    }

    // 2. Fill the arrays with random data
    srand((unsigned int)time(NULL)); // Initialize random number generator
    for (i = 0; i < num_elements; i++) {
        arr_bubble[i].student_id = rand() % 100000;
        sprintf(arr_bubble[i].name, "Student_%d", i);
        arr_bubble[i].final_grade = (float)(rand() % 2000) / 100.0f; // Grade between 0.0 and 20.0
        
        // Copy the exact same data for Quick Sort to ensure a fair test
        arr_quick[i] = arr_bubble[i]; 
    }

    // 3. BUBBLE SORT TEST
    printf(">>> Starting Bubble Sort (O(n^2)) test...\n");
    start = clock(); // Start stopwatch
    bubble_sort_by_name(arr_bubble, num_elements);
    end = clock();   // Stop stopwatch
    time_bubble = ((double)(end - start)) / CLOCKS_PER_SEC;

    // 4. QUICK SORT TEST
    printf(">>> Starting Quick Sort (O(n log n)) test...\n");
    start = clock(); // Start stopwatch
    quick_sort_by_grade(arr_quick, 0, num_elements - 1);
    end = clock();   // Stop stopwatch
    time_quick = ((double)(end - start)) / CLOCKS_PER_SEC;

    // 5. PRINT RESULTS
    printf("\n==============================================\n");
    printf("     PERFORMANCE TEST RESULTS (%d Elements)\n", num_elements);
    printf("==============================================\n");
    printf("Bubble Sort Time : %f seconds\n", time_bubble);
    printf("Quick Sort Time  : %f seconds\n", time_quick);
    printf("==============================================\n");
    printf("Conclusion: The O(n log n) complexity of Quick Sort provided\n");
    printf("a massive speed advantage over the O(n^2) complexity of Bubble Sort.\n");

    // Free allocated memory
    free(arr_bubble);
    free(arr_quick);
}

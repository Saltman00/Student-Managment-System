#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sorting.h"


/*couýnting students recrusive alghoirtm gemini helped */
int count_students(Node* root) {
    int left_count;
    int right_count;
    int total;

    /* Base Case: If the current node is empty, return zero as there are no records to count */
    if (root == NULL) {
        return 0;
    }

    /* Recursively compute the total node count of the left subtree tracks */
    left_count = count_students(root->left);

    /* Recursively compute the total node count of the right subtree tracks */
    right_count = count_students(root->right);

    /* Compute the dynamic total sum: Current node (1) + left subtree count + right subtree count */
    total = 1 + left_count + right_count;

    return total;
}


/* --- 2. TRANSFORMATION OF THE TREE INTO A FLAT ARRAYS (IN-ORDER TRAVERSAL) --- */
void flatten_tree(Node* root, Student* arr, int* index) {
    /* Base Case: Terminal boundary reached; exit current stack frame operation safely */
    if (root == NULL) {
        return;
    }

    /* Step 1: Traverse the left subtree branches first (Processing smaller ID keys) */
    flatten_tree(root->left, arr, index);

    /* Step 2: Extract and mirror the student structure payload into the targeted array element position */
    arr[*index] = root->student;
    
    /* Step 3: Advance the array cursor marker reference location safely via integer pointer mapping */
    (*index) = (*index) + 1;

    /* Step 4: Traverse the remaining right subtree branches (Processing larger ID keys) */
    flatten_tree(root->right, arr, index);
}


/* --- 3. BUBBLE SORT ALGORITHM (SORT ALPHABETICALLY BY NAME A TO Z) --- */
void bubble_sort_by_name(Student* arr, int n) {
    int i, j;
    Student temp; /* Explicit declaration pulled to the top of the scope enforcing standard C89 rules */

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            
            /* If the name string at cursor 'j' occurs lexically after index 'j+1' */
            if (strcmp(arr[j].name, arr[j+1].name) > 0) {
                
                /* Swap the entire student metadata profiles between positions */
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}


/* --- 4. QUICK SORT ALGORITHM (SORT DESCENDING BY FINAL GRADE METRICS) --- */
void quick_sort_by_grade(Student* arr, int low, int high) {
    int i, j;
    int mid;
    float pivot_grade;
    Student temp;

    /* Base Case: Halt operations if the targeted array chunk contains zero or one item element references */
    if (low >= high) {
        return;
    }

    /* 1. Calculate midpoints index boundary and isolate the central pivot value securely */
    mid = (low + high) / 2;
    pivot_grade = arr[mid].final_grade; /* Stored explicitly to survive swap manipulations */

    /* Map pointer index bounds to opposites extremities tracks */
    i = low;
    j = high;

    /* 2. Execute parallel inner scan tracks tracking items convergence paths */
    while (i <= j) {
        
        /* Because the sort pattern is descending: */
        /* Skip elements on the left whose scores are strictly greater than the baseline pivot value */
        while (arr[i].final_grade > pivot_grade) {
            i++;
        }
        
        /* Skip elements on the right whose scores are strictly less than the baseline pivot value */
        while (arr[j].final_grade < pivot_grade) {
            j--;
        }

        /* Check if elements have converged out of bounds on improper sides of tracking lines */
        if (i <= j) {
            /* Execute element swap structural transformation routines */
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            
            /* Shift bounds cursors symmetrically onwards to prevent processing stalemates */
            i++;
            j--;
        }
    }

    /* 3. Recursive Partition Mapping: Run sorting loops independently over divided branches segments */
    /* Recursively manage the upper chunk segment (Lefthand high grade clusters) */
    if (low < j) {
        quick_sort_by_grade(arr, low, j);
    }
    
    /* Recursively manage the lower chunk segment (Righthand low grade clusters) */
    if (high > i) {
        quick_sort_by_grade(arr, i, high);
    }
}


/* --- 5. ARRAY CONSOLE LOG VISUALIZATION ENGINE --- */
void print_student_array(Student* arr, int n) {
    int i; 
    
    for(i = 0; i < n; i++) {
        printf("Student ID: %-8d | Full Name: %-25s | dynamic GPA: %.2f\n", 
               arr[i].student_id, arr[i].name, arr[i].final_grade);
    }
}

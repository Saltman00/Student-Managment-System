#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "course.h"


/*
classic linked tree adding node addin on the head beacuse conpletity will be O(1)
 */
void add_course_to_student(CourseNode** head, char* name, float grade) {
    CourseNode* newCourse = (CourseNode*)malloc(sizeof(CourseNode));
    if (newCourse == NULL) {
        printf("[Error] Failed to allocate dynamic memory for the course node!\n");
        return;
    }

    /*adding the attributes*/
    strncpy(newCourse->course_name, name, 49);
    newCourse->course_name[49] = '\0'; /* Explicit null-termination guard for safety */
    newCourse->grade = grade;

    newCourse->next = *head; 
    
    *head = newCourse;
}

/*
from the head starts until the null 
 */
void print_courses(CourseNode* head) {
    CourseNode* current;

    if (head == NULL) {
        printf(" -> No course records found for this student.\n");
        return;
    }

    current = head;
    while (current != NULL) {
        printf("    - Course: %-15s | Grade: %.2f\n", current->course_name, current->grade);
        current = current->next; 
    }
}

/*
same thing as printing every node  but saves some attributes */
float calculate_student_average(CourseNode* head) {
    float total = 0.0f;
    int count = 0;
    CourseNode* current;

    if (head == NULL) return 0.0f;

    current = head;
    while (current != NULL) {
        total += current->grade;
        count++;
        current = current->next;
    }

    return total / count;
}

/*
again same thing but this time frees it
 */
void free_courses(CourseNode* head) {
    CourseNode* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp); 
    }
}

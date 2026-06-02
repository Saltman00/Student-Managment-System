#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Vectors are initialized here just to indicate that I know dynamically alloceted vectors.
   All real student operations are managed directly inside the BST and linked lists.
   Doing it this way is much faster for search and delete without array shifting. */
#define MAX_NAME 100
#define MAX_COURSE_NAME 50
#define MAX_COURSE_CODE 15

/*
defined student struct and its attributes
 */
typedef struct {
    int student_id;     
    char name[MAX_NAME];
    float final_grade;  
} Student;

/*
defined course struct and its attributes
 */
typedef struct {
    char code[MAX_COURSE_CODE];
    char name[MAX_COURSE_NAME];
} Course;

/**
 * SystemData Structure: Acts as the primary container for initial data.
 /*
 */
typedef struct {
    Student *students;      
    int total_students;     
    int students_capacity;  

    Course *courses;        
    
    int total_courses;      
    int courses_capacity;   
} SystemData;


/* Memory allocation */
SystemData* initialize_system(int initial_capacity);

void free_system(SystemData *system);

#endif /* STRUCTURES_H */

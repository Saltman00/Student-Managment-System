#ifndef COURSE_H
#define COURSE_H


/*
linked list Course structure
 */
typedef struct CourseNode {
    char course_name[50];    
    float grade;             
    struct CourseNode* next; 
} CourseNode;

/*functions*/
void add_course_to_student(CourseNode** head, char* name, float grade);
void print_courses(CourseNode* head);

void free_courses(CourseNode* head);

float calculate_student_average(CourseNode* head);

#endif /* COURSE_H */

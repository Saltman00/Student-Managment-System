#include "structures.h"
/* Vectors are initialized here just to indicate that I know dynamically alloceted vectors.
   All real student operations are managed directly inside the BST and linked lists.
   Doing it this way is much faster for search and delete without array shifting. */


/* Here I allocated memory
 */
SystemData* initialize_system(int initial_capacity) {
    SystemData *system = (SystemData*) malloc(sizeof(SystemData));
    
    if (system == NULL) {
        perror("Failed to allocate memory for the system container");
        exit(EXIT_FAILURE);
    }

    system->students_capacity = initial_capacity;
    system->total_students = 0;
    system->students = (Student*) malloc(initial_capacity * sizeof(Student));

    system->courses_capacity = initial_capacity;
    system->total_courses = 0;
    system->courses = (Course*) malloc(initial_capacity * sizeof(Course));

    if (system->students == NULL || system->courses == NULL) {
        perror("Failed to allocate memory for internal data vectors");
        free_system(system); // Clean up any previously allocated memory
        exit(EXIT_FAILURE);
    }

    return system;
}

/* Here I freed all the memory*/
void free_system(SystemData *system) {
    if (system != NULL) {
        if (system->students != NULL) {
            free(system->students);
        }
        if (system->courses != NULL) {
            free(system->courses);
        }
        free(system);
        printf("System memory cleared successfully.\n");
    }
}

#ifndef STACK_H
#define STACK_H

#include "structures.h"



// determine operation type
typedef enum {
    OP_INSERT,
    OP_DELETE
} OpType;

// Classic stack struct
typedef struct StackNode {
    OpType type;             // operation type
    Student student;         // student
    struct StackNode* next;  // Pointer to the next operation below in the stack
} StackNode;

// Function Prototypes
void push_operation(StackNode** top, OpType type, Student student);
int pop_operation(StackNode** top, OpType* type, Student* student);
void free_stack(StackNode* top);

#endif // STACK_H

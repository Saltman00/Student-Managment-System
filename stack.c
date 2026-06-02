#include <stdio.h>
#include <stdlib.h>
#include "stack.h"


// PUSH
void push_operation(StackNode** top, OpType type, Student student) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        printf("[Error] Could not allocate memory for undo history!\n");
        return;
    }
    
    newNode->type = type;
    newNode->student = student;
    newNode->next = *top; // Link the new element on top of the old one
    *top = newNode;       // The top is now this new element
}
//pop
int pop_operation(StackNode** top, OpType* type, Student* student) {
    StackNode* temp;
    if (*top == NULL) {
        return 0; // chech the stack is empty or not
    }
    
    temp = *top;
    *type = temp->type;
    *student = temp->student;
    
    *top = (*top)->next; 
    free(temp);          
    return 1;            
}

// free
void free_stack(StackNode* top) {
    StackNode* temp;
    while (top != NULL) {
        temp = top;
        top = top->next;
        free(temp);
    }
}

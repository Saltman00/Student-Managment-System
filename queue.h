#ifndef QUEUE_H
#define QUEUE_H

#include "structures.h"

// gemini helped 

// node for a single admin request
typedef struct RequestNode {
    int student_id;          
    char request_type[50];    
    struct RequestNode* next; 
} RequestNode;

// queue structure
typedef struct {
    RequestNode* front; 
    RequestNode* rear;  
} AdminQueue;

// creates and initializes an empty queue
AdminQueue* init_queue();

// adds a new request to the back (Enqueue)
void enqueue(AdminQueue* q, int id, const char* type);

// processes and removes the request at the front (Dequeue)
void dequeue(AdminQueue* q);

// frees all queue memory upon exit
void free_queue(AdminQueue* q);

#endif /* QUEUE_H */

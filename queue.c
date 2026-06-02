#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"

// gemini helped me write this code

// creates and returns a brand new empty queue
AdminQueue* init_queue() {
    AdminQueue* q = (AdminQueue*)malloc(sizeof(AdminQueue));
    if(q == NULL) {
        printf("[Error] Out of memory for queue!\n");
        return NULL;
    }
    q->front = NULL;
    q->rear = NULL;
    return q;
}

// adds a new request to the back of the line (Enqueue)
void enqueue(AdminQueue* q, int id, const char* type) {
    RequestNode* newNode = (RequestNode*)malloc(sizeof(RequestNode));
    if (newNode == NULL) return;
    
    newNode->student_id = id;
    strncpy(newNode->request_type, type, 49);
    newNode->request_type[49] = '\0'; // safety termination
    newNode->next = NULL;

    // if queue is totally empty, new node is both front and rear
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        return;
    }
    
    // else, hook it up to the end and update the rear pointer
    q->rear->next = newNode;
    q->rear = newNode;
}

// processes and removes the request at the front (Dequeue)
void dequeue(AdminQueue* q) {
    RequestNode* temp;
    
    // can't dequeue from an empty queue
    if (q->front == NULL) {
        printf(">>> Nothing to process, queue is empty.\n");
        return;
    }
    
    // grab the first item in line
    temp = q->front;
    printf(">>> DONE: Student ID: %d | Request: %s\n", temp->student_id, temp->request_type);
    
    // shift the line forward
    q->front = q->front->next; 
    
    // if that was the last element, reset rear to NULL too
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
}

// frees all allocated queue memory
void free_queue(AdminQueue* q) {
    RequestNode* temp;
    if (q == NULL) return;
    
    while (q->front != NULL) {
        temp = q->front;
        q->front = q->front->next;
        free(temp);
    }
    free(q);
}

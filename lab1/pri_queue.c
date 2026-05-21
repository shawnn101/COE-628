#include <stdlib.h>
#include <stdio.h>
#include "pri_queue.h"
/** @file pri_queue.c */
static Node_ptr_t head = NULL;
/**
 * Insert a Node into a priority queue.
 * @param priority
 * @param data
 * @author Shawn Nuguid
 */
void PQ_insert(int priority, char * data) {
    Node_ptr_t n = (Node_ptr_t)malloc(sizeof(Node_t));
    if (n == NULL) return;
    
    n->priority = priority;
    n->data = data;
    n->next = NULL;
    
    //Case 1: Queue Empty or New Node has highest priority
    if (head == NULL || priority > head->priority){
        n->next = head;
        head = n;
        return;   
    }
    
    //Case 2: Insert in middle or end
    Node_ptr_t curr = head;
    while (curr->next != NULL && curr->next->priority >= priority){
        curr = curr->next;   
    }
    
    // Link new node to the list (priority = 3)
    n->next = curr->next;
    curr->next = n;
}
/**
 * Delete and return the node with the highest priority.
 * @return The highest priority Node.
 */
Node_ptr_t PQ_delete() {
    if (head == NULL){
        return NULL;
    }
    Node_ptr_t removed = head;
    head = head->next;
    removed->next = NULL;
    return removed;
}

/**
 * Do NOT modify this function.
 * @return A pointer to the head of the list.  (NULL if list is empty.)
 */
Node_ptr_t PQ_get_head() {
    return head;
}

/**
 * Do NOT modify this function.
 * @return the number of items in the queue
 */
int PQ_get_size() {
    int size = 0;
    Node_ptr_t tmp;
    for(tmp = head; tmp != NULL; tmp = tmp->next, size++)
        ;
    return size;
}



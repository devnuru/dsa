#include <stdio.h>
#include <stdlib.h>

/* A node holds one number and a link to the next node */
struct Node {
    int data;
    struct Node *next;
};

/* head points to the first node. NULL means the list is empty. */
struct Node *head = NULL;

/* 1. Insert at Head: new node becomes the first node */
void insertHead(int value) {
    struct Node *newNode = malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = head;   /* new node points to the old first node */
    head = newNode;         /* head now points to the new node */
}

/* 2. Insert at Tail: new node goes after the last node */
void insertTail(int value) {
    struct Node *newNode = malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;   /* it will be the last node */

    if (head == NULL) {     /* empty list: new node is the first node */
        head = newNode;
        return;
    }

    struct Node *temp = head;
    while (temp->next != NULL) {   /* walk to the last node */
        temp = temp->next;
    }
    temp->next = newNode;          /* link the last node to the new one */
}

/* 3. Delete from Head: remove the first node */
void deleteHead() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node *temp = head;  /* remember the first node */
    head = head->next;         /* move head to the second node */
    free(temp);                /* free the old first node */
}

/* 4. Delete from Tail: remove the last node */
void deleteTail() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    if (head->next == NULL) {  /* only one node */
        free(head);
        head = NULL;
        return;
    }
    struct Node *temp = head;
    while (temp->next->next != NULL) {  /* stop at the second-last node */
        temp = temp->next;
    }
    free(temp->next);          /* free the last node */
    temp->next = NULL;         /* second-last node is now the last */
}

/* 5. Update: change oldValue to newValue */
void update(int oldValue, int newValue) {
    struct Node *temp = head;
    while (temp != NULL) {
        if (temp->data == oldValue) {
            temp->data = newValue;
            printf("Updated %d to %d\n", oldValue, newValue);
            return;
        }
        temp = temp->next;
    }
    printf("%d not found\n", oldValue);
}

/* 6. Search: find a value and show its position */
void search(int key) {
    struct Node *temp = head;
    int position = 1;
    while (temp != NULL) {
        if (temp->data == key) {
            printf("%d found at position %d\n", key, position);
            return;
        }
        temp = temp->next;
        position++;
    }
    printf("%d not found\n", key);
}

/* Show the whole list */
void display() {
    struct Node *temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    insertHead(10);    // 10 
    insertHead(20);    // 20 -> 10
    insertTail(30);    // 20 -> 10 -> 30
    insertTail(40);    // 20 -> 10 -> 30 -> 40
    display();

    deleteHead();      /* removes 20 */
    display();

    deleteTail();      /* removes 40 */
    display();

    update(30, 35);    /* 30 becomes 35 */
    display();

    search(35);        /* found */
    search(99);        /* not found */

    return 0;
}
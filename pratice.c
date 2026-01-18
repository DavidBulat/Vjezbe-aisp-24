#include <stdio.h>
#include <stdlib.h>

typedef struct _node* position;
typedef struct _node {
    int number;
    position next;
    position prev;
} node;

int addToEnd(position head, int number) {
    position newNode, last = head;
    
    // Tražimo zadnji element
    while(last->next != NULL) {
        last = last->next;
    }
    
    // Stvaramo novi element
    newNode = (position)malloc(sizeof(node));
    if(newNode == NULL) {
        printf("Memory allocation failed!\n");
        return -1;
    }
    
    // Povezujemo novi element
    newNode->number = number;
    newNode->next = NULL;
    newNode->prev = last;
    last->next = newNode;
    
    return 0;
}

int findAndMoveToEnd(position head, int target) {
    position current = head->next;
    position last = head;
    
    // Pronalazimo zadnji element
    while(last->next != NULL) {
        last = last->next;
    }
    
    // Tražimo element s vrijednosti target
    while(current != NULL && current->number != target) {
        current = current->next;
    }
    
    // Ako je element pronađen i nije već zadnji
    if(current != NULL && current != last) {
        // Odvajamo element iz trenutne pozicije
        current->prev->next = current->next;
        if(current->next != NULL) {
            current->next->prev = current->prev;
        }
        
        // Premještamo ga na kraj
        current->next = NULL;
        current->prev = last;
        last->next = current;
    }
    
    return 0;
}

int printList(position head) {
    position temp = head->next;
    
    while(temp != NULL) {
        printf("%d ", temp->number);
        temp = temp->next;
    }
    printf("\n");
    return 0;
}

int main() {
    position head;
    
    // Inicijalizacija head čvora
    head = (position)malloc(sizeof(node));
    if(head == NULL) {
        printf("Memory allocation failed!\n");
        return -1;
    }
    head->next = NULL;
    head->prev = NULL;
    
    // Dodajemo elemente
    addToEnd(head, 1);
    addToEnd(head, 4);
    addToEnd(head, 3);
    addToEnd(head, 5);
    addToEnd(head, 2);
    
    printf("Lista prije premjestanja:\n");
    printList(head);
    
    findAndMoveToEnd(head, 4);
    
    printf("Lista nakon premjestanja broja 4 na kraj:\n");
    printList(head);
    
    return 0;
}
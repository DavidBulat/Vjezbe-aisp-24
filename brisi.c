#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct numbers* position;
typedef struct numbers{
    int el;
 
    position next; 
}numbers;


void fillTheList(position head);
void printList(position head);
void brisi (position head, int x);


void fillTheList(position head){
    if(!head) return;

    srand((unsigned)time(NULL));

    position last = head;
    head->next = NULL;

    for(int i = 0; i < 20; i++){
        position newNode = (position)malloc(sizeof(numbers));
        if(!newNode){
            perror("malloc");
            return;
        }
        newNode->el = (rand() % 10) + 1; // 1..10
        newNode->next = NULL;
        last->next = newNode;
        last = newNode;
    }
}

void printList(position head){
    if(!head) return;

    position current = head->next;
    while(current){
        printf("%d ", current->el);
        current = current->next;
    }
    printf("\n");
}

void brisi (position head, int x){ 
 position current= head->next;
 position prev= head; 


 while(current!=NULL){
    if(current->el==x){
        prev->next=current->next;
        position temp=current; 
        current=current->next;
        free(temp);
    }else{
        prev=current;
        current=current->next;
    }
 }


}

int main(){ 

    numbers head;
    head.next = NULL;

    fillTheList(&head);
    printList(&head);

    int x; 
 printf("Unesite broj koji zelite izbrisati: \n");
 scanf("%d",&x);

brisi(&head,x);
printf("izbrisana lista:\n");
printList(&head);

    return 0;
}
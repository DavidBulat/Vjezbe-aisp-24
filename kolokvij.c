#include <stdio.h>
#include <stdlib.h>

typedef struct numbers* position;
typedef struct numbers{
    int el;
    position prev;
    position next; 
}numbers;


void fillTheList(position head);
void prebaci(position head );
void printList(position head);
int insertBefore(position head);
int main(){
position head=(position)malloc(sizeof(numbers));
head->next = NULL;
head->prev = NULL;
fillTheList(head);
printList(head);
insertBefore(head);
printf("Nova lista: \n");
printList(head);


    return 0;
}
void prebaci(position head){ 
        printf("unesi broj od 1 do 6 ");
        int i; 
        scanf("%d",&i);

        position current= head->next; 
        while(current->el!=i){
            current=current->next;
        }
        position temp = current->prev;
        temp->next=current->next;
        current->next->prev=current->prev;
        current->next=head->next; 
        head->next=current;
        current->prev = head;

        
        
}

void fillTheList(position head){
    int i=1; 
    position current = head;

    for (i=1;i<=6;i++){
        position newEle=(position)malloc(sizeof(numbers));
        newEle->el=i; 
        newEle->next = NULL;
        newEle->prev = current;
        current->next = newEle;
        current = newEle;
    }

}void printList(position head){
    position current=head->next;
    printf("lista je:\n");
    while(current!=NULL){
        printf("%d,  ",current->el);
        current=current->next;

    }

}int insertBefore(position head){
    position current=head->next;
    printf("unesite broj od 1 do 6 ispred kojeg zelite umetnuti novi broj\n");
    int target; 
    scanf("%d", &target);

    while(current->el!=target){
        current=current->next;
    }

    position newEle=(position)malloc(sizeof(numbers));
    newEle->el=0;
    newEle->next=current;
    newEle->prev=current->prev;
    current->prev->next=newEle;

    current->prev=newEle;
    
return 0;
}
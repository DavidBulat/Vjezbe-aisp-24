#include <stdio.h>
#include <stdlib.h> 
#include <time.h>
#include <math.h>
#define MIN_VALUE 10
#define MAX_VALUE 20

typedef struct numbers* position;
typedef struct numbers{
    int ele;
    position next;


} numbers;

int generateAndFill(position head);
void printList(position head);
void targetAndDelete(position head);
int main(){
    srand(time(NULL));
    position head= (position)malloc(sizeof(numbers));
    generateAndFill(head);
    printList(head);
    targetAndDelete(head);
    printf("nova lista:\n");
    printList(head);

    return 0; 
}

int generateAndFill(position head){
    position current=head; 

    int i=0; 

    for(i=0;i<20;i++){
        position newEle= (position)malloc(sizeof(numbers));
        if(newEle==NULL){
            printf("alloc failed!!!");
            return -1;
            
        }
        newEle->ele = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        newEle->next=current->next; 
        current->next=newEle; 
        current=current->next;

        



    }


    return 0;
}void printList(position head){
    position current= head->next; 
    while(current!=NULL){
        printf("%d  ",current->ele); 
        current=current->next;       
    }

}void targetAndDelete(position head){
    position current=head->next;
    position prev=head; 
    int target=0;
    printf("enter the number you want to erase from the list: ");
    scanf("%d",&target);
    while(current!=NULL){
        if(current->ele==target){
            prev->next=current->next; 
            position temp=current; 
            current=current->next;
            free(temp);
        } else {
            prev=current;
            current=current->next;
        }
    }


    printf("sva ponavljanja broja %d su izbrisana!",target);

}
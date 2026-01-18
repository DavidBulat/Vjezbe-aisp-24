#include <stdio.h>
#include <stdlib.h>
#include <math.h> 
#include <time.h>
#define MIN_VAL 100
#define MAX_VAL 120


typedef struct numbers* position; 
typedef struct numbers{
    int ele; 
    position next; 
}numbers;

int generateArray(position head);
void printList(position head);
int makeReverseList(position head, position head2);
int main(){
srand(time(NULL));

position head=(position)malloc(sizeof(numbers));
position head2=(position)malloc(sizeof(numbers));
generateArray(head);

printf("og list: \n ");
printList(head);
printf("\nreverse list: "); 
makeReverseList(head,head2);
printList(head2);

    return 0;
}

int generateArray(position head ){
    int arr[20];
    position current = head; // umjesto head->next

    for(int i=0;i<20;i++){
        arr[i]=rand() % (MAX_VAL+ 1 - MIN_VAL) + MIN_VAL;

    }
    for (int j=0; j<20;j++){ 
        position newEle= (position)malloc(sizeof(numbers));
        if (newEle==NULL ){
            printf("alloc failed !!!");
            return -1;
        }
        newEle->ele=arr[j];
        current->next=newEle;
        newEle->next=NULL;
        current=current->next;      


    }
    return 0;
}void printList(position head){
    position current= head->next; 
    while(current!=NULL){
        printf("%d  ",current->ele); 
        current=current->next;       
    }

}int makeReverseList(position head, position head2){
    
    position current=head->next; 
    position current2=head2; 

    while(current!=NULL){
        position newELE=(position)malloc(sizeof(numbers));
        if(newELE==NULL){
            return -1;
        }
        newELE->ele=current->ele;
        newELE->next=current2->next;
        current2->next=newELE;
        current=current->next;
    }
    return 0; 


}
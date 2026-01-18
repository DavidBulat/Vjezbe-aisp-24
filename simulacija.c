#include  <stdio.h>
#include <string.h>
#include <math.h> 
#include <stdlib.h> 
#include <time.h>
#define ID_MIN 10
#define ID_MAX 20
//napisati program koji generira 20 slučajnih brojeva u opsegu od 10-20 i sprema ih u vezanu listu,
//po redoslijedu generiranja, a ne sortirano.

//a) Korisnik unosi jedan broj i potrebno je iz vezane liste izbrisati sva pojavljivanja tog broja i
//ispisati vezanu listu.

//b) Potrebno je izbrisati sve duple vrijednosti i ispisati vezanu listu.


typedef struct number* position;
typedef struct number{
    int num;
    position next;
}number; 

void removeDuplicate(position head);
void findAndDelete(position head); 
void printList(position head);
int generateRand();
void fillData(position head);
int main(){
position head= (position)malloc(sizeof(number));
srand(time(NULL));


fillData(head);
printList(head);
removeDuplicate(head);
printf("lista bez duplikata: \n");
printList(head);





    return 0; 
}



int generateRand(){
   int num = (rand() % (ID_MAX - ID_MIN + 1)) + ID_MIN;


   return num; 

 
}
void fillData(position head){
    position p=head;
   int i=0;
   
   for (i=0;i<20;i++){
      position newEle=(position)malloc(sizeof(number));
       newEle->num = generateRand();
      
      p->next=newEle;
      p =newEle;
    



   }

}void printList(position head){
    position p=head->next;
    while(p!=NULL){
        printf("%d \n",p->num);
        p=p->next;

    }
}void findAndDelete(position head){
    printf("unesite broj koji zelite izbrisati sa liste:\n ");
    int target=0;
    scanf("%d",&target);
    position p=head->next;
    position prev=head;
    while(p!=NULL){
        if(p->num==target){
            prev->next=p->next; 
            position temp=p; 
            p=p->next; 
            free(temp);
            
            
        }else{
            prev=p;
            p=p->next;
            
        }
    }

    

}void removeDuplicate(position head){
    position p=head->next;
    
    
    int value=p->num; 
    while(p!=NULL){
        position prev=p ;
        position aft=p->next;
            while(aft!=NULL){
                if(p->num==aft->num){
                    prev->next=aft->next;
                    aft=aft->next;
                    position temp= aft;
                    free(temp);
                    prev=prev->next;
            
            }else{
                prev= aft;
                aft=aft->next;
        }
        

    }
    p=p->next;
    
    
}

}
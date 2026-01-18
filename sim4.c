#include <stdio.h> 
#include <stdlib.h>
#include <math.h> 
#include <string.h>
#define MAX_LEN 32



typedef struct membership* position; 
typedef struct membership{
    char name[MAX_LEN];
    char lastName[MAX_LEN];
    int month;
    int year;
    position next;
}membership;

int readData(position head);
void printData(position head);

int main(){
position head=(position)malloc(sizeof(membership));


    readData(head);
    printData(head);




    return 0;



}int readData(position head){
    FILE *fp; 
    
    fp=fopen("membership.txt","r");
    if (fp==NULL){
        printf("error while opening the file!!");

        return -1; 
    }
    char tempName[MAX_LEN]; 
    char tempLastName[MAX_LEN];
    int tempMonth; 
    int tempYear;

    while (!feof(fp)){
        position p=head->next;
        position prev=head;
        fscanf(fp,"%s %s %d %d",tempName,tempLastName,&tempMonth,&tempYear);
        position NewPerson= (position)malloc(sizeof(membership));

        strcpy(NewPerson->name,tempName);
        strcpy(NewPerson->lastName,tempLastName);
        NewPerson->month= tempMonth;
        NewPerson->year= tempYear;
        NewPerson->next=NULL;


        while(p!=NULL){
   
            if(p->year>NewPerson->year||(p->year==NewPerson->year&&p->month>NewPerson->month)){
                prev=p;
                p=p->next;
                
            }else{
                break;
                
            }
        }
        prev->next=NewPerson; 
         NewPerson->next=p;

    }
    fclose(fp);
    printf("file closed sucsesfully");

}void printData(position head){
    position p=head->next;
    while (p!=NULL){
        printf("%s %s %d.%d\n",p->name,p->lastName,p->month,p->year);
        p=p->next;
    }
}
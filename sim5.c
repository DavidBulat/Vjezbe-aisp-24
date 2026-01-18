#include <stdio.h> 
#include <stdlib.h>
#include <math.h> 
#include <string.h>
#define MAX_LEN 32

typedef struct person* position;
typedef struct person{

    char name[MAX_LEN]; 
    char lastName[MAX_LEN];
    int day;
    int month;
    int year;
    position next; 
}person;



void printData(position head);
int readData(position head);
int main(){
position head=(position)malloc(sizeof(person));
readData(head);

printData(head);

    return 0;
}

int readData(position head){
 FILE *fp; 
    
    fp=fopen("osobee.txt","r");
    if (fp==NULL){
        printf("error while opening the file!!");

        return -1; 
    }
    char tempName[MAX_LEN]; 
    char tempLastName[MAX_LEN];
    int tempMonth; 
    int tempYear;
    int tempday;

    while (!feof(fp)){
        position p=head->next;
        position prev=head;
        fscanf(fp,"%s %s %d.%d.%d",tempName,tempLastName,&tempday,&tempMonth,&tempYear);
        position NewPerson= (position)malloc(sizeof(person));

        strcpy(NewPerson->name,tempName);
        strcpy(NewPerson->lastName,tempLastName);
        NewPerson->month= tempMonth;
        NewPerson->year= tempYear;
        NewPerson->day=tempday;
        NewPerson->next=NULL;



        while(p!=NULL){
            if(p->year<NewPerson->year||(p->year==NewPerson->year&&p->month<NewPerson->month)||(p->year==NewPerson->year&&p->month==NewPerson->month&& p->day<NewPerson->day)){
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

}void printData(position head){
    position p=head->next;
    while (p!=NULL){
        printf("%s %s %d.%d,%d\n",p->name,p->lastName,p->day,p->month,p->year);
        p=p->next;
    }
}
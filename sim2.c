#include  <stdio.h>
#include <string.h>
#include <math.h> 
#include <stdlib.h> 
#include <time.h>
#define GRADE_MIN 1
#define GRADE_MAX 5
#define MAX_LEN 20


typedef struct student* position;
typedef struct student{
    char name[MAX_LEN]; 
    char lastName[MAX_LEN];
    int grade; 
    position next;
}student; 
int passCounter(position head);
void generateGrade(position head);
void printList(position head);
int readFile(position head);
int gradeCount(position head);

int main(){
    srand(time(NULL));
    position head=(position) malloc (sizeof(student));
    readFile(head);
    generateGrade(head);

    printList(head);

    int counter=passCounter(head);
    printf("%d ljudi je proslo ispit",counter);
    int grademax=gradeCount(head);
    printf("The most common grade is %d",grademax);
    

    return 0;
}

int readFile(position head){
    FILE* fp; 
    fp=fopen("studenti.txt","r");
    if(fp==NULL){
        printf("ERROR with opening a file!!!");
        return -1;
    }
    
    position current = head;
    position newEle;
    char tempName[20]="";
    char tempLastName[20]="";
    
    while(!feof(fp)){
        position newEle=(position)malloc(sizeof(student));
        if(newEle==NULL){
            printf("ERROR while alocating memory");
            return -1; 
        }
        fscanf(fp,"%s %s",tempName, tempLastName);

        strcpy(newEle->name,tempName);
        strcpy(newEle->lastName,tempLastName);

        newEle->next=head->next;
        head->next=newEle;


    }
    printf("File succsesfully read!");
    
   
    fclose(fp);
    return 0;
}

void printList(position head){
    position p=head->next;
    
    while(p!=NULL){
        printf("%s %s %d \n",p->name,p->lastName,p->grade);
        p=p->next;
    }
}
void generateGrade(position head){
 position p= head->next;
 while (p!=NULL){
    p->grade=rand() % (GRADE_MAX - GRADE_MIN +1) +GRADE_MIN;
    p=p->next;
 }

}int passCounter(position head){
    position p=head->next; 
    int counter=0; 
    while(p!=NULL){
        if(p->grade>1){
            counter++;
        }
        p=p->next;
    }
    return counter;
}
int gradeCount(position head) {
    position p = head->next;
    int count1 = 0, count2 = 0, count3 = 0, count4 = 0, count5 = 0;
    
    
    while(p != NULL) {
        switch(p->grade) {
            case 1: 
                count1++;
                break;  
            case 2:
                count2++;
                break;
            case 3:
                count3++;
                break;
            case 4:
                count4++;
                break;
            case 5:
                count5++;
                break;
        }
        p = p->next;  
    }
    
    // Find the largest count
    int max = count1;
    int maxGrade = 1;
    
    if (count2 > max) {
        max = count2;
        maxGrade = 2;
    }
    if (count3 > max) {
        max = count3;
        maxGrade = 3;
    }
    if (count4 > max) {
        max = count4;
        maxGrade = 4;
    }
    if (count5 > max) {
        max = count5;
        maxGrade = 5;
    }
    
    return maxGrade;  // Returns the grade that appears most frequently
}
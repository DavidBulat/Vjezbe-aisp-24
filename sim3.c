#include <stdio.h> 
#include <stdlib.h>
#include <math.h> 
#include <string.h> 
#define MAX_LEN 32 
#define MAX_ID 300 
#define MIN_ID 100



typedef struct student* position;
typedef struct student{
    char name[MAX_LEN];
    char lastName[MAX_LEN];
    int grade1;
    int grade2;
    int grade3; 
    int id; 
    position next; 
}student;

int readStudentData(position head);
int printData(position head);
int readGradeData(position head);
int readGrade2Data(position head);
int readGrade3Data(position head);
int searchAndDelete(position head);
int calcPassAmount(position head);
int deleteFailed(position head,position head2);
int main(){
    position head=(position)malloc(sizeof(student));
    position head2=(position)malloc(sizeof(student));
    readStudentData(head);
    readGradeData(head);
    readGrade2Data(head);
    readGrade3Data(head);
    deleteFailed(head,head2);
    printf("osobe koje su prošle sva 3 kolokvija: \n");
    printData(head2);
    printf("\n\n osobe koje su pale barem 1 kolokvij: \n");
    printData(head);
    

    
    return 0; 
}

int readStudentData(position head){
    position p=head; 
    FILE * fp; 
    char tempName[MAX_LEN];
    char tempLastName[MAX_LEN];
    int tempId=0;
    fp=fopen("studenti2.txt","r"); 
    if(fp==NULL){
        ("ERROR WHILE OPENING THE FILE !!!");
        return -1; 
    }
    while(!feof(fp)){ 
        position newEle= (position)malloc(sizeof(student)); 
        if(newEle==NULL){
            printf("ERROR while allocating memory! ");
            return -1 ;
        }
        fscanf(fp,"%s %s %d",tempName,tempLastName,&tempId);
        strcpy(newEle->name,tempName);
        strcpy(newEle->lastName,tempLastName);
        newEle->id= tempId;


        newEle->next=head->next;
        head->next=newEle; 
        
        
        
    
    }
     fclose(fp); 
    printf("file closed sucsessfully! ");


}int printData(position head){ 
    position p= head->next; 
    
    while(p!=NULL){
        printf("ime: %s %s id: %d ocjene: %d %d %d\n",p->name,p->lastName,p->id,p->grade1,p->grade2,p->grade3);
        p=p->next;
    }
}int readGradeData(position head){
    
    FILE*fp=fopen("predmet1.txt","r") ;

    if(fp==NULL){
        printf("Error while opening a file !!!");
        return -1;
    }    


    int tempId=0;
    int tempgrade=0;

    while(!feof(fp)){
        fscanf(fp,"%d %d",&tempId,&tempgrade);
         position p=head->next;
        while(p!=NULL){
           if(tempId==p->id){
            p->grade1=tempgrade;

           } 
           p=p->next;
           
        }


        
    }
    fclose(fp);

    
}int readGrade3Data(position head){
    
    FILE*fp=fopen("predmet3.txt","r") ;

    if(fp==NULL){
        printf("Error while opening a file !!!");
        return -1;
    }    


    int tempId=0;
    int tempgrade=0;

    while(!feof(fp)){
        fscanf(fp,"%d %d",&tempId,&tempgrade);
         position p=head->next;
        while(p!=NULL){
           if(tempId==p->id){
            p->grade3=tempgrade;

           } 
           p=p->next;
           
        }


        
    }
    fclose(fp);

    
}int readGrade2Data(position head){
    
    FILE*fp=fopen("predmet2.txt","r") ;

    if(fp==NULL){
        printf("Error while opening a file !!!");
        return -1;
    }    


    int tempId=0;
    int tempgrade=0;

    while(!feof(fp)){
        fscanf(fp,"%d %d",&tempId,&tempgrade);
         position p=head->next;
        while(p!=NULL){
           if(tempId==p->id){
            p->grade2=tempgrade;

           } 
           p=p->next;
           
        }


        
    }
    fclose(fp);

    
}

int calcPassAmount(position head){
    position p=head->next;
    printf("popis studenata koji su polozili sva 3 predmeta: \n");
    while(p!=NULL){
        if(p->grade1>1 && p->grade2>1 && p->grade3>1){
            printf("%s %s\n ",p->name,p->lastName);

        }
        p=p->next;
    }
}int searchAndDelete(position head){
    char tempname[MAX_LEN];
     position p=head->next; 
     position prev=head;
     printf("unesite ime koje zelite izbrisati sa liste: \n");
     scanf("%s",tempname ); 
     while(p!=NULL){
        if(strcmp(p->name,tempname)==0){
            position temp=p; 
            prev->next=p->next;
            p=p->next; 
            free(temp);
        }else{
            prev=p;
            p=p->next;
        }
     }
    printf("lista bez studenata imena: %s\n", tempname);
     printData(head);
}int deleteFailed(position head,position head2){ 
    position p=head->next;
    
    position prev=head;

    float average=(p->grade1+ p->grade2,p->grade2+p->grade3)/3.0;
    
    while(p!=NULL){
         if(p->grade1>1 && p->grade2>1 && p->grade3>1){

            
            
        position p2=p; 
        prev->next=p->next;
        p2->next=head2->next;
        head2->next=p2;
        p=prev->next;

    }else{
        prev=p; 
        p=p->next;
        
        
        
    }
    



}}

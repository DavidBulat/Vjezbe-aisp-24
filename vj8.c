#include  <stdio.h>
#include <string.h>
#include <math.h> 
#include <stdlib.h> 
#include <time.h>
#define MAX_LEN 20
#define ID_MIN 100
#define ID_MAX 300


typedef struct person* position;
typedef struct person{
    char firstName[MAX_LEN];
    char lastName[MAX_LEN];
    int id;
    position next; 
    

}person; 

void deleteTheRest(position head);
int moveToTop(position head, int tempid);
void deleteLowerThen(position head);
int uniqueCheck(position head, int tempid);
void printData(position head);
void GenerateId(position head);
int readData(position);
int pushAndSort(position ,char* firstName, char* lastName); 

int main(){
    srand(time(NULL));
    position head= (position)malloc (sizeof(person));
    readData(head);
    GenerateId(head);
    printData(head);
    deleteLowerThen(head);
    printData(head);


    return 0;
}


int readData(position head){ 
    FILE *fp =NULL; 
    char firstName[MAX_LEN] = ""; 
	char lastName[MAX_LEN] = "";
    int result=0;
    fp=fopen("osobe.txt","r"); 
    while (!feof(fp)) {   
		fscanf(fp, " %s %s", firstName, lastName);
        result=pushAndSort(head,firstName,lastName);  //kao rezultat pozivan funkciju push and sort tako da se ne gomila previse koda u jednoj funkciji 
        if (result !=0){
            fclose(fp);
            return result; 

        }
        
        
}
fclose(fp);
return 0;
}


int pushAndSort(position p ,char* firstName, char* lastName){ 
    while(p->next!=NULL){ // petlja vrti do kraja liste 
        int lnCmp=strcmp(lastName,p->next->lastName); // varijabla lnCmp koja nan je strcmp prezimena kojeg ubacujemo i p->nexta
        if (lnCmp<0){
            break;  // ako je manje od nula znaci da tu treba ubaciti (iduce prezime je "vece od ovoga kojeg ocemo ubacit")
        }else if(lnCmp==0 ){
            if (strcmp(firstName,p->next->firstName)<0){
                break;
            }

        }
        p=p->next; 

    }
    position newPerson = (position)malloc(sizeof(person)); //alociramo taj novi element
    strcpy(newPerson->firstName,firstName); // dodijeljujemo mu zadanu vrijednost
    strcpy(newPerson->lastName,lastName);
    newPerson->id=-1;   //id inicijaliziramo na -1 (opcionalno)
    newPerson->next=p->next;  //umecemo element izmedu p i p-> next, novi element vezemo na p->next
    p->next=newPerson;  //p vezemo na novi element

    return 0;

}

int uniqueCheck(position head, int tempid){
    position p = head->next; 

    while(p != NULL){ 
        if(tempid == p->id){
            return 0;  // ID is not unique (found a match)
        }
        p = p->next;
    }
    return 1;  // ID is unique (no matches found)
}

void GenerateId(position head){
    position p = head->next; 
    
    while(p != NULL){
        int tempid;
        do {
            tempid = (rand() % (ID_MAX - ID_MIN + 1)) + ID_MIN;
        } while(uniqueCheck(head, tempid)==0);  // Keep generating until we get a unique ID
        
        p->id = tempid;
        p = p->next;
    }
}

void printData(position head){
    position p= head->next;   
    if(head->next==NULL){
        printf("empty list\n");
    }
    while(p!=NULL){
         printf("%s %s %d \n",p->lastName,p->firstName,p->id);
         p=p->next; 
    }
}
//ocjena 3 
void deleteLowerThen(position head){
    int tempid=0;

    printf("unesite id osobe\n");
    scanf("%d",&tempid); 
    position p= head->next; 
    position prev= head;
  
    while(p!=NULL){
        if (tempid>p->id){ //ako je uneseni id veci od id-a elementa na kojem se pokazivac nalazi brisemo
            prev->next=p->next;
            position temp=p ;            
            p=p->next; 
            free(temp); 

            
        }else{
            prev=p;
            p=p->next;
        }
    }

    moveToTop(head,tempid);
    printf("lista sa tim prezimenom pomaknutim na vrh\n");
    printData(head);
    deleteTheRest(head);

    
    
    
}

    //ocjena 5
int moveToTop(position head, int tempid){
     position p=head->next; 
     position prev=head; 
     while(1){
    if(p->id==tempid){
        prev->next=p->next; 
        p->next=head->next;
        head->next=p;
        return 0; 

    }else{
        prev=p;
        p=p->next;
    
        
    }
     }
    

    //ocjena 4
}void deleteTheRest(position head) {
    position p, temp;
    
    while(head->next != NULL) {
        // trazimo najveci id u ostatku liste
        int maxId = -1;
        position maxNode = NULL;
        position prevMax = NULL;
        
        p = head->next;
        position prev = head;
        
        while(p != NULL) {
            if(p->id > maxId) {
                maxId = p->id;
                maxNode = p;
                prevMax = prev;
            }
            prev = p;
            p = p->next;
        }
        
        // Printamo i brisemo
        printf("deleting: %s %s %d\n", maxNode->lastName, maxNode->firstName, maxNode->id);
        prevMax->next = maxNode->next;
        free(maxNode);
    }
}
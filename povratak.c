#include <stdio.h> 
#include <stdlib.h>
#include <string.h>

typedef struct person* position;
typedef struct person{
    char name[20];
    char surname[20];
    int age; 
    position next; 
}person;


position createPerson();
int pushToFront(position head);
int pushToBack(position head);
void printList(position head);
int findBySurname(position head); 
int deletePerson(position head);
int addAfterName(position head);
int addBeforeName(position head);
int main(){
position head=(position)malloc(sizeof(person));
 if(head==NULL){
    printf("memory allocation failed");
    return 1;
 }
 int choice;
 while(choice!=0){
    printf("Pick 1 out of 7 options\n 1) Adding a person to the front\n 2) Adding a person to the back\n 3) Finding a person by surname\n 4) printing the list\n 5) Delete a person by surname\n 6) Add person after surname\n 7) Add person before surname\n 0) Exit\n");
    scanf("%d", &choice);

  switch(choice){
    case 1:
        pushToFront(head);
        break;
  
    case 2:
    pushToBack(head);
    break;

    case 3:
    findBySurname(head);
    break;

    case 4:
    printList(head);
    break;

    case 5:
    deletePerson(head);
    break;

    case 6:
    addAfterName(head);
    break;

    case 7:
    addBeforeName(head);
    break;
} 



    
}
return 0;
}



position createPerson(){ 
    position newPerson= (position)malloc(sizeof(person)); 
    if(newPerson==NULL){
        printf("allocation failed\n");
        return NULL;
    }



    printf("Name:\n");
    scanf("%s",newPerson->name);
    printf("Surname:\n");
    scanf("%s",newPerson->surname);
    printf("age:\n");
    scanf("%d",&newPerson->age);

    return newPerson; 
}


int pushToFront(position head){ 
    position newPerson=createPerson();
    if (newPerson==NULL){
    printf("memory allocation failed");
    
   }
    
    newPerson->next=head->next; 
    head->next= newPerson;
return 0;
}
int pushToBack(position head){
    position newPerson= createPerson();
    if (newPerson==NULL){
    printf("memory allocation failed");
    
   }

   position temp=head->next; 

   while(temp->next!=NULL){
   temp=temp->next;
   
   }

   temp->next=newPerson;
   newPerson->next=NULL;

    return 0;

}

void printList(position head){
    position p=head->next;

    while(p!=NULL){
        printf("Ime: %s\n prezime; %s dob: %d\n",p->name,p->surname,p->age); 
        p=p->next;
    }
}
int findBySurname(position head){ 
    position current= head->next;
    char prezime[30]; 
    printf("Unesite prezime koje zelite pronaci: \n");
    scanf("%s",prezime);

    while(current!=NULL){
        if (strcmp(current->surname,prezime)==0){
        printf("osoba pronadena!\n");
        printf("ime: %s\n",current->name);
        printf("Prezime: %s\n",current->surname);
        printf("Dob: %d", current->age);
        return 0;
        }
    else{
        current=current->next;
    }
   printf("Osoba nije pronadena!!!");
   return 0;
}
}int deletePerson(position head){
  position current=head->next;
  char sname[20];
  position temp=head;
printf("Enter surname you are looking for: ");
scanf("%s",sname);
  while(current!=NULL){
     if (strcmp(current->surname,sname)==0){
        temp->next=current->next;
        free(current);
        printf("osoba izbrisana\n");
        return 0;
     }
    temp=current;
    current=current->next;
}
printf("Prezime nije pronadeno\n");
return 1;


}int addAfterName(position head){
    position newPerson=createPerson(); 
    position current = head->next; 
    char prezime[20];

     printf("Unesite prezime koje zelite pronaci: \n");
    scanf("%s",prezime);

    while(current!=NULL){
        if (strcmp(current->surname,prezime)==0){
            newPerson->next=current->next;
            current->next=newPerson;
            printf("Osoba uspjesno dodana iza prezimena %s\n",current->surname);
            return 0; 


        }else{
            current=current->next; 
        }}

        printf("prezime nije pronadeno!!\n");
        free(newPerson);
        return -1; 
}int addBeforeName(position head){

  position newPerson=createPerson(); 
  position temp=head;
    position current = head->next; 
    char prezime[20];

     printf("Unesite prezime koje zelite pronaci: \n");
    scanf("%s",prezime);

    while(current!=NULL){
        if (strcmp(current->surname,prezime)==0){
            temp->next=newPerson; 
            newPerson->next=current;

            printf("Osoba uspjesno dodana prij prezimena %s",current->surname);
            return 0; 


        }else{
            current=current->next; 
            temp=temp->next;
        }}

        
        free(newPerson);
        return -1; 
}



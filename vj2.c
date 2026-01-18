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
int findBySurname(position head);
void freeMemory(position head);
int printList(position head);
int deletePerson(position head);

int main(){
 int choice;
 position head=(position)malloc(sizeof(person));
 if(head==NULL){
    printf("memory allocation failed");
    return 1;
 }
  while(choice!=0){
    printf("Pick 1 out of 4 options\n 1) Adding a person to the front\n 2) Adding a person to the back\n 3) Finding a person by surname\n 4) printing the list\n 0) Exit\n");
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
} 

   
}
freeMemory(head);
return 0;
}

position createPerson(){
   position newPerson=(position)malloc(sizeof(person));
    if(newPerson==NULL){
        printf("memory allocation failed");
        return 1;
   }

    printf("enter name: ");
    scanf("%s", newPerson->name);   
    printf("enter surname: ");
    scanf("%s", newPerson->surname);
    printf("enter age: ");
    scanf("%d", &newPerson->age);
    newPerson->next=NULL;
    
    return newPerson;


}

int pushToFront(position head){
   position newPerson=createPerson();
   if (newPerson==NULL){
    printf("memory allocation failed");
    
   }

   newPerson->next=head->next; 
   head->next=newPerson;
   return 0; 
   
}

int pushToBack(position head){
    position newPerson=createPerson();
   if (newPerson==NULL){
    printf("memory allocation failed");
    
   }
    
    position temp=head;

    while(temp->next != NULL){
        temp=temp->next;
    }
    temp->next=newPerson;
    newPerson->next=NULL; 
    return 0; 


   
}

int findBySurname(position head){
  position current=head;
  char sname[20];

printf("Enter surname you are looking for: ");
scanf("%s",sname);
  while(current!=NULL){
    if (strcmp(current->surname,sname)==0){
        printf("person found\n");
        printf("name: %s\n", current->name);
        printf("surname: %s\n", current->surname);
        printf("age: %d\n", current->age);
        return 0;
    }else{
         current=current->next;
        
    }
  }
  printf("person not found\n");
  return 1;
}

void freeMemory(position head){
    
    while(head->next!=NULL){
        position temp=head->next;
        head->next=temp->next;
        free(temp);
    }
}

int printList(position head){
    position temp=head;
    while(temp!=NULL){
        printf("%s %s %d\n", temp->name, temp->surname, temp->age);
        temp=temp->next;
    }
    return 0;
}

int deletePerson(position head){
  position current=head;
  char sname[20];
  position temp=NULL;
printf("Enter surname you are looking for: ");
scanf("%s",sname);
  while(current!=NULL){
     if (strcmp(current->surname,sname)==0){
        temp->next=current->next;
        free(current);
        printf("osoba izbrisana");
        return 0;
     }
    temp=current;
    current=current->next;
}
printf("Prezime nije pronadeno");
return 1;


}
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



int main(){
position createPerson();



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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Person* Position;

typedef struct Person {
    char name[20];
    char surname[20];
    int BirthYear;
    Position next;
} Person;

Position CreatePerson() {
    Position newPerson = malloc(sizeof(Person));
    if (newPerson == NULL) {
        printf("Dinamička alokacija neuspjela!\n");
        return NULL;
    }
    printf("Unesite ime, prezime i godinu rođenja: ");
    if (scanf(" %s %s %d", newPerson->name, newPerson->surname, &newPerson->BirthYear) != 3) {
        printf("Format unosa pogrešan.\n");
        free(newPerson);
        return NULL;
    }
    newPerson->next = NULL;
    return newPerson;
}

int insertToFront(Position head) {
    Position newPerson = CreatePerson();
    if (newPerson == NULL) {
        printf("Greška prilikom dodavanja na početak.\n");
        return 1;
    }
    newPerson->next = head->next;
    head->next = newPerson;
    return 0;
}

void printAll(Position head) {
    while (head->next != NULL) {
        printf("\n%s %s %d", head->next->name, head->next->surname, head->next->BirthYear);
        head = head->next;
    }
}

int insertToEnd(Position head) {
    Position current = head;
    while (current->next != NULL) {
        current = current->next;
    }

    Position newPerson = CreatePerson();
    if (newPerson == NULL) {
        printf("Greška prilikom dodavanja na kraj.\n");
        return 1;
    }

    current->next = newPerson;
    return 0;
}

int findsurname(Position head){
    Position current = head; 
    char c[20]; 
    printf("Unesite prezime koje želite naći\n");
    scanf("%s", c);
    while (current != NULL){
        if(strcmp(current->surname, c) == 0){ 
            printf("Tražena osoba je:\n %s %s %d", current->name, current->surname, current->BirthYear);
            return 0;
        } else {
            current = current->next;
        }
    }
    printf("Prezime nije na listi\n"); 
    return 1; 
}

int deletePerson(Position head){
    Position current = head; 
    Position temp = NULL; 
    char c[20]; 
    printf("Unesite prezime koje želite izbrisati iz liste: ");
    scanf("%s", c); 
    while (current != NULL){ 
        if(strcmp(current->surname, c) == 0){
            temp->next = current->next; 
            free(current);
            printf("Osoba je izbrisana\n"); 
            return 0; 
        }
        temp = current; 
        current = current->next;
    }
    printf("Prezime nije pronađeno!\n");
    return 1; 
}

int addAfterName(Position head) {
    char lastname[20];
    printf("Unesite prezime iza kojeg želite dodati osobu: ");
    scanf("%s", lastname);

    Position current = head;

    while (current != NULL) {
        if (strcmp(lastname, current->surname) == 0) {
            Position newPerson = CreatePerson();
            if (newPerson == NULL) {
                printf("Greška prilikom dodavanja osobe!\n");
                return 1;
            }

            newPerson->next = current->next;
            current->next = newPerson;
            printf("Uspješno dodana nova osoba!\n");
            return 0;
        }

        current = current->next;
    }

    printf("Osoba sa tim prezimenom nije pronađena.\n");
    return 1;
}

int addBeforeName(Position head){
    Position current = head;
    char lastname[20];
    printf("Unesite prezime ispred kojeg želite dodati osobu: ");
    scanf("%s", lastname);

    while (head->next != NULL){
        if(strcmp(lastname, current->next->surname) == 0){
            Position newPerson = CreatePerson(); 
            if (newPerson == NULL) {
                printf("Greška prilikom dodavanja osobe!\n");
                return 1;
            }
            newPerson->next = current->next;
            current->next = newPerson;
            return 0; 
        }
        current = current->next;
    }
    printf("Osoba sa tim prezimenom nije pronađena.\n");
    return 1;
}

int readFromFile(Position head) {
    char filename[20];
    printf("Unesite ime datoteke koje želite pročitati: ");
    scanf("%s", filename);
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Otvaranje datoteke nije uspjelo.\n");
        return 2;
    }

    char name[20], surname[20];
    int BirthYear;

    while (fscanf(fp, "%s %s %d", name, surname, &BirthYear) == 3) {
        Position newPerson = malloc(sizeof(Person));
        if (newPerson == NULL) {
            printf("Alokacija memorije nije uspjela.\n");
            fclose(fp);
            return 1;
        }

        strcpy(newPerson->name, name);
        strcpy(newPerson->surname, surname);
        newPerson->BirthYear = BirthYear;

        newPerson->next = head->next;
        head->next = newPerson;
    }

    printf("Datoteka uspješno pročitana.\n");
    fclose(fp);
    return 0;
}

int writeToFile(Position head){
  char filename[20];
  printf("Unesite ime datoteke u koju želite upisati listu: ");
  scanf("%s", filename);
  FILE* fp = fopen(filename, "w");
  if(fp == NULL){ 
    printf("Greška pri otvaranju datoteke! ");
    return 1;
  }
   Position current = head->next; 
   while(current != NULL){
    fprintf(fp, "%s %s %d\n", current->name, current->surname, current->BirthYear);
    current = current->next;
   }
   fclose(fp);
   printf("Lista zapisana u datoteku!\n");
   return 0;
}

void sortList(Position head) {
    int swapped;
    Position current;
    Position last = NULL;

    if (head->next == NULL) {
        printf("Lista je prazna.\n");
        return;
    }

    do {
        swapped = 0;
        current = head->next;

        while (current->next != last) {
            if (strcmp(current->surname, current->next->surname) > 0) {
                // Zamjena članova ako su u krivom redoslijedu
                Position temp = current->next;
                current->next = temp->next;
                temp->next = current;
                head->next = temp;
                swapped = 1;
            }

            current = current->next;
        }
        last = current;
    } while (swapped);
}

int DeleteList(Position head){
     while (head->next != NULL) {
        Position temp = head->next;
        head->next = temp->next;
        free(temp);
    }

    free(head);
    printf("Lista izbrisana.\n"); 
    return 0;
}

int main() {

    int choice = 1;
    Position head = malloc(sizeof(Person));
    if (head == NULL) {
        printf("Alokacija memorije nije uspjela.\n");
        return 1;
    }

    while (choice != 0) {
        printf("\nUnesite broj za opciju koju želite:\n 1: Dodaj na početak\n 2: Dodaj na kraj\n 3: Ispiši listu\n 4: Pronađi osobu po prezimenu \n 5: Izbrisi osobu \n 6: Dodaj osobu nakon osobe\n 7: Dodaj osobu prije osobe\n 8: Citanje liste iz datoteke\n 9: Pisanje liste u datoteku \n 10: Sortiranje liste \n 11: Izbrisi listu\n 0: Prekini program\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (insertToFront(head) != 0) {
                    printf("Greška prilikom dodavanja na početak.\n");
                    DeleteList(head);
                    return 1;
                }
                break;

            case 3:
                printAll(head);
                break;

            case 2:
                if (insertToEnd(head) != 0) {
                    printf("Greška prilikom dodavanja na kraj.\n");
                    DeleteList(head);
                    return 1;
                }
                break;

            case 4:
                if (findsurname(head) != 0) {
                    printf("Greška prilikom pretrage po prezimenu.\n");
                }
                break;

            case 5:
                if (deletePerson(head) != 0) {
                    printf("Greška prilikom brisanja osobe.\n");
                    DeleteList(head);
                    return 1;
                }
                break;

            case 6:
                if (addAfterName(head) != 0) {
                    printf("Greška prilikom dodavanja osobe nakon osobe.\n");
                    DeleteList(head);
                    return 1;
                }
                break;

            case 7:
                if (addBeforeName(head) != 0) {
                    printf("Greška prilikom dodavanja osobe prije osobe.\n");
                    DeleteList(head);
                    return 1;
                }
                break;

            case 8:
                if (readFromFile(head) != 0) {
                    printf("Greška prilikom čitanja iz datoteke.\n");
                    DeleteList(head);
                    return 1;
                }
                break;

            case 9:
                if (writeToFile(head) != 0) {
                    printf("Greška prilikom pisanja u datoteku.\n");
                    DeleteList(head);
                    return 1;
                }
                break;

            case 10:
                sortList(head);
                printf("Sortirana lista:\n");
                printAll(head);
                break;

            case 11:
                if (DeleteList(head) != 0) {
                    printf("Greška prilikom brisanja liste.\n");
                    return 1;
                }
                break;

            case 0:
                break;

            default:
                printf("Krivi unos. Ponovite!\n");
                continue;
        }
    }

    return 0;
}








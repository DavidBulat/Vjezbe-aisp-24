#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct page* position;
typedef struct page {
    char url[100];
    position prev;
    position next;
} page;

typedef struct browser {
    position current;
    position head;
    position tail;
} browser;

// Funkcije za inicijalizaciju
browser* createBrowser();
void addPage(browser* b, char* url);
void goBack(browser* b);
void goForward(browser* b);
void printCurrentPage(browser* b);
void printHistory(browser* b);
void freeBrowser(browser* b);

int main() {
    browser* b = createBrowser();
    int choice;
    char url[100];
    
    printf("=== Browser History Simulator ===\n");
    printf("1. Dodaj novu stranicu\n");
    printf("2. Idi nazad\n");
    printf("3. Idi naprijed\n");
    printf("4. Prikaži trenutnu stranicu\n");
    printf("5. Prikaži cijelu historiju\n");
    printf("0. Izlaz\n");
    
    while(1) {
        printf("\nUnesite izbor: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printf("Unesite URL: ");
                scanf("%s", url);
                addPage(b, url);
                break;
            case 2:
                goBack(b);
                break;
            case 3:
                goForward(b);
                break;
            case 4:
                printCurrentPage(b);
                break;
            case 5:
                printHistory(b);
                break;
            case 0:
                freeBrowser(b);
                return 0;
            default:
                printf("Neispravan izbor!\n");
        }
    }
}

browser* createBrowser() {
    browser* b = (browser*)malloc(sizeof(browser));
    b->head = NULL;
    b->tail = NULL;
    b->current = NULL;
    return b;
}

void addPage(browser* b, char* url) {
    // Kreiraj novu stranicu
    position newPage = (position)malloc(sizeof(page));
    strcpy(newPage->url, url);
    newPage->next = NULL;
    newPage->prev = NULL;
    
    // Ako je browser prazan
    if (b->head == NULL) {
        b->head = newPage;
        b->tail = newPage;
        b->current = newPage;
        printf("Dodana stranica: %s\n", url);
        return;
    }
    
    // Ako imamo trenutnu stranicu, obriši sve stranice nakon nje
    if (b->current != NULL) {
        position temp = b->current->next;
        while (temp != NULL) {
            position toDelete = temp;
            temp = temp->next;
            free(toDelete);
        }
        b->current->next = NULL;
        b->tail = b->current;
    }
    
    // Dodaj novu stranicu na kraj
    if (b->tail != NULL) {
        b->tail->next = newPage;
        newPage->prev = b->tail;
    }
    b->tail = newPage;
    b->current = newPage;
    
    printf("Dodana stranica: %s\n", url);
}

void goBack(browser* b) {
    if (b->current == NULL) {
        printf("Nema stranica u historiji!\n");
        return;
    }
    
    if (b->current->prev == NULL) {
        printf("Već ste na prvoj stranici!\n");
        return;
    }
    
    b->current = b->current->prev;
    printf("Idemo nazad na: %s\n", b->current->url);
}

void goForward(browser* b) {
    if (b->current == NULL) {
        printf("Nema stranica u historiji!\n");
        return;
    }
    
    if (b->current->next == NULL) {
        printf("Već ste na posljednjoj stranici!\n");
        return;
    }
    
    b->current = b->current->next;
    printf("Idemo naprijed na: %s\n", b->current->url);
}

void printCurrentPage(browser* b) {
    if (b->current == NULL) {
        printf("Nema trenutne stranice!\n");
        return;
    }
    
    printf("Trenutna stranica: %s\n", b->current->url);
}

void printHistory(browser* b) {
    if (b->head == NULL) {
        printf("Historija je prazna!\n");
        return;
    }
    
    printf("=== Cijela historija ===\n");
    position temp = b->head;
    int index = 1;
    
    while (temp != NULL) {
        if (temp == b->current) {
            printf("%d. %s <-- TRENUTNA\n", index, temp->url);
        } else {
            printf("%d. %s\n", index, temp->url);
        }
        temp = temp->next;
        index++;
    }
}

void freeBrowser(browser* b) {
    position temp = b->head;
    while (temp != NULL) {
        position toDelete = temp;
        temp = temp->next;
        free(toDelete);
    }
    free(b);
    printf("Browser zatvoren.\n");
}

#include <stdio.h>
#include <stdlib.h>

typedef struct _poly* Position;
typedef struct _poly {
    int exp;
    int coeff;
    Position Next;
} poly;

int createPoly(Position head) {
    char filename[20];
    printf("Enter file name: ");
    scanf(" %s", filename);
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening the file.\n");
        return 2;
    }

    int k, e;
    Position current = head;

    while (fscanf(file, " %d %d", &k, &e) == 2) {
        Position newPoly = (Position)malloc(sizeof(poly));
        if (newPoly == NULL) {
            printf("Memory allocation failed.\n");
            fclose(file);
            return 1;
        }
        newPoly->coeff = k;
        newPoly->exp = e;
        newPoly->Next = NULL;

        while (current->Next != NULL && e < current->Next->exp) {
            current = current->Next;
        }

        newPoly->Next = current->Next;
        current->Next = newPoly;

        current = head;
    }

    fclose(file);
    return 0;
}
int printPoly(Position head) {
    if (head->Next == NULL) {
        printf("Polynomial is empty.\n");
        return 1;
    }

    head = head->Next;

    while (head != NULL) {
        printf("%dx^%d ", head->coeff, head->exp);
        if (head->Next != NULL) {
            printf("+ ");
        }
        head = head->Next;
    }

    printf("\n");
    return 0;
}

int addPoly(Position head1, Position head2, Position result) {
    Position current1 = head1->Next;
    Position current2 = head2->Next;
    Position currentResult = result;

    while (current1 != NULL && current2 != NULL) {
        Position newPoly = (Position)malloc(sizeof(poly));
        if (newPoly == NULL) {
            printf("Memory allocation failed.\n");
            return 1;
        }

        if (current1->exp > current2->exp) {
            newPoly->coeff = current1->coeff;
            newPoly->exp = current1->exp;
            current1 = current1->Next;
        } else if (current1->exp < current2->exp) {
            newPoly->coeff = current2->coeff;
            newPoly->exp = current2->exp;
            current2 = current2->Next;
        } else {
            newPoly->coeff = current1->coeff + current2->coeff;
            newPoly->exp = current1->exp;
            current1 = current1->Next;
            current2 = current2->Next;
        }

        newPoly->Next = NULL;
        currentResult->Next = newPoly;
        currentResult = currentResult->Next;
    }

    while (current1 != NULL) {
        Position newPoly = (Position)malloc(sizeof(poly));
        if (newPoly == NULL) {
            printf("Memory allocation failed.\n");
            return 1;
        }
        newPoly->coeff = current1->coeff;
        newPoly->exp = current1->exp;
        newPoly->Next = NULL;

        currentResult->Next = newPoly;
        currentResult = currentResult->Next;
        current1 = current1->Next;
    }

    while (current2 != NULL) {
        Position newPoly = (Position)malloc(sizeof(poly));
        if (newPoly == NULL) {
            printf("Memory allocation failed.\n");
            return 1;
        }
        newPoly->coeff = current2->coeff;
        newPoly->exp = current2->exp;
        newPoly->Next = NULL;

        currentResult->Next = newPoly;
        currentResult = currentResult->Next;
        current2 = current2->Next;
    }

    return 0;
}

int multiplyPoly(Position head1, Position head2, Position result) {
    Position current1 = head1->Next;
    Position current2, temp, tempResult;

    while (current1 != NULL) {
        current2 = head2->Next;

        while (current2 != NULL) {
            tempResult = result;
            int newCoeff = current1->coeff * current2->coeff;
            int newExp = current1->exp + current2->exp;

            while (tempResult->Next != NULL && tempResult->Next->exp > newExp) {
                tempResult = tempResult->Next;
            }

            if (tempResult->Next != NULL && tempResult->Next->exp == newExp) {
                tempResult->Next->coeff += newCoeff;
            } else {
                temp = (Position)malloc(sizeof(poly));
                if (temp == NULL) {
                    printf("Memory allocation failed.\n");
                    return 1;
                }
                temp->coeff = newCoeff;
                temp->exp = newExp;
                temp->Next = tempResult->Next;
                tempResult->Next = temp;
            }

            current2 = current2->Next;
        }

        current1 = current1->Next;
    }

    return 0;
}

void deletePoly(Position head) {
    Position current = head->Next;
    Position temp;

    while (current != NULL) {
        temp = current;
        current = current->Next;
        free(temp);
    }
    free(head);
}

int main() {
    Position head1 = (Position)malloc(sizeof(poly));
    if (head1 == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    head1->Next = NULL;

    Position head2 = (Position)malloc(sizeof(poly));
    if (head2 == NULL) {
        printf("Memory allocation failed.\n");
        free(head1);
        return 1;
    }
    head2->Next = NULL;

    Position head3Add = (Position)malloc(sizeof(poly));
    if (head3Add == NULL) {
        printf("Memory allocation failed.\n");
        free(head1);
        free(head2);
        return 1;
    }
    head3Add->Next = NULL;

    Position head3Multiply = (Position)malloc(sizeof(poly));
    if (head3Multiply == NULL) {
        printf("Memory allocation failed.\n");
        free(head1);
        free(head2);
        free(head3Add);
        return 1;
    }
    head3Multiply->Next = NULL;

    int result = createPoly(head1);
    if (result != 0) {
        deletePoly(head1);
        return result;
    }
    result = createPoly(head2);
    if (result != 0) {
        deletePoly(head1);
        deletePoly(head2);
        return result;
    }

    printf("Polynomial 1: ");
    printPoly(head1);
    printf("Polynomial 2: ");
    printPoly(head2);

    result = addPoly(head1, head2, head3Add);
    if (result != 0) {
        deletePoly(head1);
        deletePoly(head2);
        deletePoly(head3Add);
        return result;
    }
    printf("Sum: ");
    printPoly(head3Add);

    result = multiplyPoly(head1, head2, head3Multiply);
    if (result != 0) {
        deletePoly(head1);
        deletePoly(head2);
        deletePoly(head3Add);
        deletePoly(head3Multiply);
        return result;
    }
    printf("Product: ");
    printPoly(head3Multiply);

    deletePoly(head1);
    deletePoly(head2);
    deletePoly(head3Add);
    deletePoly(head3Multiply);

    return 0;
}
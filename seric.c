#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct _Node;
typedef struct _Node Node;
typedef struct _Node* Position;
struct _Node {
	int val;
	Position next;
};

int generateValues(Position, int, int, int);
int insertAfter(Position, int);
void deleteAll(Position);
void printList(Position);
void deleteOcurrences(Position, int);
void deleteDuplicates(Position);

int main() {
	int count = 20;
	int min = 10;
	int max = 20;

	int userInput = 0;
	int result = 0;

	Node head;
	head.val = -1;
	head.next = NULL;

	srand(time(NULL));

	result = generateValues(&head, count, min, max);
	if (result != 0) {
		printf("ERROR!\n");
		deleteAll(&head);
		return 0;
	}
	printf("Entire list:\n");
	printList(head.next);

	printf("Enter a number:\t");
	scanf(" %d", &userInput);

	deleteOcurrences(&head, userInput);
	printf("List without %d:\n", userInput);
	printList(head.next);

	deleteDuplicates(head.next);
	printf("List without duplicates:\n");
	printList(head.next);

	deleteAll(&head);

	return 0;
}

int generateValues(Position p, int count, int min, int max) {
	int i = 0;
	int random = 0;
	int result = 0;

	for (i = 0; i < count; i++) {
		random = (rand() % (max - min + 1)) + min;
		result = insertAfter(p, random);
		if (result != 0) {
			return result;
		}

		p = p->next;
	}

	return 0;
}

int insertAfter(Position p, int val) {
	Position ne = (Position)malloc(sizeof(Node));
	if (ne == NULL) {
		return -1;
	}

	ne->val = val;
	ne->next = NULL;
	p->next = ne;

	return 0;
}

void deleteAll(Position head) {
	Position target = NULL;

	while (head->next != NULL) {
		target = head->next;
		head->next = target->next;
		free(target);
	}
}

void printList(Position p) {
	if (p == NULL) {
		printf("Empty list!\n");
		return;
	}

	while (p != NULL) {
		printf("%d\n", p->val);
		p = p->next;
	}
}

void deleteOcurrences(Position p, int value) {
	Position target = NULL;

	while (p->next != NULL) {
		if (p->next->val == value) {
			// Delete  p->next
			target = p->next;
			p->next = target->next;
			free(target);
		} else {
			p = p->next;
		}
	}

}

void deleteDuplicates(Position p) {
	while (p != NULL) {
		deleteOcurrences(p, p->val);
		p = p->next;
	}
}
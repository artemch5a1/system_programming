#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <time.h>


typedef struct 
{
	int value;
	struct ListElement* next;
} ListElement;

ListElement* create_list(int count)
{
	srand(time(0));

	ListElement* head = malloc(sizeof(head));

	if (head == 0) return 0;

	head->value = rand();

	ListElement* currentPost = head;

	for (int i = 0; i < count - 1; i++) 
	{
		ListElement* next = malloc(sizeof(head));

		if (next == 0) return 0;

		next->value = rand();

		currentPost->next = next;

		currentPost = next;
	}

	currentPost->next = NULL;

	return head;
}


void print_list(ListElement* head)
{
	ListElement* current = head;

	while (current)
	{
		printf("%d ", current->value);

		current = current->next;
	}

	printf("\n\n");
}

ListElement* min_value(ListElement* head)
{
	ListElement* current = head;

	ListElement* currentMin = head;

	while (current)
	{
		if (currentMin->value > current->value)
			currentMin = current;

		current = current->next;
	}

	return currentMin;
}

ListElement* max_value(ListElement* head)
{
	ListElement* current = head;

	ListElement* currentMax = head;

	while (current)
	{
		if (currentMax->value < current->value)
			currentMax = current;

		current = current->next;
	}

	return currentMax;
}


int main()
{
	system("chcp 1251>nul");

	ListElement* head = create_list(10);

	if (head == 0) return -1;

	ListElement* min = min_value(head);

	ListElement* max = max_value(head);

	printf("%d - минимальное, %d - максимальное", min->value, max->value);

	print_list(head);
}
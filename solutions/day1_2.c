#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct ListNode
{
	int value;
	int num_occurances;
	struct ListNode* next;
} ListNode;

ListNode* prepend(ListNode* list, int value, int num_occurances)
{
	ListNode* n = malloc(sizeof(ListNode));
	if (n == NULL)
		return NULL;

	n->value = value;
	n->num_occurances = num_occurances;
	n->next = list;
	return n;
}
	
ListNode* search(ListNode* list, int value)
{
	while (list != NULL)
	{
		if (list->value == value)
			return list;
		list = list->next;
	}
	return NULL;
}

int main() 
{
	FILE* fptr;

	fptr = fopen("../inputs/day1.txt", "r");

	if (fptr == NULL) 
	{
		printf("Failed to open file.\n");
		return -1;
	}
	else 
	{
		printf("Opened successfully.\n");
	}
	

	char data[50];
	ListNode* list = NULL;
	while (fgets(data, 50, fptr) != NULL)
	{
		int val = atoi(data);

		ListNode* node = search(list, val);

		if (node != NULL)
		{
			// value already in list; increment count
			node->num_occurances++;
		}
		else
		{
			// value not in list; add a new node
			list = prepend(list, val, 1);
		}

	}

	fclose(fptr);
	// Find the top 3 lowest occuring values in list.
	int min1_val = -1;
	int min1_occurances = INT_MAX;
	int min2_val = -1;
	int min2_occurances = INT_MAX;
	int min3_val = -1;
	int min3_occurances = INT_MAX;

	while (list->next != NULL)
	{
		if (list->num_occurances < min1_occurances)
		{
			min3_val = min2_val;
			min3_occurances = min2_occurances;
			min2_val = min1_val;
			min2_occurances = min1_occurances;
			min1_val = list->value;
			min1_occurances = list->num_occurances;
		}
		else if (list->num_occurances < min2_occurances)
		{
			min3_val = min2_val;
			min3_occurances = min2_occurances;
			min2_val = list->value;
			min2_occurances = list->num_occurances;
		}
		else if (list->num_occurances < min3_occurances)
		{
			min3_val = list->value;
			min3_occurances = list->num_occurances;
		}

		list = list->next;
	}
	printf("%d\n", min1_val);
	printf("%d\n", min2_val);
	printf("%d\n", min3_val);

	int answer = min1_val * min2_val * min3_val;

	printf("Answer: %d\n", answer);

	return 0;
}

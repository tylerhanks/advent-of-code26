#include <stdio.h>
#include <stdlib.h>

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
	// Find the top 3 highest occuring values in list.
	int max1_val = -1;
	int max1_occurances = -1;
	int max2_val = -1;
	int max2_occurances = -1;
	int max3_val = -1;
	int max3_occurances = -1;

	while (list->next != NULL)
	{
		if (list->num_occurances > max1_occurances)
		{
			max3_val = max2_val;
			max3_occurances = max2_occurances;
			max2_val = max1_val;
			max2_occurances = max1_occurances;
			max1_val = list->value;
			max1_occurances = list->num_occurances;
		}
		else if (list->num_occurances > max2_occurances)
		{
			max3_val = max2_val;
			max3_occurances = max2_occurances;
			max2_val = list->value;
			max2_occurances = list->num_occurances;
		}
		else if (list->num_occurances > max3_occurances)
		{
			max3_val = list->value;
			max3_occurances = list->num_occurances;
		}

		list = list->next;
	}
	printf("%d\n", max1_val);
	printf("%d\n", max2_val);
	printf("%d\n", max3_val);

	int answer = max1_val * max2_val * max3_val;

	printf("Answer: %d\n", answer);

	return 0;
}

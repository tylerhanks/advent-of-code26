#include <stdio.h>
#include <stdlib.h>

typedef struct CharVector {
	int capacity;
	int length;
	char* values;
} CharVector;

CharVector* new_charvector(int capacity) {
	CharVector* v = (CharVector*)malloc(sizeof(CharVector));
	if (v == NULL)
		return NULL;

	v->capacity = capacity;
	v->length = 0;
	v->values = (char*)malloc(capacity * sizeof(char));

	return v;
}

// Doubles the capacity of v by copying v->values into a new array
void double_capacity(CharVector* v) {
	int new_cap = v->capacity * 2;
	char* new_values = (char*)malloc(new_cap * sizeof(char));

	for (int i = 0; i < v->length; i++) {
		new_values[i] = v->values[i];
	}

	free(v->values);

	v->values = new_values;
	v->capacity = new_cap;
}

void delete_charvector(CharVector* v) {
	free(v->values);
	free(v);
}

void push(CharVector* v, char el) {
	if (v->length + 1 > v->capacity)
		double_capacity(v);

	v->values[v->length] = el;
	v->length++;
}


int main(int argc, char** argv) {
	if (argc <= 1) {
		printf("Usage: ./a.out \"<path_to_input_file\"\n");
		return 0;
	}

	FILE* fptr;

	fptr = fopen(argv[1], "r");

	if (fptr == NULL) {
		printf("Failed to open file.\n");
		return 1;
	}

	// Read input into a CharVector
	CharVector* old_instructions = new_charvector(256);
	char instruction;
	while ((instruction = fgetc(fptr)) != EOF) {
		push(old_instructions, instruction);
	}
	fclose(fptr);

	CharVector* new_instructions = new_charvector(old_instructions->capacity);
	char maximizing_order[] = {'r', 'v', 'b', 'g', 'y', 'o'};

	for (int i = 0; i < 6; i++) {
		char search = maximizing_order[i];
		// Push all occurances of search into new_instructions
		for (int j = 0; j < old_instructions->length; j++) {
			if (old_instructions->values[j] == search) {
				push(new_instructions, search);
			}
		}
	}
	
	char waypoints[] = {'r','o','y','g','b','v'};
	int distance_traveled = 0;
	int wayptr = 0;

	for (int i = 0; i < new_instructions->length; i++) {
		wayptr = (wayptr + 1) % 6;
		distance_traveled++;

		instruction = new_instructions->values[i];
		while (instruction != waypoints[wayptr]) {
			wayptr = (wayptr + 1) % 6;
			distance_traveled++;
		}
	}

	delete_charvector(old_instructions);
	delete_charvector(new_instructions);
	printf("%d\n", distance_traveled);

}

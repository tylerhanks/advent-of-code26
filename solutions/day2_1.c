#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc <= 1)
    {
        printf("Usage: ./a.out \"<path_to_input_file>\"\n");
        return -1;
    }
    char waypoints[] = {'r', 'o', 'y', 'g', 'b', 'v'};

    FILE *fptr;

    fptr = fopen(argv[1], "r");

    if (fptr == NULL)
    {
        printf("Failed to open file.\n");
        return -1;
    }
    else
        printf("Opened successfully.\n");

    int distance_traveled = 0;
    char instruction;
    int wayptr = 0;

    while ((instruction = fgetc(fptr)) != EOF)
    {
        wayptr = (wayptr + 1) % 6;
        distance_traveled++;

        while (instruction != waypoints[wayptr])
        {
            wayptr = (wayptr + 1) % 6;
            distance_traveled++;
        }
    }

    fclose(fptr);
    printf("%d\n", distance_traveled);
}
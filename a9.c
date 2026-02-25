#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "answer09.h"

int main(int argc, char **argv) // expecting ./a7 -b operations_input_file tree_output_file
{
	if(argc != 2)
	{
		return EXIT_FAILURE;
	}

	// Check input file
	FILE *input_file = fopen(argv[1], "r"); // Open Input file

        if(input_file == NULL)
        {
        	printf("Failed to open input file\n");
            return EXIT_FAILURE;
        }


	struct graph_info *info = read_input(input_file);
	if(info == NULL)
	{
		fclose(input_file);
		return EXIT_FAILURE;
	}		
	
	fclose(input_file);
	

	// Accept Continued Input
	int start, end;
	int current_start = -1;

	while(scanf("%i %i", &start, &end) == 2) // terminate if user does not input two valid inputs
	{
		if (start < 0 || start >= info->V || end < 0 || end >= info->V) 
		{
            break;
        }

        // only run a new dijkstra if the start node changes to save time
        if (start != current_start) 
		{
            free(info->heap);
            free(info->heap_index);
            info->heap = NULL;
            info->heap_index = NULL;
            info->heap_size = 0;

            run_dijkstra(info, start);
            current_start = start;
        }

        find_path(info, start, end);
	}

	free_graph(info);
    return EXIT_SUCCESS;
}	

/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] Dakota Rentz 
 * [TERM] FALL 2026
 * 
 ****************************************/
#include "parser.h"
#include "error.h"
#define MAX_INSTRUCTION_COUNT 30000

int main(int argc, const char *argv[])
{		


	if(argc !=2 )
	{
		printf("Usage: %s [filename]\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	FILE *fin = fopen( argv[1], "r" );
	if (fin == NULL)
	{
		perror("Unable to open file!");
		exit(EXIT_FAILURE);
	}
	instruction *instructions = malloc(MAX_INSTRUCTION_COUNT * sizeof(instruction));
    int num_instructions = parse(fin, instructions);

    fclose(fin);
    free(instructions);

    return 0;
			
}



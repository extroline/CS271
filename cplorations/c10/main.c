/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] Dakota Rentz 
 * [TERM] FALL 2026
 * 
 ****************************************/
#include "parser.h"
#include "symtable.h"
#include "error.h"

#define MAX_INSTRUCTION_COUNT 30000
int main(int argc, const char *argv[])
{		

	if(argc !=2)
	{
		exit_program(EXIT_INCORRECT_ARGUMENTS, argv[0]);        

	}
	FILE *fin = fopen( argv[1], "r" );
	if (fin == NULL)
	{
		exit_program(EXIT_CANNOT_OPEN_FILE, argv[1]);
	}
	
	instruction *instructions = malloc(MAX_INSTRUCTION_COUNT * sizeof(instruction));
    int num_instructions = parse(fin, instructions);
    (void)num_instructions; // avoids -Wall unused variable warning until Project 6

    fclose(fin);
    free(instructions);

    return 0;

			
}



/****************************************
 * Project 6 for CS 271
 *
 * [NAME] Dakota
 * [TERM] FALL $2026$
 *
 ****************************************/
#include "parser.h"
#include "symtable.h"
#include "error.h"
#include <stdlib.h>
#include "hack.h"
/* Function: strip
 * -------------
 * remove whitespace and comments from a line
 *
 * s: the char* string to strip
 *
 * returns: the stripped char* string
 */
char *strip(char *s)
{

	char s_new[MAX_LINE_LENGTH] = " ";
	int i = 0;
	for (char *s2 = s; *s2; s2++)
	{
		if (*s2 == '/' && *(s2 + 1) == '/')
		{
			break;
		}
		else if (!isspace(*s2))
		{
			s_new[i++] = *s2;
		}
	}
	s_new[i] = '\0';
	strcpy(s, s_new);
	return s;
}

/* Function: parse
 * -------------
 * iterate each line in the file and strip whitespace and comments.
 *
 * file: pointer to FILE to parse
 *
 * returns: nothing
 */
int parse(FILE * file, instruction *instructions)
{
	instruction instr;
	char tmp_line[MAX_LINE_LENGTH];
	char line[MAX_LINE_LENGTH] = {0};
	//hack_addr instr_num = 0;


	unsigned int line_num = 0;
	unsigned int instr_num = 0;

	add_predefined_symbols();
	while (fgets(line, sizeof(line), file))
	{
		line_num++;
		if(instr_num > MAX_INSTRUCTIONS)
		{
			exit_program(EXIT_TOO_MANY_INSTRUCTIONS, MAX_INSTRUCTIONS + 1);

		}
		strip(line);
		if (*line == '\0')
		{
			
			continue;
		}
		if (is_Atype(line))
		{

			if (!parse_A_instruction(line, &instr.a))
			{
    			exit_program(EXIT_INVALID_A_INSTR, line_num, line);
 			}
 			instr.type = a_type_instruction;
		}
		if (is_Ctype(line))
		{

			strcpy(tmp_line, line);
			parse_C_instruction(tmp_line, &instr.c);
			if (instr.c.dest == DEST_INVALID)
			{
				exit_program(EXIT_INVALID_C_DEST, line_num, line);
			}
			if (instr.c.comp == COMP_INVALID)
			{
				exit_program(EXIT_INVALID_C_COMP, line_num, line);
			}
			if (instr.c.jump == JMP_INVALID)
			{
				exit_program(EXIT_INVALID_C_JUMP, line_num, line);
			}

    		instr.type = c_type_instruction;
		}
		if (is_label(line))
		{
			char label[MAX_LINE_LENGTH] = {0};
			extract_label(line, label);
			strcpy(line, label);


			if( !isalpha(label[0]) )
			{
				exit_program(EXIT_INVALID_LABEL, line_num, line);

			}
			if(symtable_find(label) != NULL)
			{
				exit_program(EXIT_SYMBOL_ALREADY_EXISTS, line_num, line);
			}
			symtable_insert(label, instr_num);
			continue; 

		}
		instructions[instr_num++] = instr;

	}
	return instr_num;
}

bool is_Atype(const char *line)
{
	if (*line == '@')
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool is_label(const char *line)
{
	int last = strlen(line) - 1;

	if (line[0] == '(' && line[last] == ')')
	{
		return true;
	}
	else
	{
		return false;
	}
}

char *extract_label(const char *line, char *label)
{
	int last = strlen(line) - 1;
	if (line[0] == '(' && line[last] == ')')
	{

		int label_idx = 0;
		for (int i = 1; i < last; i++)
		{
			label[label_idx] = line[i];
			label_idx++;
		}
		label[label_idx] = '\0';
	}
	return label;
}

bool is_Ctype(const char *line)
{
	int last = strlen(line) - 1;
	if (*line == '@' || (line[0] == '(' && line[last] == ')'))
	{
		return false;
	}
	else
	{
		return true;
	}
}

void add_predefined_symbols(){
	for (int i = 0; i < NUM_PREDEFINED_SYMBOLS; i++){
		predefined_symbol sym = predefined_symbols[i];
		symtable_insert(sym.name, sym.address);

	}
}

bool parse_A_instruction(const char *line, a_instruction *instr)
{
	char *s = malloc(strlen(line));	
	
	strcpy(s, line + 1);

	char *s_end = NULL;
	long result = strtol(s, &s_end, 10);

	if(s == s_end)
	{
		instr->label = malloc(strlen(line));
		
		strcpy(instr->label, s);
		instr->is_addr = false;
	}
	else if(*s_end != 0)
	{
		free(s);
		return false;
	}
	else
	{
		instr->address = result;
		instr->is_addr = true;
	}
	free(s);
	return true;
}
void parse_C_instruction(char *line, c_instruction *instr)
{
	char *temp = strtok(line, ";");
	char *jump = strtok(NULL, ";");

	char *dest = strtok(temp, "=");
	char *comp = strtok(NULL, "=");


	if (comp == NULL) {
        comp = dest;
        dest = NULL;
    }


	int a = 0;
    instr->comp = str_to_compid(comp, &a);
    instr->a = a;
    instr->dest = str_to_destid(dest);
    instr->jump = str_to_jumpid(jump);

}
void assemble(const char * file_name, instruction* instructions, int num_instructions)
{

	size_t len = strlen(file_name) + 6;
	char *out_file = malloc(len);
	strcpy(out_file, file_name);
	strcat(out_file, ".hack");

	FILE *fp = fopen(out_file, "w");

	if (fp == NULL) {
		exit_program(EXIT_CANNOT_OPEN_FILE, out_file);
	}

	int next_var_addr = 16; 

	for (int i = 0; i < num_instructions; i++)
	{
		opcode op = 0;

		if (instructions[i].type == a_type_instruction)
		{
			if (instructions[i].a.is_addr)
			{
				op = instructions[i].a.address;
			}
			else
			{
				struct Symbol *sym = symtable_find(instructions[i].a.label);
				if (sym == NULL)
				{
					symtable_insert(instructions[i].a.label, next_var_addr);
					op = next_var_addr++;
				}
				else
				{
					op = sym->addr;
				}
				free(instructions[i].a.label);
			}

		}
		else if(instructions[i].type == c_type_instruction)
		{
			op = instruction_to_opcode(instructions[i].c);
		}
		fprintf(fp,"%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\n", OPCODE_TO_BINARY(op));
	}
	fclose(fp);
	free(out_file);

}
opcode instruction_to_opcode(c_instruction instr)
{
	opcode op = 0;
	op |= (7 << 13);
	op |= (instr.a << 12);
	op |= (instr.comp << 6);
	op |= (instr.dest << 3);
	op |= (instr.jump << 0);
	return op; 
}
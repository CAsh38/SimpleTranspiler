#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_INSTR_CHARS 256
#define MAX_INSTR 200

#include "transpiler.c"

void print_instr(char left_value, char* right_value, char * operator)
{   
    char *value = strchr(right_value, *operator) + 2;
    printf("%s %s, ", To_KeyWord(operator), To_REG(left_value));
    if(is_number((char *)value))
    {
        printf("%s\n", value);
    }
    else
    {
        printf("%s\n", To_REG(*value));
    }
}

void perform_instr(char *instruction)
{
    int tab_flag = 0;
    if(instruction[0] == '\t') tab_flag = 1;
    char left_value = instruction[0 + tab_flag];
    char *right_value = instruction + 4 + tab_flag;
    *strchr(right_value,';') = '\0';
    if(strlen(right_value) == 1 && *right_value > '9')
    {
        printf("MOV %s, %s\n", To_REG(left_value), To_REG(right_value[0]));
        return;
    }
    if(is_number(right_value))
    {
        printf("MOV %s, %s\n", To_REG(left_value), right_value);
        return;
    }
    if(strchr(right_value, '|')) print_instr(left_value, right_value, "|");
    if(strchr(right_value, '^')) print_instr(left_value, right_value, "^");
    if(strchr(right_value, '&')) print_instr(left_value, right_value, "&");
    if(strchr(right_value, '+')) print_instr(left_value, right_value, "+");
    if(strchr(right_value, '-')) print_instr(left_value, right_value, "-");
    if(strchr(right_value, '*'))
    {
        char *value = strchr(right_value, '*') + 2;
        if(left_value == 'a' && right_value[0] == 'a')
        {
            if(is_number((char *)value))
            {
                printf("MUL %s\n",value);
            }
            else 
            {
                printf("MUL %s\n", To_REG(*value));
            }
        }
        else
        {
            printf("MOV eax, %s\n", To_REG(right_value[0]));
            if(is_number((char *)value))
            {
                printf("MUL %s\n", value);
            }
            else
            {
                printf("MUL %s\n", To_REG(*value));
            }
            printf("MOV %s, eax\n", To_REG(left_value));
        }
    }
    if(strchr(right_value, '/'))
    {
        char *value = strchr(right_value, '/') + 2;
        if(!strcmp(value,"0\0"))
        {
            printf("Error\n");
        }
        else if(left_value == 'a' && right_value[0] == 'a')
        {
            if(is_number((char *)value))
            {
                printf("DIV %s\n", value);
            }
            else 
            {
                printf("DIV %s\n", To_REG(*value));
            }
        }
        else
        {
            printf("MOV eax, %s\n", To_REG(right_value[0]));
            if(is_number((char *)value))
            {
                printf("DIV %s\n", value);
            }
            else
            {
                printf("DIV %s\n", To_REG(*value));
            }
            printf("MOV %s, eax\n", To_REG(left_value));
        }
    }
    if(strstr(right_value, ">>") != NULL)
    {
        char *value = strchr(right_value, '>') + 3;
        printf("SHR %s, %s\n", To_REG(left_value), value);
    }
    if(strstr(right_value, "<<") != NULL)
    {
        char *value = strchr(right_value, '<') + 3;
        printf("SHL %s, %s\n", To_REG(left_value), value);
    }
}

void compare_instr(char *condition, char cond_terminator)
{
    int SIGN_flag = 0;
    *strchr(condition,cond_terminator) = '\0';
    printf("CMP %s, ", To_REG(condition[0]));
    if(condition[3] == '=') SIGN_flag = 1;
    if(is_number(condition + 5))
    {
        printf("%s\n", condition + 4 + SIGN_flag);
    }
    else
    {
        printf("%s\n", To_REG(*(condition + 4 + SIGN_flag)));
    }
    printf("%s end_label\n", To_Neg_JMP_Sign(condition + 2));
    *strchr(condition,'\0') = ';';
}
int main() {
    char instructions_C[MAX_INSTR][MAX_INSTR_CHARS];
    int iter_instr = 0;
    char line[MAX_INSTR_CHARS];
    while(fgets(line, MAX_INSTR_CHARS, stdin)) {
        // strcpy(instructions_C[iter_instr++], line);
        if(line[0] == '\n') break;
        strcpy(instructions_C[iter_instr++], line);
    }
    for(int i = 0; i < iter_instr; i++)
    {
        if(instructions_C[i][0] == '}')
        {
            printf("end_label:\n");
            continue;
        }
        if(strstr(instructions_C[i], "if") != NULL)
        {
            compare_instr(instructions_C[i++] + strlen("if") + 2, ')');
        }
        if(strstr(instructions_C[i], "for") != NULL) 
        {
            char *declaration = strchr(instructions_C[i], ';');
            *declaration = '\0';
            // We assume declaration of variable is always with numbers
            printf("MOV %s, %s\n", To_REG(instructions_C[i][5]), instructions_C[i] + 9);
            printf("start_loop:\n");
            *declaration = ';';
            compare_instr(declaration + 2, ';');
            char *iteration = strchr(declaration + 1, ';') + 2;
            *strchr(iteration, ')') = ';';
            *(strchr(iteration, ';') + 1) = '\0';
            while(instructions_C[++i][0] != '}')
            {
                perform_instr(instructions_C[i]);        
            }
            perform_instr(iteration);
            printf("JMP start_loop\nend_loop:\n");
            continue;
        }
        if(strstr(instructions_C[i], "while") != NULL) 
        {
            printf("start_loop:\n");
            compare_instr(instructions_C[i++] + strlen("while") + 2, ')');
            while(instructions_C[i][0] != '}')
            {
                perform_instr(instructions_C[i]), i++;
            }
            printf("JMP start_loop\nend_label:\n");
            continue;
        }
        perform_instr(instructions_C[i]);
    }
    // for(int i = 0; i < iter_instr+1; i++)
    // {
    //     free(instructions_C[i]);
    // }
    // free(instructions_C);
    return 0;
}

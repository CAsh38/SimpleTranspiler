#pragma once
#include "string.h"

char *To_REG(char ch)
{
    if(ch == 'a') return "eax";
    if(ch == 'b') return "ebx";
    if(ch == 'c') return "ecx";
    if(ch == 'd') return "edx";
    return 0;
}

int is_number(char *string)
{
    if(string[0] == '0') return 1;
    for(int i = 0; i < (int)strlen(string); i++)
    {
        if(string[i] >= '0' && string[i] <= '9') continue;
        else return 0;
    }
    return 1;
}

char *To_Neg_JMP_Sign(char *CMP_sign)
{
    if(strstr(CMP_sign, "==") != NULL) return "JNE";
    if(strstr(CMP_sign, "!=") != NULL) return "JE";
    if(strstr(CMP_sign, "> ") != NULL) return "JLE";
    if(strstr(CMP_sign, "< ") != NULL) return "JGE";
    if(strstr(CMP_sign, ">=") != NULL) return "JL";
    if(strstr(CMP_sign, "<=") != NULL) return "JG";
    return CMP_sign;
}

char *To_KeyWord(char *sign)
{
    if(strstr(sign, "|") != NULL) return "OR";
    if(strstr(sign, "&") != NULL) return "AND";
    if(strstr(sign, "^") != NULL) return "XOR";
    if(strstr(sign, "+") != NULL) return "ADD";
    if(strstr(sign, "-") != NULL) return "SUB";
    return sign;
}
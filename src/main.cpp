#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <ctype.h>
#include "colors.h"
#include "Common.h"
#include "Tree.h"
#include "DSL.h"
#include "Tools.h"

TreeNode_t *GetG(char *s, int *p);
TreeNode_t *GetE(char *s, int *p);
TreeNode_t *GetT(char *s, int *p);
TreeNode_t *GetD(char *s, int *p);
TreeNode_t *GetP(char *s, int *p);
TreeNode_t *GetF(char *s, int *p);
TreeNode_t *GetN(char *s, int *p);

TreeNode_t *SyntaxError(char *s, int *p, const char *msg);

int main(void)
{
    int p = 0;
    const int BUF_SIZE = 64;
    char s[BUF_SIZE] = {};  

    TreeLogCtx_t TreeLogCtx = {};
    LogInit(&TreeLogCtx);

    Tree_t Tree = {};

    scanf("%[^\n]", s);

    Tree.root = GetG(s, &p);

    TreeDump(&Tree, &TreeLogCtx);

    LogDeinit(&TreeLogCtx);
    TreeDtor(&Tree);

    return 0;
}

TreeNode_t *GetG(char *s, int *p)
{
    TreeNode_t *val = GetE(s, p);
    if (s[*p] != '$')
        return SyntaxError(s, p, "$");
    (*p)++; 
    return val;
}

TreeNode_t *GetE(char *s, int *p)
{
    TreeNode_t *val = GetT(s, p);
    while (s[*p] == '+' || s[*p] == '-')
    {
        char op = s[*p];
        (*p)++;
        TreeNode_t *val2 = GetT(s, p);
        if(op == '+')
        {
            TreeNode_t *temp = _ADD(val, val2);
            val = temp;
        }
        else 
        {
            TreeNode_t *temp = _SUB(val, val2);
            val = temp;
        }
    }
    return val;
}

TreeNode_t *GetT(char *s, int *p)
{
    TreeNode_t *val = GetD(s, p);
    while (s[*p] == '*' || s[*p] == '/')
    {
        char op = s[*p];
        (*p)++;
        TreeNode_t *val2 = GetD(s, p);
        if (op == '*')
        {
            TreeNode_t *temp = _MUL(val, val2);
            val = temp;
        }
        else 
        {
            TreeNode_t *temp = _DIV(val, val2);
            val = temp;
        }
    }
    return val;
}

TreeNode_t *GetD(char *s, int *p)
{
    TreeNode_t *val = GetP(s, p);
    while (s[*p] == '^')
    {
        (*p)++;
        TreeNode_t *val2 = GetP(s, p);
        TreeNode_t *temp = _POW(val, val2);
        val = temp;
    }
    return val;
}

TreeNode_t *GetP(char *s, int *p)
{
    if (s[*p] == '(')
    {
        (*p)++;
        TreeNode_t *val = GetE(s, p);
        if (s[*p] != ')')
            return SyntaxError(s, p, ")");
        (*p)++;
        return val;
    }
    else 
        return GetN(s, p);
}

//TreeNode_t *GetF(char *s, int *p)
//{
//    int mantisse_sign = 1;
//    double mantisse   = 0;
//    double exponent   = 1;
//
//    if (s[*p] == '+')
//    {
//        mantisse_sign = 1;
//        (*p)++;
//    }
//    else if (s[*p] == '-')
//    {
//        mantisse_sign = -1;
//        (*p)++;
//    }
//
//    double integer_part = GetN(s, p);
//    mantisse = integer_part;
//    
//    if (s[*p] == '.')
//    {
//        (*p)++;
//        int fract_digit_count = 0;
//        double fract_part_power  = 0;
//        int curr_p = *p;
//        double fract_part = GetN();
//
//        if (*p == curr_p)
//            return SyntaxError(s, p, "Number");
//
//        fract_digit_count = *p - curr_p;
//
//        fract_part_power  = pow(10, fract_digit_count);
//
//        mantisse = ((integer_part * fract_part_power + fract_part) / fract_part_power);
//    }
//
//    if (s[*p] == 'e' || s[*p] == 'E')
//    {
//        (*p)++;
//        int exponent_sign = 1;
//
//        if (s[*p] == '+')
//        {
//            exponent_sign = 1;
//            (*p)++;
//        }
//        else if (s[*p] == '-')
//        {
//            exponent_sign = -1;
//            (*p)++;
//        }
//
//        double exponent_power = GetN(s, p);
//
//        exponent = pow(10, exponent_sign * exponent_power);
//    }
//
//    return mantisse_sign * mantisse * exponent;
//}

TreeNode_t *GetN(char *s, int *p)
{
    double val = 0;
    int temp_p = *p;
    while ('0' <= s[*p] && s[*p] <= '9')
    {
        val = val * 10 + s[*p] - '0';
        (*p)++;
    }   
    if (temp_p == *p)
        return SyntaxError(s, p, "Number");

    return _NUM(val);
}

TreeNode_t *SyntaxError(char *s, int *p, const char *msg)
{
    printf(RED "Syntax Error" RESET " detected %c at position %d\n", s[*p], *p);
    printf("%s\n", s);
    for (int i = 0; i < *p; i++)
        printf(" ");
    printf(RED "^" RESET "\n");
    printf("Expected: " BRIGHT_GREEN "%s" RESET "\n", msg);

    return NULL;
}
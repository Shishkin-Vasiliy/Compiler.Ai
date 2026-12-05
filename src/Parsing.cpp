#include "colors.h"
#include "Common.h"
#include "Tree.h"
#include "DSL.h"
#include "Tools.h"
#include "Parsing.h"

TreeNode_t *GetG(Tree_t *Tree, char *s, int *p)
{
    TreeNode_t *val = GetOP(Tree, s, p);

    while (('A' <= s[*p] && s[*p] <= 'Z') ||
           ('a' <= s[*p] && s[*p] <= 'z'))
        val = GetOP(Tree, s, p);

    if (s[*p] != '$')
        return SyntaxError(s, p, "$");
    (*p)++; 
    return val;
}

TreeNode_t *GetOP(Tree_t *Tree, char *s, int *p)
{
    TreeNode_t *Op = NULL;

    if (s[*p] == 'i' && s[*p + 1] == 'f')
    {
        (*p) += 2;
        Op = GetIF(Tree, s, p);
    }
    else 
    {
        Op = GetA (Tree, s, p);
        if (s[*p] != ';')
            return SyntaxError(s, p, ";");
        (*p)++;
    }
    
    return Op;
}

TreeNode_t *GetIF(Tree_t *Tree, char *s, int *p)
{
    if (s[*p] != '(')
        return SyntaxError(s, p, "(");
    (*p)++;
    TreeNode_t *Condition = GetE(Tree, s, p);
    if (s[*p] != ')')
        return SyntaxError(s, p, ")");
    (*p)++;
    TreeNode_t *Operation = GetOP(Tree, s, p);

    return _IF(Condition, Operation);            //// сделать DSL для ифа
}

TreeNode_t *GetA(Tree_t *Tree, char *s, int *p)
{
    TreeNode_t *var = GetV(Tree, s, p);
    if (s[*p] != '=')
        return SyntaxError(s, p, "= after a variable name");
    (*p)++;
    TreeNode_t *expr = GetE(Tree, s, p);

    return _ASSIGN(var, expr);                  //// сделать DSL для присваивания
}

TreeNode_t *GetE(Tree_t *Tree, char *s, int *p)
{
    TreeNode_t *val = GetT(Tree, s, p);

    while (s[*p] == '+' || s[*p] == '-')
    {
        char op = s[*p];
        (*p)++;
        TreeNode_t *val2 = GetT(Tree, s, p);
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

TreeNode_t *GetT(Tree_t *Tree, char *s, int *p)
{
    TreeNode_t *val = GetD(Tree, s, p);

    while (s[*p] == '*' || s[*p] == '/')
    {
        char op = s[*p];
        (*p)++;
        TreeNode_t *val2 = GetD(Tree, s, p);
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

TreeNode_t *GetD(Tree_t *Tree, char *s, int *p)
{
    TreeNode_t *val = GetP(Tree, s, p);
    while (s[*p] == '^')
    {
        (*p)++;
        TreeNode_t *val2 = GetP(Tree, s, p);
        TreeNode_t *temp = _POW(val, val2);
        val = temp;
    }
    return val;
}

TreeNode_t *GetP(Tree_t *Tree, char *s, int *p)
{
    if (s[*p] == '(')
    {
        (*p)++;
        TreeNode_t *val = GetE(Tree, s, p);
        if (s[*p] != ')')
            return SyntaxError(s, p, ")");
        (*p)++;
        return val;
    }
    if (('A' <= s[*p] && s[*p] <= 'Z') ||
        ('a' <= s[*p] && s[*p] <= 'z'))
        return GetV(Tree, s, p);
    if (('0' <= s[*p] && s[*p] <= '9'))
        return GetN(Tree, s, p);

    return SyntaxError(s, p, "an number or a variable");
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

TreeNode_t *GetN(Tree_t *Tree, char *s, int *p)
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

TreeNode_t *GetV(Tree_t *Tree, char *s, int *p)
{
    TreeNode_t *var_node = NULL;
    char *var_name = NULL;
    int var_num = -1;
    int offset = 0;

    sscanf(s + (*p), "%m[A-Za-z]%n", &var_name, &offset);
    (*p) += offset;
    var_num = HashString(s);

    var_node = _VAR(var_num);
    Tree->VarList[var_num].name = var_name;

    return var_node;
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
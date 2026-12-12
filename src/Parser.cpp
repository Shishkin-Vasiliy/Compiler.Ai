#include "colors.h"
#include "Common.h"
#include "Tree.h"
#include "DSL.h"
#include "Tools.h"
#include "Parser.h"

TreeNode_t *GetG(Tree_t *Tree, Token_t s[MAX_TOKENS], int *p)
{
    TreeNode_t *val = GetOP(Tree, s, p);

    if (s[*p].type != OP && s[*p].data != TERMINAL)
        return SyntaxError(s, p, "$");
    (*p)++; 

    return val;
}

TreeNode_t *GetFunc(Tree_t *Tree, Token_t s[MAX_TOKENS], int *p)
{
}

TreeNode_t *GetOP(Tree_t *Tree, Token_t s[MAX_TOKENS], int *p)
{
    if (s[*p].type == OP && s[*p].data == (Operator_t)TERMINAL)
        return NULL;

    TreeNode_t *left  = NULL;

    if (s[*p].type == OP && s[*p].data == IF)
    {
        (*p)++;
        left = GetIF(Tree, s, p);
    }
    else 
        left = GetA(Tree, s, p);

    if (s[*p].type != OP || (Operator_t)s[*p].data != DUMMY)
        return SyntaxError(s, p, ";");

    (*p)++;
    
    TreeNode_t *Op = _DUMMY;
    Op->left = left;
    Op->right = GetOP(Tree, s, p);

    return Op;
}

TreeNode_t *GetIF(Tree_t *Tree, Token_t s[MAX_TOKENS], int *p)
{
    if (s[*p].type != OP && s[*p].data != OBR)
        return SyntaxError(s, p, "(");
    (*p)++;
    TreeNode_t *Condition = GetE(Tree, s, p);
    if (s[*p].type != OP && s[*p].data != OBR)
        return SyntaxError(s, p, ")");
    (*p)++;
    TreeNode_t *Operation = GetOP(Tree, s, p);

    return _IF(Condition, Operation);
}

TreeNode_t *GetA(Tree_t *Tree, Token_t s[MAX_TOKENS], int *p)
{
    TreeNode_t *var = GetV(Tree, s, p);
    if (s[*p].type != OP && s[*p].data != ASSIGN)
        return SyntaxError(s, p, "= after a variable name");
    (*p)++;
    TreeNode_t *expr = GetE(Tree, s, p);

    return _ASSIGN(var, expr);
}

TreeNode_t *GetE(Tree_t *Tree, Token_t s[MAX_TOKENS], int *p)
{
    TreeNode_t *val = GetT(Tree, s, p);

    while (s[*p].type == OP && (s[*p].data == ADD || s[*p].data == SUB))
    {
        Operator_t op = (Operator_t)s[*p].data;
        (*p)++;
        TreeNode_t *val2 = GetT(Tree, s, p);
        if(op == ADD)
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

TreeNode_t *GetT(Tree_t *Tree, Token_t s[MAX_TOKENS], int *p)
{
    TreeNode_t *val = GetD(Tree, s, p);

    while (s[*p].type == OP && (s[*p].data == MUL || s[*p].data == DIV))
    {
        Operator_t op = (Operator_t)s[*p].data;
        (*p)++;
        TreeNode_t *val2 = GetD(Tree, s, p);
        if (op == MUL)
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

TreeNode_t *GetD(Tree_t *Tree, Token_t s[MAX_TOKENS], int *p)
{
    TreeNode_t *val = GetP(Tree, s, p);
    while (s[*p].type == OP && s[*p].data == POW)
    {
        (*p)++;
        TreeNode_t *val2 = GetP(Tree, s, p);
        TreeNode_t *temp = _POW(val, val2);
        val = temp;
    }
    return val;
}

TreeNode_t *GetP(Tree_t *Tree, Token_t s[MAX_TOKENS], int *p)
{
    if (s[*p].type == OP && s[*p].data == OBR)
    {
        (*p)++;
        TreeNode_t *val = GetE(Tree, s, p);
        if (s[*p].type != OP || s[*p].data != CBR)
            return SyntaxError(s, p, ")");
        (*p)++;
        return val;
    }
    if (s[*p].type == VAR)
        return GetV(Tree, s, p);
    if (s[*p].type == NUM)
        return GetN(Tree, s, p);

    return SyntaxError(s, p, "a number or a variable");
}

TreeNode_t *GetN(Tree_t *Tree, Token_t s[MAX_TOKENS], int *p)
{
    if (s[*p].type != NUM)
        return SyntaxError(s, p, "a number");
    
    TreeElem_t val = s[*p].data;
    (*p)++;

    return _NUM(val);
}

TreeNode_t *GetV(Tree_t *Tree, Token_t s[MAX_TOKENS], int *p)
{
    if (s[*p].type != VAR)
        return SyntaxError(s, p, "a var");
    int var_num = s[*p].data;
    TreeNode_t *var_node = _VAR(var_num);
    Tree->VarList[var_num].address = var_num;
    (*p)++;

    return var_node;
}

// for lexer
    //sscanf(s + (*p), "%m[A-Za-z]%n", &var_name, &offset);
    //(*p) += offset;
    //var_num = HashString(s);

TreeNode_t *SyntaxError(Token_t s[MAX_TOKENS], int *p, const char *msg)
{
    //printf(RED "Syntax Error" RESET " detected %c at position %d\n", s[*p], *p);
    //printf("%s\n", s);
    for (int i = 0; i < *p; i++)
        printf(" ");
    printf(RED "^" RESET "\n");
    printf("Expected: " BRIGHT_GREEN "%s" RESET "\n", msg);

    return NULL;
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
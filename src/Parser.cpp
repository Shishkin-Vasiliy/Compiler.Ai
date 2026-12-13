#include "colors.h"
#include "Common.h"
#include "Tree.h"
#include "DSL.h"
#include "Tools.h"
#include "Parser.h"

TreeNode_t *GetG(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    TreeNode_t *root = GetString(Tree, t, ns, p);
    TreeNode_t *curr = root;

    while (t[*p].type != TERMINAL)
    {
        TreeNode_t *to_connect = GetString(Tree, t, ns, p);
        curr->right            = to_connect;
        curr                   = curr->right;
    }

    return curr;
}

TreeNode_t GetString(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    TreeNode_t *curr = NULL;
    TreeNode_t *left = NULL;

    switch (t[*p].type)
    {
        case KEYWORD:   left = GetKeyWord (Tree, t, ns, p); break;
        case NAME:      left = GetName    (Tree, t, ns, p); break;
        case NUM:
        case OP:
        case DIVIDER:
        case TERMINAL:
        default:        return NULL;
    }

    if (t[*p].type == DIVIDER)
    {
        curr = _DIVIDER;
        curr->left = left;
        (*p)++;
    }
    else
        return SyntaxError(t, ns, p, ";");

    return curr;
}

TreeNode_t *GetName (Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    if (t[*p + 1].type == OP && t[*p + 1].value.op == OBR)
        return GetFuncName(Tree, t, ns, p);
    else 
        return GetVarName(Tree, t, ns, p);
}

TreeNode_t *GetFuncName(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    (*p)++;

    TreeNode_t *curr = _NAME;
}

TreeNode_t *GetKeyWord (Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    TreeNode_t *curr = NULL;

    switch(t[*p].value.keyword)
    {
        case IF:      curr = GetIf       (Tree, t, ns, p);
        case WHILE:   curr = GetWhile    (Tree, t, ns, p);
        case FUNC:    curr = GetFuncInit (Tree, t, ns, p);
        default:
            ;
    }

    return curr;
}

TreeNode_t *GetOp(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    if (t[*p].type == TERMINAL)
        return NULL;

    TreeNode_t *left = GetAssign(Tree, t, ns, p);

    TreeNode_t *Op = _DIVIDER;
    Op->left = left;
    Op->right = GetOp(Tree, t, ns, p);

    return Op;
}

TreeNode_t *GetIf(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    if (t[*p].type != OP || t[*p].data != OBR)
        return SyntaxError(t, ns, p, "(");
    (*p)++;

    TreeNode_t *Condition = GetE(Tree, t, ns, p);

    if (t[*p].type != OP || t[*p].data != CBR)
        return SyntaxError(t, ns, p, ")");
    (*p)++;

    TreeNode_t *Operation = GetOp(Tree, t, ns, p);

    return _IF(Condition, Operation);
}

TreeNode_t *GetWhile(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    if (t[*p].type != OP || t[*p].data != OBR)
        return SyntaxError(t, ns, p, "(");
    (*p)++;

    TreeNode_t *Condition = GetE(Tree, t, ns, p);

    if (t[*p].type != OP || t[*p].data != CBR)
        return SyntaxError(t, ns, p, ")");
    (*p)++;

    TreeNode_t *Operation = GetOp(Tree, t, ns, p);

    return _WHILE(Condition, Operation);
}

TreeNode_t *GetAssign(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    TreeNode_t *var = GetV(Tree, t, ns, p);

    if (t[*p].type != OP || t[*p].data != ASSIGN)
        return SyntaxError(t, ns, p, "= after a variable name");
    (*p)++;

    TreeNode_t *expr = GetE(Tree, t, ns, p);

    if (t[*p].type != OP || (Operator_t)t[*p].data != DIVIDER)
        return SyntaxError(t, ns, p, ";");
    (*p)++;

    return _ASSIGN(var, expr);
}

TreeNode_t *GetE(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    TreeNode_t *val = GetT(Tree, t, ns, p);

    while (t[*p].type == OP && (t[*p].data == ADD || t[*p].data == SUB))
    {
        Operator_t op = (Operator_t)t[*p].data;
        (*p)++;
        TreeNode_t *val2 = GetT(Tree, t, ns, p);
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

TreeNode_t *GetT(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    TreeNode_t *val = GetD(Tree, t, ns, p);

    while (t[*p].type == OP && (t[*p].data == MUL || t[*p].data == DIV))
    {
        Operator_t op = (Operator_t)t[*p].data;
        (*p)++;
        TreeNode_t *val2 = GetD(Tree, t, ns, p);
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

TreeNode_t *GetD(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    TreeNode_t *val = GetP(Tree, t, ns, p);
    while (t[*p].type == OP && t[*p].data == POW)
    {
        (*p)++;
        TreeNode_t *val2 = GetP(Tree, t, ns, p);
        TreeNode_t *temp = _POW(val, val2);
        val = temp;
    }
    return val;
}

TreeNode_t *GetP(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    if (t[*p].type == OP && t[*p].data == OBR)
    {
        (*p)++;
        TreeNode_t *val = GetE(Tree, t, ns, p);
        if (t[*p].type != OP || t[*p].data != CBR)
            return SyntaxError(t, ns, p, ")");
        (*p)++;
        return val;
    }
    if (t[*p].type == VAR)
        return GetV(Tree, t, ns, p);
    if (t[*p].type == NUM)
        return GetN(Tree, t, ns, p);

    return SyntaxError(t, ns, p, "a number or a variable");
}

TreeNode_t *GetN(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    if (t[*p].type != NUM)
        return SyntaxError(t, ns, p, "a number");
    
    TreeElem_t val = t[*p].data;
    (*p)++;

    return _NUM(val);
}

TreeNode_t *GetV(Tree_t *Tree, Token_t t[], char *ns, int *p)
{
    if (t[*p].type != VAR)
        return SyntaxError(t, ns, p, "a var");
    int var_num = t[*p].data;
    TreeNode_t *var_node = _VAR(var_num);
    Tree->VarList[var_num].address = var_num;
    (*p)++;

    return var_node;
}

TreeNode_t *SyntaxError(Token_t t[], char *ns, int *p, const char *msg)
{
    int pos = t[*p].pos;
    printf(RED "Syntax Error:" RESET "\n");
    printf("%s\n", ns);
    for (int i = 0; i < pos; i++)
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
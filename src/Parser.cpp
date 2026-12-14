#include "colors.h"
#include "Common.h"
#include "Tree.h"
#include "DSL.h"
#include "Tools.h"
#include "Parser.h"

TreeNode_t *GetG(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *curr = GetString(NameTable, t, ns, p);
    TreeNode_t *root = curr;

    while (t[*p].type != TERMINAL)
    {
        TreeNode_t *to_connect = GetString(NameTable, t, ns, p);
        curr->right            = to_connect;
        curr                   = curr->right;
    }

    return root;
}

TreeNode_t *GetString(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *curr = NULL;
    TreeNode_t *left = GetStatement(NameTable, t, ns, p);

    curr       = _DIVIDER;
    curr->left = left;

    return curr;
}

TreeNode_t *GetStatement(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *curr = NULL;

    if (t[*p].type == KEYWORD)
        curr = GetKeyWord(NameTable, t, ns, p);
    else if (t[*p].type == NAME)
    {
        if (t[*p + 1].type == OP && t[*p + 1].value.op == OBR)
            curr = GetCall(NameTable, t, ns, p);
        else
            curr = GetAssign(NameTable, t, ns, p);
    }
    else
        return SyntaxError(t, ns, p, "keyword or name");

    return curr;
}

TreeNode_t *GetKeyWord (NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *curr = NULL;

    switch(t[*p].value.keyword)
    {
        case IF:      curr = GetIf       (NameTable, t, ns, p);
        case WHILE:   curr = GetWhile    (NameTable, t, ns, p);
        case FUNC:    curr = GetFuncInit (NameTable, t, ns, p);
        default:
            ;
    }

    return curr;
}

TreeNode_t *GetIf(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    (*p)++;

    if (t[*p].type != OP || t[*p].value.op != OBR)
        return SyntaxError(t, ns, p, "(");
    (*p)++;

    TreeNode_t *Condition = GetE(NameTable, t, ns, p);

    if (t[*p].type != OP || t[*p].value.op != CBR)
        return SyntaxError(t, ns, p, ")");
    (*p)++;

    TreeNode_t *Statement = GetStatement(NameTable, t, ns, p);

    TreeNode_t *Divider   = _DIVIDER;

    Divider->left = _IF(Condition, Statement);

    return Divider;
}

TreeNode_t *GetWhile(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    (*p)++;

    if (t[*p].type != OP || t[*p].value.op != OBR)
        return SyntaxError(t, ns, p, "(");
    (*p)++;

    TreeNode_t *Condition = GetE(NameTable, t, ns, p);

    if (t[*p].type != OP || t[*p].value.op != CBR)
        return SyntaxError(t, ns, p, ")");
    (*p)++;

    TreeNode_t *Statement = GetStatement(NameTable, t, ns, p);

    TreeNode_t *Divider   = _DIVIDER;

    Divider->left = _WHILE(Condition, Statement);

    return Divider;
}

TreeNode_t *GetCall(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *Name = GetName(NameTable, t, ns, p);

    if (t[*p].type != OP || t[*p].value.op != OBR)
        return SyntaxError(t, ns, p, "(");
    (*p)++;

    TreeNode_t *arg = GetE(NameTable, t, ns, p);

    if (t[*p].type != OP || t[*p].value.op != CBR)
        return SyntaxError(t, ns, p, ")");
    (*p)++;

    if (t[*p].type != DIVIDER)
        return SyntaxError(t, ns, p, ";");
    (*p)++;

    TreeNode_t *curr = name;

    curr->left = arg;

    return curr;
}

TreeNode_t *GetAssign(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *var = GetName(NameTable, t, ns, p);

    if (t[*p].type != OP || t[*p].data != ASSIGN)
        return SyntaxError(t, ns, p, "= after a variable name");
    (*p)++;

    TreeNode_t *expr = GetE(NameTable, t, ns, p);

    if (t[*p].type != OP || (Operator_t)t[*p].data != DIVIDER)
        return SyntaxError(t, ns, p, ";");
    (*p)++;

    return _ASSIGN(var, expr);
}

TreeNode_t *GetFunc(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *name = GetName(NameTable, t, ns, p);
    
    if (t[*p].type != OP || t[*p].value.op != OBR)
        return SyntaxError(t, ns, p, "(");
    (*p)++;

    TreeNode_t *arg = GetName(NameTable, t, ns, p);

    if (t[*p].type != OP || t[*p].value.op != CBR)
        return SyntaxError(t, ns, p, "(");
    (*p)++;

    TreeNode_t *statement = GetStatement(NameTable, t, ns, p);

    return _FUNC(arg, statement);
}

TreeNode_t *GetE(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *val = GetT(Tree, t, ns, p);

    while (t[*p].type == OP && (t[*p].value.op == ADD || t[*p].value.op == SUB))
    {
        Operator_t op = t[*p].value.op;
        (*p)++;
        TreeNode_t *val2 = GetT(NameTable, t, ns, p);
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

TreeNode_t *GetT(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *val = GetD(NameTable, t, ns, p);

    while (t[*p].type == OP && (t[*p].value.op == MUL || t[*p].value.op == DIV))
    {
        Operator_t op = t[*p].value.op;
        (*p)++;
        TreeNode_t *val2 = GetD(NameTable, t, ns, p);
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

TreeNode_t *GetD(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *val = GetP(NameTable, t, ns, p);
    while (t[*p].type == OP && t[*p].value.op == POW)
    {
        (*p)++;
        TreeNode_t *val2 = GetP(NameTable, t, ns, p);
        TreeNode_t *temp = _POW(val, val2);
        val = temp;
    }
    return val;
}

TreeNode_t *GetP(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    if (t[*p].type == OP && t[*p].value.op == OBR)
    {
        (*p)++;
        TreeNode_t *val = GetE(NameTable, t, ns, p);
        if (t[*p].type != OP || t[*p].value.op != CBR)
            return SyntaxError(t, ns, p, ")");
        (*p)++;
        return val;
    }
    if (t[*p].type == VAR)
        return GetV(NameTable, t, ns, p);
    if (t[*p].type == NUM)
        return GetN(NameTable, t, ns, p);

    return SyntaxError(t, ns, p, "a number or a variable");
}

TreeNode_t *GetN(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    if (t[*p].type != NUM)
        return SyntaxError(t, ns, p, "a number");
    
    TreeElem_t val = t[*p].value.num;
    (*p)++;

    return _NUM(val);
}

TreeNode_t *GetName(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    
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
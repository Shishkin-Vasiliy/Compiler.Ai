#include "colors.h"
#include "Common.h"
#include "Tree.h"
#include "Dump.h"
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

    return NewNode(DIVIDER, {}, left, NULL);
}

TreeNode_t *GetStatement(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *curr = NULL;

    if (t[*p].type == KEYWORD)
        curr = GetKeyWord(NameTable, t, ns, p);
    else if (t[*p].type == NAME)
    {
        if (t[*p + 1].type == OP && t[*p + 1].value.op == OBR)
        {
            curr = GetCall(NameTable, t, ns, p);
            if (t[*p].type != DIVIDER)
                return SyntaxError(t, ns, p, ";");
            (*p)++;
        }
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
        case IF:      
        case WHILE:
        {
            curr = GetIfOrWhile(NameTable, t, ns, p);
            break;
        } 
            
        case FUNC:
        {
            curr = GetFunc(NameTable, t, ns, p);
            break;
        }
        
        case RETURN:
        {
            curr = GetReturn(NameTable, t, ns, p);
            break;
        }
        default:
            ;
    }

    return curr;
}

TreeNode_t *GetIfOrWhile(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    (*p)++;

    KeyWord_t keyword               = t[*p - 1].value.keyword;
    TreeNode_t *curr                = NULL;
    TreeNode_t *statement_to_return = NULL;

    if (t[*p].type != OP || t[*p].value.op != OBR)
        return SyntaxError(t, ns, p, "(");
    (*p)++;

    TreeNode_t *Condition = GetE(NameTable, t, ns, p);

    if (t[*p].type != OP || t[*p].value.op != CBR)
        return SyntaxError(t, ns, p, ")");
    (*p)++;

    if (t[*p].type == OP && t[*p].value.op == FOBR)
    {
        (*p)++;
        curr                = GetString(NameTable, t, ns, p);
        statement_to_return = curr;
        while (t[*p].type != OP || t[*p].value.op != FCBR)
        {
            TreeNode_t *to_connect = GetString(NameTable, t, ns, p);
            curr->right            = to_connect;
            curr                   = curr->right; 
        }
        (*p)++;
    }
    else
        statement_to_return = GetString(NameTable, t, ns, p);

    return NewNode(KEYWORD, {.keyword = keyword}, Condition, statement_to_return);
}

TreeNode_t *GetCall(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *name = GetName(NameTable, t, ns, p);

    if (t[*p].type != OP || t[*p].value.op != OBR)
        return SyntaxError(t, ns, p, "(");
    (*p)++;

    TreeNode_t *param         = GetParamCall(NameTable, t, ns, p);
    TreeNode_t *left_to_name  = param;
 
    while (t[*p].type != OP || t[*p].value.op != CBR)
    {
        (*p)++;      // skip ','
        TreeNode_t *to_connect = GetParamCall(NameTable, t, ns, p);
        param->right           = to_connect;
        param                  = param->right;
    }
    (*p)++;         // skip ')'

    TreeNode_t *curr = name;

    curr->left = left_to_name;

    return curr;
}

TreeNode_t *GetAssign(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *var = GetName(NameTable, t, ns, p);

    if (t[*p].type != OP || t[*p].value.op != ASSIGN)
        return SyntaxError(t, ns, p, "= after a variable name");
    (*p)++;

    TreeNode_t *expr = GetE(NameTable, t, ns, p);

    if (t[*p].type != DIVIDER)
        return SyntaxError(t, ns, p, ";");
    (*p)++;

    return NewNode(OP, {.op = ASSIGN}, var, expr);
}

TreeNode_t *GetFunc(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    (*p)++;   // skip keyword func

    TreeNode_t *name = GetName(NameTable, t, ns, p);
    
    if (t[*p].type != OP || t[*p].value.op != OBR)
        return SyntaxError(t, ns, p, "(");
    (*p)++;

    TreeNode_t *param         = GetParamInit(NameTable, t, ns, p);
    TreeNode_t *left_to_name  = param;

    while (t[*p].type != OP || t[*p].value.op != CBR)
    {
        (*p)++;      // skip ','
        TreeNode_t *to_connect = GetParamInit(NameTable, t, ns, p);
        param->right           = to_connect;
        param                  = param->right;
    }
    (*p)++;         // skip ')'

    if (t[*p].type != OP || t[*p].value.op != FOBR)
        return SyntaxError(t, ns, p, "{");
    (*p)++;

    TreeNode_t *curr            = GetString(NameTable, t, ns, p);
    TreeNode_t *right_to_name   = curr;

    while (t[*p].type != OP || t[*p].value.op != FCBR)
    {
        TreeNode_t *to_connect = GetString(NameTable, t, ns, p);
        curr->right            = to_connect;
        curr                   = curr->right; 
    }
    (*p)++;

    name->left  = left_to_name;
    name->right = right_to_name; 

    return name;
}

TreeNode_t *GetReturn(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *ret_node = NewNode(KEYWORD, {.keyword = RETURN}, NULL, NULL);
    (*p)++;

    if (t[*p].type == OP && t[*p].value.op == OBR)
        (*p)++;

    ret_node->left = GetE(NameTable, t, ns, p);

    if (t[*p].type == OP && t[*p].value.op == CBR)
        (*p)++;

    if (t[*p].type != DIVIDER)
        return SyntaxError(t, ns, p, ";");
    (*p)++;

    return ret_node;
}

TreeNode_t *GetParamInit(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    if (t[*p].type == OP && t[*p].value.op == CBR)
        return NewNode(COMA, {}, NULL, NULL);
    TreeNode_t *left = GetName(NameTable, t, ns, p);
    return NewNode(COMA, {}, left, NULL);
}

TreeNode_t *GetParamCall(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    if (t[*p].type == OP && t[*p].value.op == CBR)
        return NewNode(COMA, {}, NULL, NULL);
    TreeNode_t *left = GetE(NameTable, t, ns, p);
    return NewNode(COMA, {}, left, NULL);
}

TreeNode_t *GetE(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *val = GetT(NameTable, t, ns, p);

    while (t[*p].type == OP && (t[*p].value.op == ADD || t[*p].value.op == SUB))
    {
        Operator_t op = t[*p].value.op;
        (*p)++;
        TreeNode_t *val2 = GetT(NameTable, t, ns, p);
        TreeNode_t *temp = NewNode(OP, {.op = op}, val, val2);
        val = temp;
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
        TreeNode_t *temp = NewNode(OP, {.op = op}, val, val2);
        val = temp;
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
        TreeNode_t *temp = NewNode(OP, {.op = POW}, val, val2);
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
    else if (t[*p].type == NAME && (t[*p + 1].type != OP || t[*p + 1].value.op != OBR))
        return GetName(NameTable, t, ns, p);
    else if (t[*p].type == NAME && t[*p + 1].type == OP && t[*p + 1].value.op == OBR)
        return GetCall(NameTable, t, ns, p);
    else if (t[*p].type == NUM)
        return GetN(NameTable, t, ns, p);

    return SyntaxError(t, ns, p, "a number or a variable");
}

TreeNode_t *GetN(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    if (t[*p].type != NUM)
        return SyntaxError(t, ns, p, "a number");
    
    TreeElem_t num = t[*p].value.num;
    (*p)++;

    return NewNode(NUM, {.num = num}, NULL, NULL);
}

TreeNode_t *GetName(NameTable_t *NameTable, Token_t t[], char *ns, int *p)
{
    TreeNode_t *curr = NewNode(NAME, {}, NULL, NULL);

    curr->value.name.name = strdup(t[*p].value.name.name);  /// free me 

    int func_index = -1;
    int var_index  = -1;

    printf("from getname: %s\n", t[*p].value.name.name);

    if (t[*p + 1].type == OP && t[*p + 1].value.op == OBR)
    {
        if ((func_index = FindFuncInTable(t[*p].value.name.name, NameTable)) == -1)
        {
            NameTable->Funcs->FuncTable[NameTable->Funcs->size].name = strdup(t[*p].value.name.name);
            curr->value.name.type  = FuncName;
            curr->value.name.index = NameTable->Funcs->size++;
        }
        else 
        {
            curr->value.name.type  = FuncName;
            curr->value.name.index = func_index;
        }
    }
    else 
    {
        t[*p].value.name.type = VarName;
        if ((var_index = FindVarInTable(t[*p].value.name.name, NameTable)) == -1)
        {
            assert(t[*p].value.name.name);

            NameTable->Vars->VarTable[NameTable->Vars->size].name = strdup(t[*p].value.name.name);
            curr->value.name.type  = VarName;
            curr->value.name.index = NameTable->Vars->size++;
        }
        else
        {
            curr->value.name.type  = VarName;
            curr->value.name.index = var_index;
        }
    }

    (*p)++;

    return curr;
}

TreeNode_t *SyntaxError(Token_t t[], char *ns, int *p, const char *msg)
{
    /*
    int pos = t[*p].pos;
    printf(RED "Syntax Error:" RESET "\n");
    printf("%s\n", ns);
    for (int i = 0; i < pos; i++)
        printf(" ");
    printf(RED "^" RESET "\n");
    printf("Expected: " BRIGHT_GREEN "%s" RESET "\n", msg);
    */

    return NULL;
}

/*
TreeNode_t *GetF(char *s, int *p)
{
    int mantisse_sign = 1;
    double mantisse   = 0;
    double exponent   = 1;

    if (s[*p] == '+')
    {
        mantisse_sign = 1;
        (*p)++;
    }
    else if (s[*p] == '-')
    {
        mantisse_sign = -1;
        (*p)++;
    }

    double integer_part = GetN(s, p);
    mantisse = integer_part;
    
    if (s[*p] == '.')
    {
        (*p)++;
        int fract_digit_count = 0;
        double fract_part_power  = 0;
        int curr_p = *p;
        double fract_part = GetN();

        if (*p == curr_p)
            return SyntaxError(s, p, "Number");

        fract_digit_count = *p - curr_p;

        fract_part_power  = pow(10, fract_digit_count);

        mantisse = ((integer_part * fract_part_power + fract_part) / fract_part_power);
    }

    if (s[*p] == 'e' || s[*p] == 'E')
    {
        (*p)++;
        int exponent_sign = 1;

        if (s[*p] == '+')
        {
            exponent_sign = 1;
            (*p)++;
        }
        else if (s[*p] == '-')
        {
            exponent_sign = -1;
            (*p)++;
        }

        double exponent_power = GetN(s, p);

        exponent = pow(10, exponent_sign * exponent_power);
    }

    return mantisse_sign * mantisse * exponent;
}
*/
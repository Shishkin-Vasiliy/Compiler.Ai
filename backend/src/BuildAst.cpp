#include "Common.h"
#include "Tree.h"
#include "Tools.h"
#include "BuildAst.h"

TreeNode_t *BuildAst(Tree_t *Tree, TreeNode_t *Curr, char **buf)
{
    assert(Tree);

    char data[DATA_SIZE] = {};
    size_t len = 0;
    int num_elems = 0;

    if (**buf == '(')
    {
        Curr = NewNode(UNKNOWN_TYPE, {}, NULL, NULL);
        if (!Tree->root)
            Tree->root = Curr;
        (*buf)++; 
    }

    num_elems = sscanf(*buf, "%[^()]", data);
    if (num_elems == 1)
    {
        len = strlen(data);
        (*buf) += len;
        // функция записи данных из строки в узел
        if (isdigit(data[0]))
            MakeNumNode(Curr, data);
        else if (data[0] == ';')
            MakeDividerNode(Curr, data);
        else if (data[0] == ',')
            MakeComaNode(Curr, data);
        else if (IsMathOp(data[0]))
            MakeOpNode(Curr, data);
        else 
            MakeNameNode(Curr, data);
    }
    else
    {
        (*buf)++;
        return NULL;
    }

    if (**buf == '(')
        Curr->left = BuildAst(Tree, Curr->left, buf);

    if (**buf == ')')
    {
        (*buf)++;
        return Curr;
    }

    if (**buf == '(')
        Curr->right = BuildAst(Tree, Curr->right, buf);

    if (**buf == ')')
    {
        (*buf)++;
        return Curr;
    }
    //PrintNode(Curr);

    return Curr;
}

void MakeNumNode(TreeNode_t *Curr, char *data)
{
    assert(Curr);

    Curr->type  = NUM;
    char *start = data;
    char *end   = start;
    TreeElem_t num = strtod(start, &end);
    if (start == end)
        return;
    Curr->value.num = num;
}

void MakeDividerNode(TreeNode_t *Curr, char *data)
{
    assert(Curr);
    
    Curr->type = DIVIDER;
}

void MakeComaNode(TreeNode_t *Curr, char *data)
{
    assert(Curr);

    Curr->type = COMA;
}

void MakeOpNode(TreeNode_t *Curr, char *data)
{
    assert(Curr);

    Curr->type = OP;

    switch(data[0])
    {
        case '+': Curr->value.op = ADD;    break;
        case '-': Curr->value.op = SUB;    break;
        case '*': Curr->value.op = MUL;    break;
        case '/': Curr->value.op = DIV;    break;
        case '^': Curr->value.op = POW;    break;
        case '=': Curr->value.op = ASSIGN; break;
        default : printf("idi nahui\n");
    }
}

// можно сделать два прохода по дереву, сначала мы его строим, затем делаем второй проход по построенному дереву
// для того чтобы задать нужные типы именным узлам, потому что при первичном построении невозможно адекватно определить
// является узел переменной или именем функции, а на втором проходе, можно посмотреть на левого и правого соседа - 
// - у функции слева будет узел COMA (запятая)
void MakeNameNode(TreeNode_t *Curr, char *data)
{
    assert(Curr);

    Curr->type            = NAME;
    Curr->value.name.name = strdup(data);
}

void GetFuncTable(NameTable_t *NameTable, char **func_buf)
{
    char buf[DATA_SIZE] = {};

    for (int i = 0; **func_buf != '\0'; i++)
    {
        int offset = 0;
        sscanf(*func_buf, "%s%n", buf, &offset);
        printf("<%s>\n", buf);
        (*func_buf) += offset;

        NameTable->Funcs->FuncTable[i].name = strdup(buf);
        NameTable->Funcs->size++;
    }
}

void GetVarTable(NameTable_t *NameTable, char **var_buf)
{
    char buf[DATA_SIZE] = {};

    for (int i = 0; **var_buf != '\0'; i++)
    {
        int offset = 0;
        sscanf(*var_buf, "%s%n", buf, &offset);
        (*var_buf) += offset;
        printf("<%s>\n", buf);

        NameTable->Vars->VarTable[i].name = strdup(buf);
        NameTable->Vars->size++;
    }
}
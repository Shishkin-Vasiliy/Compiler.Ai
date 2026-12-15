#include "Common.h"
#include "Dump.h"
#include "Tools.h"
#include "Tree.h"

TreeNode_t *NewNode(Type_t type, Value_t value, TreeNode_t *left, TreeNode_t *right)
{
    TreeNode_t *Node = (TreeNode_t *)calloc(1, sizeof(TreeNode_t));
    if (Node)
    {
        Node->type  = type;
        Node->value = value;
        Node->left  = left;
        Node->right = right;
    }
    return Node;
}

TreeErr_t TreeDtor(Tree_t *Tree)
{
    return TreeFree(Tree->root);
}

TreeErr_t TreeFree(TreeNode_t *Curr)
{
    if (!Curr)
        return BAD_PTR;

    if (Curr->left)
        TreeFree(Curr->left);
    if (Curr->right)
        TreeFree(Curr->right);

    if (Curr->type == NAME && Curr->value.name.name != NULL)
    {
        free(Curr->value.name.name);
        Curr->value.name.name = NULL;
    }
    free(Curr);

    return TREE_OK;
}

TreeNode_t *Copy(TreeNode_t *Curr)
{
    if (!Curr->left && !Curr->right)
        return NewNode(Curr->type, Curr->value, NULL, NULL);

    TreeNode_t *Copy_left  = NULL;
    TreeNode_t *Copy_right = NULL;

    if (Curr->left)
        Copy_left  = Copy(Curr->left);
    if (Curr->right)
        Copy_right = Copy(Curr->right);

    return NewNode(Curr->type, Curr->value, Copy_left, Copy_right);
}

void PrintPreOrder(NameTable_t *NameTable, TreeNode_t *Node)
{
    if (!Node)
        return;

    printf("(");

    switch(Node->type)
    {
        case OP:
        {
            switch(Node->value.op)
            {
                case ADD:    printf("+");    break;
                case SUB:    printf("-");    break;
                case MUL:    printf("*");    break;
                case DIV:    printf("/");    break;
                case POW:    printf("^");    break;
                case ASSIGN: printf("=");    break;
                case OBR:    printf("(");    break;
                case CBR:    printf(")");    break;
                case FOBR:   printf("{");    break;
                case FCBR:   printf("}");    break;
                default: ;
            }
            break;
        }
        case KEYWORD:
        {
            switch(Node->value.keyword)
            {
                case IF:    printf("if");    break;
                case WHILE: printf("while"); break;
                case FUNC:  printf("func");  break;
                default:    ;
            }
            break;
        }
        case NAME:
        {
            if (Node->value.name.type == FuncName)
                printf("%s", NameTable->Funcs->FuncTable[Node->value.name.index].name);
            else
                printf("%s", NameTable->Vars->VarTable[Node->value.name.index].name);
            break;
        }
        case NUM:
            printf("%lg", Node->value.num);
            break;

        case COMA:
            printf(",");
            break;

        case DIVIDER:
            printf(";");
            break;
            
        default: ;
    }

    if (Node->left)
        PrintPreOrder(NameTable, Node->left);
    else if (Node->left == NULL && Node->right != NULL)
        printf("()");
    if (Node->right)
        PrintPreOrder(NameTable, Node->right);
    else if (Node->right == NULL && Node->left != NULL)
        printf("()");

    printf(")");
}
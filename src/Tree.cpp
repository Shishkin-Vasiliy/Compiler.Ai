#include "Common.h"
#include "DSL.h"
#include "Tools.h"
#include "Tree.h"

TreeNode_t *NewNode(Type_t type, TreeElem_t data, TreeNode_t *left, TreeNode_t *right)
{
    TreeNode_t *Node = (TreeNode_t *)calloc(1, sizeof(TreeNode_t));
    if (Node)
    {
        Node->type = type;
        Node->data = data;
        Node->left = left;
        Node->right = right;
    }
    return Node;
}

TreeErr_t TreeDtor(Tree_t *Tree)
{
    for (int i = 0; i < MAX_VARS; i++)
    {
        free(Tree->VarList[i].name);
        Tree->VarList[i].name = NULL;
    }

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

    free(Curr);

    return TREE_OK;
}

TreeNode_t *Copy(TreeNode_t *Curr)
{
    if (!Curr->left && !Curr->right)
        return NewNode(Curr->type, Curr->data, NULL, NULL);

    TreeNode_t *Copy_left  = NULL;
    TreeNode_t *Copy_right = NULL;

    if (Curr->left)
        Copy_left  = Copy(Curr->left);
    if (Curr->right)
        Copy_right = Copy(Curr->right);

    return NewNode(Curr->type, Curr->data, Copy_left, Copy_right);
}

void PrintTree(TreeNode_t *Curr)
{
    
    if (Curr->left)
        PrintTree(Curr->left);

    printf("address = %p\n", Curr);
    printf("type = %d\n", Curr->type);
    printf("data = %lg\n", Curr->data);
    printf("left = %p\n", Curr->left);
    printf("right = %p\n\n", Curr->right);

    if (Curr->right)
        PrintTree(Curr->right);
}
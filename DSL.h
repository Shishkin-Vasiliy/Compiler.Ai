#ifndef DSL_H
#define DSL_H

#include "Common.h"

/*
#define _NUM(num)              NewNode(NUM, t[*p].value.num, NULL, NULL)
#define _NAME                  NewNode(NAME, t[*p].value.name.index, NULL, NULL)
#define _ADD(left, right)      NewNode(OP, ADD, left, right)
#define _SUB(left, right)      NewNode(OP, SUB, left, right)
#define _MUL(left, right)      NewNode(OP, MUL, left, right)
#define _DIV(left, right)      NewNode(OP, DIV, left, right)
#define _POW(left, right)      NewNode(OP, POW, left, right)
#define _SIN(left)             NewNode(OP, SIN, left, NULL) 
#define _COS(left)             NewNode(OP, COS, left, NULL)
#define _LOG(left)             NewNode(OP, LOG, left, NULL)
#define _ASSIGN(left, right)   NewNode(OP, ASSIGN, left, right)
#define _IF(left, right)       NewNode(KEYWORD, IF, left, right)
#define _WHILE(left, right)    NewNode(KEYWORD, WHILE, left, right)
#define _FUNC(arg, statement)  NewNode(KEYWORD, FUNC, arg, statement)
#define _DIVIDER               NewNode(DIVIDER, 0, NULL, NULL)
*/

#define _MAKE_NODE                 NewNode(t[*p].type, t[*p].value, NULL, NULL)
#define _MAKE_NODE_LR(left, right) NewNode(t[*p].type, t[*p].value, left, right)

#define _IFISLEFT(val)  if (Curr->left->type == NUM && DblCmp(Curr->left->data, (val)) == 0)
#define _IFISRIGHT(val) if (Curr->right->type == NUM && DblCmp(Curr->right->data, (val)) == 0)

#define _ELIM_LEFT_IDENTITY             \
do                                      \
{                                       \
    TempRight = Curr->right;            \
    Curr->type = TempRight->type;       \
    Curr->data = TempRight->data;       \
    free(Curr->left);                   \
    Curr->left  = TempRight->left;      \
    Curr->right = TempRight->right;     \
    free(TempRight);                    \
    is_tree_changing = TREE_IS_CHANGING;\
} while(0)

#define _ELIM_RIGHT_IDENTITY            \
do                                      \
{                                       \
    TempLeft = Curr->left;              \
    Curr->type = TempLeft->type;        \
    Curr->data = TempLeft->data;        \
    free(Curr->right);                  \
    Curr->left  = TempLeft->left;       \
    Curr->right = TempLeft->right;      \
    free(TempLeft);                     \
    is_tree_changing = TREE_IS_CHANGING;\
} while(0)

#define _ELIM_KILLER_NODE               \
do                                      \
{                                       \
    Curr->type = NUM;                   \
    Curr->data = 0;                     \
    if (Curr->left)                     \
        TreeFree(Curr->left);           \
    if (Curr->right)                    \
        TreeFree(Curr->right);          \
    Curr->left  = NULL;                 \
    Curr->right = NULL;                 \
    is_tree_changing = TREE_IS_CHANGING;\
} while(0)

void dot_NUM      (TreeNode_t *Curr, FILE *fp);
void dot_ADD      (TreeNode_t *Curr, FILE *fp);
void dot_SUB      (TreeNode_t *Curr, FILE *fp);
void dot_MUL      (TreeNode_t *Curr, FILE *fp);
void dot_DIV      (TreeNode_t *Curr, FILE *fp);
void dot_POW      (TreeNode_t *Curr, FILE *fp);
void dot_ASSIGN   (TreeNode_t *Curr, FILE *fp);
void dot_IF       (TreeNode_t *Curr, FILE *fp);
void dot_WHILE    (TreeNode_t *Curr, FILE *fp);
void dot_FUNC     (TreeNode_t *Curr, FILE *fp);
void dot_DIVIDER  (TreeNode_t *Curr, FILE *fp);
void dot_COMA     (TreeNode_t *Curr, FILE *fp);
void dot_NAME     (NameTable_t *NameTable, TreeNode_t *Curr, FILE *fp);

#endif
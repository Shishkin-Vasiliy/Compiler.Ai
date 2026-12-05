#ifndef PARSING_H
#define PARSING_H

#include "Tree.h"

TreeNode_t *GetG (Tree_t *Tree, char *s, int *p);
TreeNode_t *GetOP(Tree_t *Tree, char *s, int *p);
TreeNode_t *GetIF(Tree_t *Tree, char *s, int *p);
TreeNode_t *GetA (Tree_t *Tree, char *s, int *p);
TreeNode_t *GetE (Tree_t *Tree, char *s, int *p);
TreeNode_t *GetT (Tree_t *Tree, char *s, int *p);
TreeNode_t *GetD (Tree_t *Tree, char *s, int *p);
TreeNode_t *GetP (Tree_t *Tree, char *s, int *p);
TreeNode_t *GetF (Tree_t *Tree, char *s, int *p);
TreeNode_t *GetN (Tree_t *Tree, char *s, int *p);
TreeNode_t *GetV (Tree_t *Tree, char *s, int *p);

TreeNode_t *SyntaxError(char *s, int *p, const char *msg);

#endif
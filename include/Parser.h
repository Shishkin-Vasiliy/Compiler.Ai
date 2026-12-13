#ifndef PARSER_H
#define PARSER_H

#include "Tree.h"

TreeNode_t *GetG     (Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetString(Tree_t *Tree, Token_t t[], char *ns, int *p);
TreeNode_t *GetFunc  (Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetOp    (Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetIf    (Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetWhile (Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetAssign(Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetE     (Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetT     (Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetD     (Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetP     (Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetF     (Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetN     (Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetV     (Tree_t *Tree, Token_t t[MAX_TOKENS], char *ns, int *p);

TreeNode_t *SyntaxError(Token_t t[MAX_TOKENS], char *ns, int *p, const char *msg);

#endif
#ifndef PARSER_H
#define PARSER_H

#include "Tree.h"

TreeNode_t *GetG     (NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetString(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetFunc  (NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetOp    (NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetIf    (NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetWhile (NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetAssign(NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetE     (NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetT     (NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetD     (NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetP     (NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetF     (NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetN     (NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);
TreeNode_t *GetV     (NameTable_t *NameTable, Token_t t[MAX_TOKENS], char *ns, int *p);

TreeNode_t *SyntaxError(Token_t t[MAX_TOKENS], char *ns, int *p, const char *msg);

#endif
#ifndef PARSER_H
#define PARSER_H

#include "Tree.h"

TreeNode_t *GetG(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetString(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetStatement(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetKeyWord (NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetIfOrWhile(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetCall(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetAssign(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetFunc(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetParamInit(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetParamCall(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetE(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetT(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetD(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetP(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetN(NameTable_t *NameTable, Token_t t[], char *ns, int *p);
TreeNode_t *GetName(NameTable_t *NameTable, Token_t t[], char *ns, int *p);

int IsInVarTable(char *name, NameTable_t *NameTable);
int IsInFuncTable(char *name, NameTable_t *NameTable);

TreeNode_t *SyntaxError(Token_t t[MAX_TOKENS], char *ns, int *p, const char *msg);

#endif
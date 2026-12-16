#ifndef TOOLS_H
#define TOOLS_H

#include "Common.h"

ssize_t GetFileSize(const char *file_name);
size_t ReadFromFile(char **buf, const char *file_name);
int ClearBuf(void);
void SlowPrintf(const char *fmt, ...);
int DblCmp(TreeElem_t a, TreeElem_t b);
int HashString(char *s);
int IsMathOp(char ch);
//void PrintTree(Tree_t *Tree, TreeNode_t *Curr);
void PrintNode(TreeNode_t *Curr);
int FindVarInTable(char *name, NameTable_t *NameTable);
int FindFuncInTable(char *name, NameTable_t *NameTable);
int FindGlobalVarInTable(char *name, NameTable_t *NameTable);

#endif
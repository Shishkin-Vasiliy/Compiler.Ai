#ifndef BUILDAST_H
#define BUILDAST_H

void GetFuncTable(NameTable_t *NameTable, char **func_buf);
void GetVarTable(NameTable_t *NameTable, char **var_buf);
void SetVarFuncTypes(NameTable_t *NameTable, TreeNode_t *Curr);

TreeNode_t *AstCtor(Tree_t *Tree, char **buf);
TreeNode_t *BuildAst(Tree_t *Tree, TreeNode_t *Curr, char **buf);
void MakeNumNode(TreeNode_t *Curr, char *data);
void MakeDividerNode(TreeNode_t *Curr, char *data);
void MakeComaNode(TreeNode_t *Curr, char *data);
void MakeOpNode(TreeNode_t *Curr, char *data);
void MakeKeyWordNode(TreeNode_t *Curr, char *data);
void MakeNameNode(TreeNode_t *Curr, char *data);
int FindKeyWordInTable(char *data);

#endif
#ifndef BUILDAST_H
#define BUILDAST_H

void GetFuncTable(NameTable_t *NameTable, char **func_buf);
void GetVarTable(NameTable_t *NameTable, char **var_buf);

TreeNode_t *BuildAst(Tree_t *Tree, TreeNode_t *Curr, char **buf);
void MakeNumNode(TreeNode_t *Curr, char *data);
void MakeDividerNode(TreeNode_t *Curr, char *data);
void MakeComaNode(TreeNode_t *Curr, char *data);
void MakeOpNode(TreeNode_t *Curr, char *data);
void MakeNameNode(TreeNode_t *Curr, char *data);

#endif
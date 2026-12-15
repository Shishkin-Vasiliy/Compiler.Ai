#ifndef TREE_H
#define TREE_H

#include "Common.h"

TreeErr_t TreeDtor(Tree_t *Tree);
TreeErr_t TreeFree(TreeNode_t *Curr);
TreeNode_t *NewNode(Type_t type, Value_t value, TreeNode_t *left, TreeNode_t *right);
TreeNode_t *Copy(TreeNode_t *Curr);

int LogInit(TreeLogCtx_t *TreeLogCtx);
int LogDeinit(TreeLogCtx_t *TreeLogCtx);

int TreeDump(Tree_t *Tree, TreeLogCtx_t *TreeLogCtx);
void ConstructDot(Tree_t *Tree, FILE *fp);
void DescribeTree(Tree_t *Tree, TreeNode_t *Curr, FILE *fp);
void DescribeNodes(Tree_t *Tree, TreeNode_t *Curr, FILE *fp);
void DescribeEdges(Tree_t *Tree, TreeNode_t *Curr, FILE *fp);

void PrintPreOrder(NameTable_t *NameTable, TreeNode_t *Node);
void WriteAstToFile(NameTable_t *NameTable, TreeNode_t *Node, FILE *fp);

#endif
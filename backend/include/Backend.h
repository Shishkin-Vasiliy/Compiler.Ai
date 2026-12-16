#ifndef BACKEND_H
#define BACKEND_H

void TranslateToAsm(Tree_t *Tree);
void GetFuncsInfo(Tree_t *Tree, TreeNode_t *Curr, int func_index);
void TranslateInstructs(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index);
void TranslateFuncs(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index);
int FindGlobalVar(Tree_t *Tree, TreeNode_t *Curr);
int FindLocalVar(Tree_t *Tree, TreeNode_t *Curr);

#endif
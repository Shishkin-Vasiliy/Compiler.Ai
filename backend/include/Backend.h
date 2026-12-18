#ifndef BACKEND_H
#define BACKEND_H

const int GLOBAL_VARS_ZONE = 1000;

#define NOT_INTO_FUNC (-1)
#define CURR_VARS   (Tree->NameTable->Funcs->FuncTable[func_index].Vars)
#define GLOBAL_VARS (Tree->NameTable->GlobalVars)
#define FUNCS       (Tree->NameTable->Funcs)

void TranslateToAsm(Tree_t *Tree);
void GetFuncsInfo(Tree_t *Tree, TreeNode_t *Curr, int func_index);
void TranslateInstructs(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index);
void TranslateFuncs(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index);
int FindGlobalVar(Tree_t *Tree, TreeNode_t *Curr);
int FindLocalVar(Tree_t *Tree, TreeNode_t *Curr, int func_index);
void FreeLocalVarTable(Tree_t *Tree, int func_index);
void FreeGlobalVarTable(Tree_t *Tree);
void FreeFuncTable(Tree_t *Tree);
void FreeVarTable(Tree_t *Tree);

#endif
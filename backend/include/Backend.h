#ifndef BACKEND_H
#define BACKEND_H

const int GLOBAL_VARS_ZONE = 500;

#define NOT_INTO_FUNC (-1)
#define INTO_CALL (-2)
#define CURR_VARS   (Tree->NameTable->Funcs->FuncTable[func_index].Vars)
#define GLOBAL_VARS (Tree->NameTable->GlobalVars)
#define FUNCS       (Tree->NameTable->Funcs)

void TranslateToAsm(Tree_t *Tree);
void GetFuncsInfo(Tree_t *Tree, TreeNode_t *Curr, int func_index);
void TranslateInstructs(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void TranslateFuncs(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);

int FindGlobalVar(Tree_t *Tree, TreeNode_t *Curr);
int FindLocalVar(Tree_t *Tree, TreeNode_t *Curr, int func_index);
void FreeLocalVarTable(Tree_t *Tree, int func_index);
void FreeGlobalVarTable(Tree_t *Tree);
void FreeFuncTable(Tree_t *Tree);
void FreeVarTable(Tree_t *Tree);

void InstructTranslateAdd(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void InstructTranslateSub(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void InstructTranslateMul(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void InstructTranslateDiv(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void InstructTranslateAssign(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void InstructTranslateNum(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void InstructTranslateDivider(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void InstructTranslateIf(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void InstructTranslateWhile(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void InstructTranslateVar(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void InstructTranslateCall(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void InstructTranslateComa(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx, int *curr_param_num);

void FuncsTranslateAdd(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void FuncsTranslateSub(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void FuncsTranslateMul(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void FuncsTranslateDiv(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void FuncsTranslateAssign(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void FuncsTranslateNum(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void FuncsTranslateDivider(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void FuncsTranslateIf(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void FuncsTranslateWhile(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelLabelCountCtx);
void FuncsTranslateReturn(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void FuncsTranslateLocal(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void FuncsTranslateCall(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void FuncsTranslateFunc(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx);
void FuncsTranslateComa(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx, int *curr_param_num);

#endif
#include "Common.h"
#include "Tree.h"
#include "Tools.h"
#include "BuildAst.h"
#include "Backend.h"

void TranslateToAsm(Tree_t *Tree)
{
    FILE *asm_fp = fopen("listing.asm", "w");

    fprintf(asm_fp, "PUSH 0\n");
    fprintf(asm_fp, "POP RBX\n");
    fprintf(asm_fp, "PUSH 0\n");
    fprintf(asm_fp, "POP RDX\n");
    
    GetFuncsInfo(Tree, Tree->root, NOT_INTO_FUNC);

    LabelCountCtx_t LabelCountCtx = {};

    TranslateInstructs(Tree, Tree->root, asm_fp, NOT_INTO_FUNC, &LabelCountCtx);

    fprintf(asm_fp, "PUSH RAX\n");
    fprintf(asm_fp, "OUT\n");
    fprintf(asm_fp, "HLT\n\n");

    TranslateFuncs(Tree, Tree->root, asm_fp, NOT_INTO_FUNC, &LabelCountCtx);

    fclose(asm_fp);
}

void GetFuncsInfo(Tree_t *Tree, TreeNode_t *Curr, int func_index)
{
    switch(Curr->type)
    {
        case NAME:
        {
            if (Curr->value.name.type == FuncName && Curr->right != NULL)
            {
                GetFuncsInfo(Tree, Curr->left, Curr->value.name.index);
                GetFuncsInfo(Tree, Curr->right, Curr->value.name.index);
                return;
            }
            else if (Curr->value.name.type == FuncName && Curr->right == NULL)
            {
                GetFuncsInfo(Tree, Curr->left, func_index);
                return;
            }
            else if (Curr->value.name.type == VarName)
            {
                if (func_index == NOT_INTO_FUNC)
                {
                    int is_in_global_table = FindGlobalVar(Tree, Curr);
                    if (is_in_global_table == -1)
                    {
                        GLOBAL_VARS->VarTable[GLOBAL_VARS->size].name = strdup(Curr->value.name.name);
                        GLOBAL_VARS->size++;
                    }
                    return;
                }
                else
                {
                    int is_in_var_table = FindLocalVar(Tree, Curr, func_index);
                    if (is_in_var_table == -1)
                    {
                        CURR_VARS->VarTable[CURR_VARS->size].offset = CURR_VARS->size;
                        CURR_VARS->VarTable[CURR_VARS->size].name   = strdup(Curr->value.name.name);
                        CURR_VARS->size++;
                    }
                    return;
                }
            }
        return;
        }

        case OP:
        case NUM:
        case KEYWORD:
        case DIVIDER:
        case COMA:
        {
            if (Curr->left)
                GetFuncsInfo(Tree, Curr->left, func_index);
            if (Curr->right)
                GetFuncsInfo(Tree, Curr->right, func_index);
            return;
        }
        default: ;
    }
}

void TranslateInstructs(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    int curr_param_num = 0;

    if (!Curr)
        return;

    switch(Curr->type)
    {
        case OP:
        {
            switch(Curr->value.op)
            {
                case ADD:
                {
                    InstructTranslateAdd(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
                case SUB:
                {
                    InstructTranslateSub(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
                case MUL:
                {
                    InstructTranslateMul(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
                case DIV:
                {
                    InstructTranslateDiv(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
                case ASSIGN:
                {
                    InstructTranslateAssign(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
            }
        }

        case NUM:
        {
            InstructTranslateNum(Tree, Curr, fp, func_index, LabelCountCtx);
            return;
        }

        case DIVIDER:
        {
            InstructTranslateDivider(Tree, Curr, fp, func_index, LabelCountCtx);
            return;
        }

        case KEYWORD:
        {
            switch(Curr->value.keyword)
            {
                case IF:
                {
                    InstructTranslateIf(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
                
                case WHILE:
                {
                    InstructTranslateWhile(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
                default: ;
            }
        }

        case NAME:
        {
            if (Curr->value.name.type == VarName)
            {
                InstructTranslateVar(Tree, Curr, fp, func_index, LabelCountCtx);
                return;
            }

            else if (Curr->right == NULL)
            {
                InstructTranslateCall(Tree, Curr, fp, func_index, LabelCountCtx);
                return;
            }
            else 
                return;
        }

        case COMA:
        {
            InstructTranslateComa(Tree, Curr, fp, func_index, LabelCountCtx, &curr_param_num);
            return;
        }
    }
}

void TranslateFuncs(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    int curr_param_num = 0;

    if (!Curr)
        return;
 
    switch(Curr->type)
    {
        case OP:
        {
            switch(Curr->value.op)
            {
                case ADD:
                {
                    FuncsTranslateAdd(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
                case SUB:
                {
                    FuncsTranslateSub(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
                case MUL:
                {
                    FuncsTranslateMul(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
                case DIV:
                {
                    FuncsTranslateDiv(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
                case ASSIGN:
                {
                    FuncsTranslateAssign(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
            }
        }

        case NUM:
        {
            FuncsTranslateNum(Tree, Curr, fp, func_index, LabelCountCtx);
            return;
        }

        case DIVIDER:
        {
            FuncsTranslateDivider(Tree, Curr, fp, func_index, LabelCountCtx);
            return;
        }

        case KEYWORD:
        {
            switch(Curr->value.keyword)
            {
                case IF:
                {
                    FuncsTranslateIf(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
                
                case WHILE:
                {
                    FuncsTranslateWhile(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }

                case RETURN:
                {
                    FuncsTranslateReturn(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
                default: ;
            }
        }

        case NAME:
        {
            if (Curr->value.name.type == VarName)
            {
                if (func_index == NOT_INTO_FUNC)
                    return;
                else
                {
                    FuncsTranslateLocal(Tree, Curr, fp, func_index, LabelCountCtx);
                    return;
                }
            }
            else if (Curr->right == NULL && func_index == NOT_INTO_FUNC)
                return;
            else if (Curr->right == NULL && func_index != NOT_INTO_FUNC)
            {
                FuncsTranslateCall(Tree, Curr, fp, func_index, LabelCountCtx);
                return;
            }
            else
            {
                FuncsTranslateFunc(Tree, Curr, fp, func_index, LabelCountCtx);
                return;
            }
        }

        case COMA:
        {
            FuncsTranslateComa(Tree, Curr, fp, func_index, LabelCountCtx, &curr_param_num);
            return;
        }
    }
}

int FindGlobalVar(Tree_t *Tree, TreeNode_t *Curr)
{
    assert(Curr->value.name.name);

    for (int i = 0; i < GLOBAL_VARS->size; i++)
    {
        if (GLOBAL_VARS->VarTable[i].name != NULL
            && strcmp(Curr->value.name.name, GLOBAL_VARS->VarTable[i].name) == 0)
            return i;
    }
    return -1;
}

int FindLocalVar(Tree_t *Tree, TreeNode_t *Curr, int func_index)
{
    assert(Curr->value.name.name);

    for (int i = 0; i < CURR_VARS->size; i++)
    {
        if (CURR_VARS->VarTable[i].name != NULL
            && strcmp(Curr->value.name.name, CURR_VARS->VarTable[i].name) == 0)
            return i;
    }
    return -1;
}

void FreeLocalVarTable(Tree_t *Tree, int func_index)
{
    for (int i = 0; i < CURR_VARS->size; i++)
    {
        free(CURR_VARS->VarTable[i].name);
        CURR_VARS->VarTable[i].name = NULL;
    }
    free(CURR_VARS);
}

void FreeGlobalVarTable(Tree_t *Tree)
{
    for (int i = 0; i < GLOBAL_VARS->size; i++)
    {
        free(GLOBAL_VARS->VarTable[i].name);
        GLOBAL_VARS->VarTable[i].name = NULL;
    }
    free(GLOBAL_VARS);
}

void FreeFuncTable(Tree_t *Tree)
{
    for (int i = 0; i < FUNCS->size; i++)
    {
        free(FUNCS->FuncTable[i].name);
        FUNCS->FuncTable[i].name = NULL;
        FreeLocalVarTable(Tree, i);
    }
    free(FUNCS);
}

void FreeVarTable(Tree_t *Tree)
{
    for (int i = 0; i < Tree->NameTable->Vars->size; i++)
    {
        free(Tree->NameTable->Vars->VarTable[i].name);
        Tree->NameTable->Vars->VarTable[i].name = NULL;
    }
    free(Tree->NameTable->Vars);
}

void InstructTranslateAdd(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    TranslateInstructs(Tree, Curr->left, fp, func_index, LabelCountCtx);
    TranslateInstructs(Tree, Curr->right, fp, func_index, LabelCountCtx);
    fprintf(fp, "ADD\n");
}

void InstructTranslateSub(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    TranslateInstructs(Tree, Curr->left, fp, func_index, LabelCountCtx);
    TranslateInstructs(Tree, Curr->right, fp, func_index, LabelCountCtx);
    fprintf(fp, "SUB\n");
}

void InstructTranslateMul(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    TranslateInstructs(Tree, Curr->left, fp, func_index, LabelCountCtx);
    TranslateInstructs(Tree, Curr->right, fp, func_index, LabelCountCtx);
    fprintf(fp, "MUL\n");    
}

void InstructTranslateDiv(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    TranslateInstructs(Tree, Curr->left, fp, func_index, LabelCountCtx);
    TranslateInstructs(Tree, Curr->right, fp, func_index, LabelCountCtx);
    fprintf(fp, "DIV\n");    
}

void InstructTranslateAssign(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    if (func_index == NOT_INTO_FUNC)
    {
        int global_var_address = GLOBAL_VARS_ZONE + FindGlobalVar(Tree, Curr->left);
        TranslateInstructs(Tree, Curr->right, fp, func_index, LabelCountCtx);
        fprintf(fp, "POP [%d]\n", global_var_address);
    }
}

void InstructTranslateNum(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    fprintf(fp, "PUSH %lg\n", Curr->value.num);
}

void InstructTranslateDivider(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    if (Curr->left)
        TranslateInstructs(Tree, Curr->left, fp, func_index, LabelCountCtx);
    if (Curr->right)
        TranslateInstructs(Tree, Curr->right, fp, func_index, LabelCountCtx);
}

void InstructTranslateIf(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    int current_if = LabelCountCtx->if_count++;
    printf("if_count = %d\n", current_if);

    TranslateInstructs(Tree, Curr->left, fp, func_index, LabelCountCtx);

    fprintf(fp, "PUSH 0\n");
    fprintf(fp, "JE :ENDIF_%d\n\n", current_if);

    TranslateInstructs(Tree, Curr->right, fp, func_index, LabelCountCtx);

    fprintf(fp, ":ENDIF_%d\n\n", current_if);
}

void InstructTranslateWhile(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    int curr_while = LabelCountCtx->while_count++;

    fprintf(fp, ":BEGINWHILE_%d\n\n", curr_while);

    TranslateInstructs(Tree, Curr->left, fp, func_index, LabelCountCtx);

    fprintf(fp, "PUSH 0\n");
    fprintf(fp, "JE :ENDWHILE_%d\n\n", curr_while);

    TranslateInstructs(Tree, Curr->right, fp, func_index, LabelCountCtx);
    
    fprintf(fp, "JMP :BEGINWHILE_%d\n", curr_while);
    fprintf(fp, ":ENDWHILE_%d\n\n", curr_while);
}

void InstructTranslateVar(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    if (func_index == NOT_INTO_FUNC)
    {
        int global_var_address = GLOBAL_VARS_ZONE + FindGlobalVar(Tree, Curr);
        fprintf(fp, "PUSH [%d]\n", global_var_address);
    }
}

void InstructTranslateCall(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    int curr_param_num = 0;
    int frame_size = 0;

    if (func_index != NOT_INTO_FUNC)
        frame_size = CURR_VARS->size;

    InstructTranslateComa(Tree, Curr->left, fp, NOT_INTO_FUNC, LabelCountCtx, &curr_param_num);

    fprintf(fp, "CALL :%s\n\n", Curr->value.name.name);

    fprintf(fp, "PUSH RAX\n\n"); 
    fprintf(fp, "PUSH RBX\n");
    fprintf(fp, "PUSH %d\n", frame_size);
    fprintf(fp, "SUB\n");
    fprintf(fp, "POP RBX\n\n");

    fprintf(fp, "PUSH RDX\n");
    fprintf(fp, "PUSH %d\n", frame_size);
    fprintf(fp, "SUB\n");
    fprintf(fp, "POP RDX\n\n");
}

void InstructTranslateComa(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx, int *curr_param_num)
{
    int frame_size = 0;

    if (func_index != NOT_INTO_FUNC)
            frame_size = CURR_VARS->size;

    TranslateInstructs(Tree, Curr->left, fp, func_index, LabelCountCtx);

    if (*curr_param_num == 0)
    {
        fprintf(fp, "; from TranslateInstructs in COMA\n");
        fprintf(fp, "PUSH RDX\n");
        fprintf(fp, "POP RBX\n");
        fprintf(fp, "PUSH RDX\n");
        fprintf(fp, "PUSH %d\n", frame_size);
        fprintf(fp, "ADD\n");
        fprintf(fp, "POP RDX ; move RBX to RDX and RDX to next frame\n\n");
    }

    if (!Curr->right)
        (*curr_param_num) = 0;
    else
    { 
        (*curr_param_num)++;
        InstructTranslateComa(Tree, Curr->right, fp, func_index, LabelCountCtx, curr_param_num);
    }
}

void FuncsTranslateAdd(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    TranslateFuncs(Tree, Curr->left, fp, func_index, LabelCountCtx);
    TranslateFuncs(Tree, Curr->right, fp, func_index, LabelCountCtx);
    fprintf(fp, "ADD\n");
}

void FuncsTranslateSub(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    TranslateFuncs(Tree, Curr->left, fp, func_index, LabelCountCtx);
    TranslateFuncs(Tree, Curr->right, fp, func_index, LabelCountCtx);
    fprintf(fp, "SUB\n");
}

void FuncsTranslateMul(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    TranslateFuncs(Tree, Curr->left, fp, func_index, LabelCountCtx);
    TranslateFuncs(Tree, Curr->right, fp, func_index, LabelCountCtx);
    fprintf(fp, "MUL\n");
}

void FuncsTranslateDiv(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    TranslateFuncs(Tree, Curr->left, fp, func_index, LabelCountCtx);
    TranslateFuncs(Tree, Curr->right, fp, func_index, LabelCountCtx);
    fprintf(fp, "DIV\n");
}

void FuncsTranslateAssign(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    if (func_index == NOT_INTO_FUNC)
        return;
    else
    {
        int var_num = FindLocalVar(Tree, Curr->left, func_index);
        int offset = CURR_VARS->VarTable[var_num].offset;

        TranslateFuncs(Tree, Curr->right, fp, func_index, LabelCountCtx);

        fprintf(fp, "; from TranslateFuncs in ASSIGN\n");
        fprintf(fp, "PUSH RBX\n");
        fprintf(fp, "PUSH %d\n", offset);
        fprintf(fp, "ADD\n");
        fprintf(fp, "POP RBX\n\n");

        fprintf(fp, "POP [RBX] ; write Local to [RBX]\n\n");
                        
        fprintf(fp, "PUSH RBX\n");
        fprintf(fp, "PUSH %d\n", offset);
        fprintf(fp, "SUB\n");
        fprintf(fp, "POP RBX\n\n");
    }
}

void FuncsTranslateNum(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    fprintf(fp, "PUSH %lg\n", Curr->value.num);
}

void FuncsTranslateDivider(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{ 
    if (Curr->left)
        TranslateFuncs(Tree, Curr->left, fp, func_index, LabelCountCtx);
    if (Curr->right)
        TranslateFuncs(Tree, Curr->right, fp, func_index, LabelCountCtx);
}

void FuncsTranslateIf(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    int current_if = LabelCountCtx->if_count++;

    TranslateFuncs(Tree, Curr->left, fp, func_index, LabelCountCtx);

    fprintf(fp, "PUSH 0\n");
    fprintf(fp, "JE :ENDIF_%d\n\n", current_if);

    TranslateFuncs(Tree, Curr->right, fp, func_index, LabelCountCtx);

    fprintf(fp, ":ENDIF_%d\n\n", current_if);
}

void FuncsTranslateWhile(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    int curr_while = LabelCountCtx->while_count++;

    fprintf(fp, ":BEGINWHILE_%d\n\n", curr_while);

    TranslateFuncs(Tree, Curr->left, fp, func_index, LabelCountCtx);

    fprintf(fp, "PUSH 0\n");
    fprintf(fp, "JE :ENDWHILE_%d\n\n", curr_while);

    TranslateFuncs(Tree, Curr->right, fp, func_index, LabelCountCtx);

    fprintf(fp, "JMP :BEGINWHILE_%d\n", curr_while);
    fprintf(fp, ":ENDWHILE_%d\n\n", curr_while);
}

void FuncsTranslateReturn(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    if (Curr->left)
    {
        TranslateFuncs(Tree, Curr->left, fp, func_index, LabelCountCtx);

        fprintf(fp, "POP RAX\n");
        fprintf(fp, "RET\n\n");
    }
    else
    {
        fprintf(fp, "RET\n\n");
    }
}

void FuncsTranslateLocal(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    int var_num = FindLocalVar(Tree, Curr, func_index);
    int offset  = CURR_VARS->VarTable[var_num].offset;

    printf("VAR_NUM = %d\n", var_num);
    printf("OFFSET  = %d\n", offset);

    fprintf(fp, "; from TranslateFuncs in NAME\n");

    fprintf(fp, "PUSH RBX\n");
    fprintf(fp, "PUSH %d\n", offset);
    fprintf(fp, "ADD\n");
    fprintf(fp, "POP RBX\n\n");

    fprintf(fp, "PUSH [RBX] ; push %s\n", Curr->value.name.name);
    fprintf(fp, "; offset = %d\n\n", offset);

    fprintf(fp, "PUSH RBX\n");
    fprintf(fp, "PUSH %d\n", offset);
    fprintf(fp, "SUB\n");
    fprintf(fp, "POP RBX\n");
}

void FuncsTranslateCall(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    int curr_param_num = 0;
    int frame_size     = CURR_VARS->size;

    printf("from TranslateFuncs: FRAME SIZE = %d\n", frame_size);

    FuncsTranslateComa(Tree, Curr->left, fp, func_index, LabelCountCtx, &curr_param_num);

    fprintf(fp, "CALL :%s\n", Curr->value.name.name);
    fprintf(fp, "PUSH RAX\n\n");
                
    fprintf(fp, "PUSH RBX\n");
    fprintf(fp, "PUSH %d\n", frame_size);
    fprintf(fp, "SUB\n");
    fprintf(fp, "POP RBX\n\n");

    fprintf(fp, "PUSH RDX\n");
    fprintf(fp, "PUSH %d\n", frame_size);
    fprintf(fp, "SUB\n");
    fprintf(fp, "POP RDX\n\n");
}

void FuncsTranslateFunc(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx)
{
    fprintf(fp, ":%s\n", Curr->value.name.name);

    int curr_param_num = 0;
    TreeNode_t *param = Curr->left;
 
    while (param)
    {
        printf("PARAM_NUM = %d\n", curr_param_num);

        fprintf(fp, "PUSH RDX\n");
        fprintf(fp, "PUSH %d\n", curr_param_num);
        fprintf(fp, "ADD\n");
        fprintf(fp, "POP RDX\n\n");

        fprintf(fp, "POP [RDX] ; pop param to new frame\n\n");

        fprintf(fp, "PUSH RDX\n");
        fprintf(fp, "PUSH %d\n", curr_param_num);
        fprintf(fp, "SUB\n");
        fprintf(fp, "POP RDX\n\n");

        curr_param_num++;
        param = param->right;
    }
    ///
    fprintf(fp, "PUSH RDX\n");
    fprintf(fp, "POP RBX\n");
    ///
    TranslateFuncs(Tree, Curr->right, fp, Curr->value.name.index, LabelCountCtx);
}

void FuncsTranslateComa(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index, LabelCountCtx_t *LabelCountCtx, int *curr_param_num)
{
    int frame_size = 0;

    if (func_index != NOT_INTO_FUNC)
        frame_size = CURR_VARS->size;

    TranslateFuncs(Tree, Curr->left, fp, func_index, LabelCountCtx);

    //////////////////// возможно тут проблема была из-за счетчика, связанная с прыжками по оперативке
    if (*curr_param_num == 0)
    {
        fprintf(fp, "; from TranslateFuncs in COMA\n");
        fprintf(fp, "PUSH RDX\n");
        fprintf(fp, "POP RBX\n");
        fprintf(fp, "PUSH RDX\n");
        fprintf(fp, "PUSH %d\n", frame_size);
        fprintf(fp, "ADD\n");
        fprintf(fp, "POP RDX ; move RBX to RDX and RDX to next frame\n\n");
    }

    if (!Curr->right)
        *curr_param_num = 0;
    else
    {
        (*curr_param_num)++;
        FuncsTranslateComa(Tree, Curr->right, fp, func_index, LabelCountCtx, curr_param_num);
    }
}
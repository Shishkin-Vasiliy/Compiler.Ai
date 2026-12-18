#include "Common.h"
#include "Tree.h"
#include "Tools.h"
#include "BuildAst.h"
#include "Backend.h"

void TranslateToAsm(Tree_t *Tree)
{
    FILE *asm_fp = fopen("asm.txt", "w");

    GetFuncsInfo(Tree, Tree->root, NOT_INTO_FUNC);
    TranslateInstructs(Tree, Tree->root, asm_fp, NOT_INTO_FUNC);

    fprintf(asm_fp, "HLT\n\n");

    TranslateFuncs(Tree, Tree->root, asm_fp, NOT_INTO_FUNC);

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
                return;
            else if (Curr->value.name.type == VarName)
            {
                if (func_index == NOT_INTO_FUNC)
                {
                    int is_in_global_table = FindGlobalVar(Tree, Curr);
                    if (is_in_global_table == -1)
                    {
                        GLOBAL_VARS->VarTable[GLOBAL_VARS->size].name = strdup(Curr->value.name.name);   /// free me
                        printf("from GetFuncsInfo:       Curr.name = %s\n", Curr->value.name.name);
                        printf("                      Curr.address = %p\n", Curr->value.name.name);
                        printf("                   global_var_name = %s\n", GLOBAL_VARS->VarTable[GLOBAL_VARS->size].name);
                        printf("                    global_address = %p\n\n", GLOBAL_VARS->VarTable[GLOBAL_VARS->size].name);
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
                        CURR_VARS->VarTable[CURR_VARS->size].name   = strdup(Curr->value.name.name);    // free me
                        printf("from GetFuncsInfo:       Curr.name = %s\n", Curr->value.name.name);
                        printf("                      Curr.address = %p\n", Curr->value.name.name);
                        printf("                    local_var_name = %s\n", CURR_VARS->VarTable[CURR_VARS->size].name);
                        printf("                     local_address = %p\n\n", CURR_VARS->VarTable[CURR_VARS->size].name);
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

void TranslateInstructs(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index)
{
    static int if_count    = 0;
    static int while_count = 0;
    static int call_count  = 0;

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
                    TranslateInstructs(Tree, Curr->left, fp, func_index);
                    TranslateInstructs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, "ADD\n");
                    return;
                }
                case SUB:
                {
                    TranslateInstructs(Tree, Curr->left, fp, func_index);
                    TranslateInstructs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, "SUB\n");
                    return;
                }
                case MUL:
                {
                    TranslateInstructs(Tree, Curr->left, fp, func_index);
                    TranslateInstructs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, "MUL\n");
                    return;
                }
                case DIV:
                {
                    TranslateInstructs(Tree, Curr->left, fp, func_index);
                    TranslateInstructs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, "DIV\n");
                    return;
                }
                case ASSIGN:
                {
                    if (func_index == NOT_INTO_FUNC)
                    {
                        int global_var_address = GLOBAL_VARS_ZONE + FindGlobalVar(Tree, Curr->left);
                        TranslateInstructs(Tree, Curr->right, fp, func_index);
                        fprintf(fp, "POP [%d]\n", global_var_address);
                    }   //// другого на этом этапе быть не может
                    return;
                }
            }
        }

        case NUM:
        {
            fprintf(fp, "PUSH %lg\n", Curr->value.num);
            return;
        }

        case DIVIDER:
        {
            if (Curr->left)
                TranslateInstructs(Tree, Curr->left, fp, func_index);
            if (Curr->right)
                TranslateInstructs(Tree, Curr->right, fp, func_index);
            return;
        }

        case KEYWORD:
        {
            switch(Curr->value.keyword)
            {
                case IF:
                {
                    int current_if = if_count++;

                    TranslateInstructs(Tree, Curr->left, fp, func_index);
                    fprintf(fp, "PUSH 0\n");
                    fprintf(fp, "JE :ENDIF_%d\n\n", current_if);
                    TranslateInstructs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, ":ENDIF_%d\n\n", current_if);

                    return;
                }
                
                case WHILE:
                {
                    int curr_while = while_count++;

                    fprintf(fp, ":BEGINWHILE_%d\n\n", curr_while);
                    TranslateInstructs(Tree, Curr->left, fp, func_index);
                    fprintf(fp, "PUSH 0\n");
                    fprintf(fp, "JE :ENDWHILE_%d\n\n", curr_while);
                    TranslateInstructs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, "JMP :BEGINWHILE_%d\n", curr_while);
                    fprintf(fp, ":ENDWHILE_%d\n\n", curr_while);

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
                {
                    int global_var_address = GLOBAL_VARS_ZONE + FindGlobalVar(Tree, Curr);
                    fprintf(fp, "PUSH [%d]\n", global_var_address);
                }
                return;
            }

            else if (Curr->right == NULL)
            { 
                int func_index = Curr->value.name.index;
                int frame_size = CURR_VARS->size;

                TranslateInstructs(Tree, Curr->left, fp, Curr->value.name.index);

                fprintf(fp, "CALL :%s\n", Curr->value.name.name);
                fprintf(fp, "PUSH RBX\n");
                fprintf(fp, "PUSH %d\n", frame_size);
                fprintf(fp, "SUB\n");
                fprintf(fp, "POP RBX\n\n");

                return;
            }
            else 
                return;
        }

        case COMA:
        {
            static int curr_param_num = 0;
            TranslateInstructs(Tree, Curr->left, fp, func_index);

            int frame_size = CURR_VARS->size;

            fprintf(fp, "PUSH RBX\n");
            fprintf(fp, "PUSH %d\n", frame_size);
            fprintf(fp, "ADD\n");
            fprintf(fp, "PUSH %d\n", curr_param_num);
            fprintf(fp, "ADD\n");
            fprintf(fp, "POP RBX\n");
            fprintf(fp, "POP [RBX]\n");
            fprintf(fp, "PUSH %d\n", curr_param_num);
            fprintf(fp, "SUB\n");
            fprintf(fp, "POP RBX\n\n");

            if (!Curr->right)
                curr_param_num = 0;
            else
            {
                curr_param_num++;
                TranslateInstructs(Tree, Curr->right, fp, func_index);
            }
            return;
        }
    }
}

void TranslateFuncs(Tree_t *Tree, TreeNode_t *Curr, FILE *fp, int func_index)
{
    static int if_count    = 0;
    static int while_count = 0;
    static int call_count  = 0;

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
                    TranslateFuncs(Tree, Curr->left, fp, func_index);
                    TranslateFuncs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, "ADD\n");
                    return;
                }
                case SUB:
                {
                    TranslateFuncs(Tree, Curr->left, fp, func_index);
                    TranslateFuncs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, "SUB\n");
                    return;
                }
                case MUL:
                {
                    TranslateFuncs(Tree, Curr->left, fp, func_index);
                    TranslateFuncs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, "MUL\n");
                    return;
                }
                case DIV:
                {
                    TranslateFuncs(Tree, Curr->left, fp, func_index);
                    TranslateFuncs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, "DIV\n");
                    return;
                }
                case ASSIGN:
                {
                    if (func_index == NOT_INTO_FUNC)
                        return;
                    else
                    {
                        int var_num = FindLocalVar(Tree, Curr->left, func_index);
                        int offset = CURR_VARS->VarTable[var_num].offset;

                        TranslateFuncs(Tree, Curr->right, fp, func_index);

                        fprintf(fp, "PUSH RBX\n");
                        fprintf(fp, "PUSH %d\n", offset);
                        fprintf(fp, "ADD\n");
                        fprintf(fp, "POP RBX\n");
                        fprintf(fp, "POP [RBX]\n");
                        fprintf(fp, "PUSH RBX\n");
                        fprintf(fp, "PUSH %d\n", offset);
                        fprintf(fp, "SUB\n");
                        fprintf(fp, "POP RBX\n\n");

                        return;
                    }
                }
            }
        }

        case NUM:
        {
            fprintf(fp, "PUSH %lg\n", Curr->value.num);
            return;
        }

        case DIVIDER:
        {
            if (Curr->left)
                TranslateFuncs(Tree, Curr->left, fp, func_index);
            if (Curr->right)
                TranslateFuncs(Tree, Curr->right, fp, func_index);
            return;
        }

        case KEYWORD:
        {
            switch(Curr->value.keyword)
            {
                case IF:
                {
                    int current_if = if_count++;
                    TranslateFuncs(Tree, Curr->left, fp, func_index);
                    fprintf(fp, "PUSH 0\n");
                    fprintf(fp, "JE :ENDIF_%d\n\n", current_if);
                    TranslateFuncs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, ":ENDIF_%d\n\n", current_if);
                    return;
                }
                
                case WHILE:
                {
                    int curr_while = while_count++;

                    fprintf(fp, ":BEGINWHILE_%d\n\n", curr_while);
                    TranslateFuncs(Tree, Curr->left, fp, func_index);
                    fprintf(fp, "PUSH 0\n");
                    fprintf(fp, "JE :ENDWHILE_%d\n\n", curr_while);
                    TranslateFuncs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, "JMP :BEGINWHILE_%d\n", curr_while);
                    fprintf(fp, ":ENDWHILE_%d\n\n", curr_while);

                    return;
                }

                case RETURN:
                {
                    if (Curr->left)
                    {
                        TranslateFuncs(Tree, Curr->left, fp, func_index);

                        fprintf(fp, "POP RAX\n");
                        fprintf(fp, "RET\n");
                    }
                    else
                    {
                        fprintf(fp, "RET\n");
                    }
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
                    int var_num = FindLocalVar(Tree, Curr, func_index);
                    int offset = CURR_VARS->VarTable[var_num].offset;

                    fprintf(fp, "PUSH RBX\n");
                    fprintf(fp, "PUSH %d\n", offset);
                    fprintf(fp, "ADD\n");
                    fprintf(fp, "POP RBX\n");
                    fprintf(fp, "PUSH [RBX]\n");
                    fprintf(fp, "PUSH RBX\n");
                    fprintf(fp, "PUSH %d\n", offset);
                    fprintf(fp, "SUB\n");
                    fprintf(fp, "POP RBX\n\n");

                    return;
                }
            }
            else if (Curr->right == NULL)
                return;
            else
            {
                fprintf(fp, ":%s\n", Curr->value.name.name);
                TranslateFuncs(Tree, Curr->right, fp, Curr->value.name.index);
                return;
            }
        }

        case COMA:
            return;
    }
}

int FindGlobalVar(Tree_t *Tree, TreeNode_t *Curr)
{
    assert(Curr->value.name.name);

    for (int i = 0; i < GLOBAL_VARS->size; i++)
    {
        //printf("from FindGlobalVar: Curr.name   = %s\n", Curr->value.name.name);
        printf("              Curr.name.address = %p\n", Curr->value.name.name);
        //printf("                    Global.name = %s\n", GLOBAL_VARS->VarTable[i].name);
        //printf("                 Global.address = %p\n\n", GLOBAL_VARS->VarTable[i].name);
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
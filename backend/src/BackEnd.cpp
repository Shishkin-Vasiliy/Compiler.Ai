#include "Common.h"
#include "Tree.h"
#include "Tools.h"
#include "BuildAst.h"
#include "Backend.h"

void TranslateToAsm(Tree_t *Tree)
{
    FILE *asm_fp = fopen("asm.txt", "w");

    GetFuncsInfo(Tree, Tree->root, -1);

    TranslateInstructs(Tree, Tree->root, asm_fp, -1);

    TranslateFunc(Tree, Tree->root, asm_fp, -1);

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
                if (func_index == -1)
                {
                    int is_in_global_table = FindGlobalVar(Tree, Curr);
                    if (is_in_global_table == -1)
                    {
                        Tree->NameTable->GlobalVars->VarTable[Tree->NameTable->GlobalVars->size].name = strdup(Curr->value.name.name);
                        Tree->NameTable->GlobalVars->size++;
                    }
                    return;
                }
                else
                {
                    int is_in_var_table = FindLocalVar(Tree, Curr, func_index);
                    if (is_in_var_table == -1)
                    {
                        Tree->NameTable->Funcs->FuncTable[func_index]->Vars->VarTable[Tree->NameTable->Funcs->FuncTable[func_index]->Vars->VarTable->size].offset = Tree->NameTable->Funcs->FuncTable[func_index]->Vars->VarTable->size;
                        Tree->NameTable->Funcs->FuncTable[func_index]->Vars->VarTable[Tree->NameTable->Funcs->FuncTable[func_index]->Vars->VarTable->size].name   = strdup(Curr->value.name.name);
                        Tree->NameTable->Funcs->FuncTable[func_index]->Vars->VarTable->size++;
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
                    if (func_index == -1)
                    {
                        int global_var_address = GLOBAL_VARS_ZONE + FindGlobalVarInTable(Tree, Curr->left);
                        TranslateInstructs(Tree, Curr->right, fp, func_index);
                        fprintf(fp, "POP [%d]\n", global_var_address);
                    }    //// другого на этом этапе быть не может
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
                    fprintf(fp, "JE :ENDIF_%d\n", current_if);
                    TranslateInstructs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, ":ENDIF_%d\n", current_if);

                    return;
                }
                
                case WHILE:
                {
                    int curr_while = while_count++;

                    fprintf(fp, ":BEGINWHILE_%d\n", curr_while);
                    TranslateInstructs(Tree, Curr->left, fp, func_index);
                    fprintf(fp, "PUSH 0\n");
                    fprintf(fp, "JE :ENDWHILE_%d\n", curr_while);
                    TranslateInstructs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, "JMP :BEGINWHILE_%d\n", curr_while);
                    fprintf(fp, ":ENDWHILE_%d\n", curr_while);

                    return;
                }
                default: ;
            }
        }

        case NAME:
        {
            if (Curr->value.name.type == VarName)
            {
                if (func_index == -1)
                {
                    int global_var_address = GLOBAL_VARS_ZONE + FindGlobalVarInTable(Tree, Curr);
                    fprintf(fp, "PUSH [%d]\n", global_var_address);
                }
                return;
            }

            else if (Curr->right == NULL)
            { 
                int frame_size = Tree->NameTable->Funcs->FuncTable[func_index]->Vars->size;

                TranslateInstructs(Tree, Curr->left, fp, Curr->value.name.index);
                fprintf(fp, "CALL :%s\n", Curr->value.name.name);

                fprintf(fp, "PUSH RBX\n");
                fprintf(fp, "PUSH %d\n", frame_size);
                fprintf(fp, "SUB\n");
                fprintf(fp, "POP RBX\n");

                return;
            }
            else 
                return;
        }

        case COMA:
        {
            static int curr_param_num = 0;
            TranslateInstructs(Tree, Curr->left, fp, func_index);

            int frame_size = Tree->NameTable->Funcs->FuncTable[func_index]->Vars->size;

            fprintf(fp, "PUSH RBX\n");
            fprintf(fp, "PUSH %d\n", frame_size);
            fprintf(fp, "ADD\n");
            fprintf(fp, "PUSH %d\n", curr_param_num);
            fprintf(fp, "ADD\n");
            fprintf(fp, "POP RBX\n");
            fprintf(fp, "POP [RBX]\n");
            fprintf(fp, "PUSH %d\n", curr_param_num);
            fprintf(fp, "SUB\n");
            fprintf(fp, "POP RBX\n");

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
                    if (func_index == -1)
                        return;
                    else
                    {
                        int offset = Curr->left->value.name.offset;

                        TranslateFuncs(Tree, Curr->right, fp, func_index);

                        fprintf(fp, "PUSH RBX\n");
                        fprintf(fp, "PUSH %d\n", offset);
                        fprintf(fp, "ADD\n");
                        fprintf(fp, "POP RBX\n");
                        fprintf(fp, "POP [RBX]\n");
                        fprintf(fp, "PUSH RBX\n");
                        fprintf(fp, "PUSH %d\n", offset);
                        fprintf(fp, "SUB\n");
                        fprintf(fp, "POP RBX\n");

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
                    fprintf(fp, "JE :ENDIF_%d\n", current_if);
                    TranslateFuncs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, ":ENDIF_%d\n", current_if);
                    return;
                }
                
                case WHILE:
                {
                    int curr_while = while_count++;

                    fprintf(fp, ":BEGINWHILE_%d\n", curr_while);
                    TranslateFuncs(Tree, Curr->left, fp, func_index);
                    fprintf(fp, "PUSH 0\n");
                    fprintf(fp, "JE :ENDWHILE_%d\n", curr_while);
                    TranslateFuncs(Tree, Curr->right, fp, func_index);
                    fprintf(fp, "JMP :BEGINWHILE_%d\n", curr_while);
                    fprintf(fp, ":ENDWHILE_%d\n", curr_while);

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
                if (func_index == -1)
                    return;
                else
                {
                    int offset = Curr->value.name.offset;

                    fprintf(fp, "PUSH RBX\n");
                    fprintf(fp, "PUSH %d\n", offset);
                    fprintf(fp, "ADD\n");
                    fprintf(fp, "POP RBX\n");
                    fprintf(fp, "PUSH [RBX]\n");
                    fprintf(fp, "PUSH RBX\n");
                    fprintf(fp, "PUSH %d\n", offset);
                    fprintf(fp, "SUB\n");
                    fprintf(fp, "POP RBX\n");

                    return;
                }
            }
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
    for (int i = 0; i < Tree->NameTable->GlobalVars->size; i++)
    {
        if (strcmp(Curr->value.name.name, Tree->NameTable->GlobalVars->VarTable[i].name) == 0)
            return i;
    }
    return -1;
}

int FindLocalVar(Tree_t *Tree, TreeNode_t *Curr, int func_index)
{
    for (int i = 0; i < Tree->NameTable->Funcs->FuncTable[func_index]->Vars->size; i++)
    {
        if (strcmp(Curr->value.name.name, Tree->NameTable->Funcs->FuncTable[func_index]->Vars->VarTable[i].name) == 0)
            return i;
    }
    return -1;
}
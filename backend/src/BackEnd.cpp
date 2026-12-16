#include "Common.h"
#include "Tree.h"
#include "Tools.h"
#include "BuildAst.h"
#include "Backend.h"

void TranslateToAsm(Tree_t *Tree)
{
    FILE *asm_fp = fopen("asm.txt", "w");

    Translate(Tree, Tree->root, asm_fp);

    fclose(asm_fp);
}

void Translate(Tree_t *Tree, TreeNode_t *Curr, FILE *fp)
{
    static int if_count    = 0;
    static int while_count = 0;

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
                    Translate(Tree, Curr->left, fp);
                    Translate(Tree, Curr->right, fp);
                    fprintf(fp, "ADD\n");
                    return;
                }
                case SUB:
                {
                    Translate(Tree, Curr->left, fp);
                    Translate(Tree, Curr->right, fp);
                    fprintf(fp, "SUB\n");
                    return;
                }
                case MUL:
                {
                    Translate(Tree, Curr->left, fp);
                    Translate(Tree, Curr->right, fp);
                    fprintf(fp, "MUL\n");
                    return;
                }
                case DIV:
                {
                    Translate(Tree, Curr->left, fp);
                    Translate(Tree, Curr->right, fp);
                    fprintf(fp, "DIV\n");
                    return;
                }
                case ASSIGN:
                {
                    int RegNum = FindVarInTable(Curr->left->value.name.name, Tree->NameTable);
                    Translate(Tree, Curr->right, fp);
                    switch(RegNum)
                    {
                        case 0: fprintf(fp, "POP RAX\n"); break;
                        case 1: fprintf(fp, "POP RBX\n"); break;
                        case 2: fprintf(fp, "POP RCX\n"); break;
                        case 3: fprintf(fp, "POP RDX\n"); break;
                        default: ;
                    }
                    return;
                }
            }
        }

        case NUM:
        {
            fprintf(fp, "PUSH %lg\n", Curr->value.num);
            return;
        }

        case COMA:
        case DIVIDER:
        {
            if (Curr->left)
                Translate(Tree, Curr->left, fp);
            if (Curr->right)
                Translate(Tree, Curr->right, fp);
            return;
        }

        case KEYWORD:
        {
            switch(Curr->value.keyword)
            {
                case IF:
                {
                    Translate(Tree, Curr->left, fp);
                    fprintf(fp, "PUSH 0\n");
                    fprintf(fp, "JE :ENDIF_%d\n", if_count);
                    Translate(Tree, Curr->right, fp);
                    fprintf(fp, ":ENDIF_%d\n", if_count);
                    if_count++;
                    return;
                }
                /*
                case WHILE:
                {
                    Translate(Tree, Curr->left, fp);
                    fprintf(fp, "PUSH 0\n");
                    fprintf(fp, "JE :ENDWHILE_%d\n", while_count);
                    Translate(Tree, Curr->right, fp);
                    fprintf(fp, ":ENDWHILE_%d\n", while_count);
                    while_count++;
                    return;
                }
                */
                case RETURN:
                {
                    //printf("Curr->type  = %d\n", Curr->type);
                    //printf("Curr->value = %d\n", Curr->value.keyword);
                    //printf("Curr->left  = %p\n", Curr->left);
                    //printf("Curr->right = %p\n\n", Curr->right);
                    assert(Curr->left);
                    Translate(Tree, Curr->left, fp);
                    fprintf(fp, "POP RAX\n");
                    return;
                }
                default: ;
            }
        }

        case NAME:
        {
            if (Curr->value.name.type == VarName)
            {
                assert(Tree->NameTable);
                int RegNum = FindVarInTable(Curr->value.name.name, Tree->NameTable);
                switch(RegNum)
                {
                    case 0: fprintf(fp, "PUSH RAX\n"); break;
                    case 1: fprintf(fp, "PUSH RBX\n"); break;
                    case 2: fprintf(fp, "PUSH RCX\n"); break;
                    case 3: fprintf(fp, "PUSH RDX\n"); break;
                    default: ;
                }
                return;
            }

            else
            {
                if (Curr->right)
                {
                    fprintf(fp, ":%s\n", Curr->value.name.name);
                    Translate(Tree, Curr->left, fp);
                    Translate(Tree, Curr->right, fp);
                    return;
                }
                else if (!Curr->right)
                {
                    Translate(Tree, Curr->left, fp);
                    fprintf(fp, "CALL :%s\n", Curr->value.name.name);
                    return;
                }
            }
        }
    }
}
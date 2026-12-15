#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <ctype.h>
#include "colors.h"
#include "Common.h"
#include "Tree.h"
#include "Dump.h"
#include "Tools.h"
#include "Parser.h"
#include "Lexer.h"

int main(void)
{
    int p = 0;
    
    TreeLogCtx_t TreeLogCtx = {};
    LogInit(&TreeLogCtx);

    Tree_t Tree = {};
    NameTable_t NameTable = {};
    Tree.NameTable = &NameTable;
    
    NameTable.Vars = (VarsCtx_t *)calloc(1, sizeof(VarsCtx_t));
    NameTable.Funcs = (FuncsCtx_t *)calloc(1, sizeof(FuncsCtx_t));

    Token_t Tokens[MAX_TOKENS] = {};

    ////   обернуть в функцию получения строки
    char buf[CODE_SIZE] = {};
    char ns[CODE_SIZE]  = {};
    int offset = 0;
    scanf("%[^$]%n", buf, &offset);
    buf[offset] = '$';
    ////
    int num_tokens = Lexer(buf, ns, Tokens);
 
    Tree.root = GetG(&NameTable, Tokens, ns, &p);

    TreeDump(&Tree, &TreeLogCtx);

    FILE *ast_fp   = fopen("ast.txt", "w");
    FILE *funcs_fp = fopen("funcs.txt", "w");
    FILE *vars_fp  = fopen("vars.txt", "w");

    WriteAstToFile(&NameTable, Tree.root, ast_fp);
    WriteFuncsToFile(&NameTable, funcs_fp);
    WriteVarsToFile(&NameTable, vars_fp);

    fclose(ast_fp);
    fclose(funcs_fp);
    fclose(vars_fp);

    FreeTokens(Tokens, num_tokens);

    for (int i = 0; i < NameTable.Vars->size; i++)
    {
        if (NameTable.Vars->VarTable[i].name != NULL)
        {
            free(NameTable.Vars->VarTable[i].name);
            NameTable.Vars->VarTable[i].name = NULL;
        }
    }
    free(NameTable.Vars);
    
    for (int i = 0; i < NameTable.Funcs->size; i++)
    {
        if (NameTable.Funcs->FuncTable[i].name != NULL)
        {
            free(NameTable.Funcs->FuncTable[i].name);
            NameTable.Funcs->FuncTable[i].name = NULL;
        }
    }
    free(NameTable.Funcs);

    LogDeinit(&TreeLogCtx);
    TreeDtor(&Tree);

    return 0;
}
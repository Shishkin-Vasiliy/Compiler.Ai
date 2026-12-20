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

    char *buf = NULL;

    size_t count = ReadFromFile(&buf, "code.txt");

    char *ns = (char *)calloc(count, sizeof(char));

    int num_tokens = Lexer(buf, ns, Tokens);
 
    Tree.root = GetG(&NameTable, Tokens, ns, &p);

    free(buf);
    free(ns);
    buf = NULL;
    ns = NULL;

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
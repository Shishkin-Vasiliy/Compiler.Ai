#include "Common.h"
#include "Tree.h"
#include "Tools.h"
#include "BuildAst.h"

int main()
{
    char *tree_buf = NULL;
    char *func_buf = NULL;
    char *var_buf  = NULL;

    Tree_t Tree = {};
    TreeLogCtx_t TreeLogCtx = {};
    LogInit(&TreeLogCtx);

    NameTable_t NameTable = {};
    NameTable.Vars = (VarsCtx_t *)calloc(1, sizeof(VarsCtx_t));
    NameTable.Funcs = (FuncsCtx_t *)calloc(1, sizeof(FuncsCtx_t));
    Tree.NameTable = &NameTable;

    ReadFromFile(&tree_buf, "ast.txt");
    ReadFromFile(&func_buf, "funcs.txt");
    ReadFromFile(&var_buf, "vars.txt");

    printf("<%s>\n", func_buf);
    printf("<%s>\n", var_buf);

    char *temp_tree = tree_buf;
    char *temp_func = func_buf;
    char *temp_var  = var_buf;

    GetFuncTable(&NameTable, &temp_func);
    GetVarTable(&NameTable, &temp_var);

    //Tree.root = BuildAst(&Tree, Tree.root, &temp);
    //TreeDump(&Tree, &TreeLogCtx);
    
    free(tree_buf);
    free(func_buf);
    free(var_buf);

    for (int i = 0; i < NameTable.Funcs->size; i++)
    {
        if (NameTable.Funcs->FuncTable[i].name != NULL)
        {
            free(NameTable.Funcs->FuncTable[i].name);
            NameTable.Funcs->FuncTable[i].name = NULL;
        }
    }
    free(NameTable.Funcs);
    
    for (int i = 0; i < NameTable.Vars->size; i++)
    {
        if (NameTable.Vars->VarTable[i].name != NULL)
        {
            free(NameTable.Vars->VarTable[i].name);
            NameTable.Vars->VarTable[i].name = NULL;
        }
    }
    free(NameTable.Vars);
    

    tree_buf = NULL;
    func_buf = NULL;
    var_buf  = NULL;

    TreeDtor(&Tree);
    LogDeinit(&TreeLogCtx);

    return 0;
}
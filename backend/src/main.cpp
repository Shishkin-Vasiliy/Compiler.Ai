#include "Common.h"
#include "Tree.h"
#include "Tools.h"
#include "BuildAst.h"
#include "Backend.h"

int main()
{
    char *tree_buf = NULL;
    char *func_buf = NULL;
    char *var_buf  = NULL;

    Tree_t Tree = {};
    TreeLogCtx_t TreeLogCtx = {};
    LogInit(&TreeLogCtx);

    NameTable_t NameTable = {};
    Tree.NameTable = &NameTable;

    ReadFromFile(&tree_buf, "ast.txt");
    ReadFromFile(&func_buf, "funcs.txt");
    ReadFromFile(&var_buf, "vars.txt");

    char *temp_tree = tree_buf;
    char *temp_func = func_buf;
    char *temp_var  = var_buf;

    Tree.NameTable->GlobalVars = (VarsCtx_t *)calloc(1, sizeof(VarsCtx_t));

    GetFuncTable(&NameTable, &temp_func);
    GetVarTable(&NameTable, &temp_var);

    Tree.root = AstCtor(&Tree, &temp_tree);

    TranslateToAsm(&Tree);

    TreeDump(&Tree, &TreeLogCtx);
    
    free(tree_buf);
    free(func_buf);
    free(var_buf);
    
    tree_buf = NULL;
    func_buf = NULL;
    var_buf  = NULL;

    FreeVarTable(&Tree);
    FreeGlobalVarTable(&Tree);
    FreeFuncTable(&Tree);
    TreeDtor(&Tree);

    LogDeinit(&TreeLogCtx);

    return 0;
}
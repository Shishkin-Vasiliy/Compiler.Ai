#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <ctype.h>
#include "colors.h"
#include "Common.h"
#include "Tree.h"
#include "DSL.h"
#include "Tools.h"
#include "Parsing.h"

int main(void)
{
    int p = 0;
    char s[DATA_SIZE] = {};  

    TreeLogCtx_t TreeLogCtx = {};
    LogInit(&TreeLogCtx);

    Tree_t Tree = {};

    scanf("%[^\n]", s);

    Tree.root = GetG(&Tree, s, &p);

    TreeDump(&Tree, &TreeLogCtx);

    LogDeinit(&TreeLogCtx);
    TreeDtor(&Tree);

    return 0;
}
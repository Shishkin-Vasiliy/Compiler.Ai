#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <ctype.h>
#include "colors.h"
#include "Common.h"
#include "Tree.h"
#include "DSL.h"
#include "Tools.h"
#include "Parser.h"
#include "Lexer.h"

int main(void)
{
    int p = 0;
    
    TreeLogCtx_t TreeLogCtx = {};
    LogInit(&TreeLogCtx);

    Tree_t Tree = {};

    Token_t Tokens[MAX_TOKENS] = {};

    ////   обернуть в функцию получения строки
    char buf[CODE_SIZE] = {};
    char ns[CODE_SIZE]  = {};
    int offset = 0;
    scanf("%[^$]%n", buf, &offset);
    buf[offset] = '$';
    ////
    Lexer(buf, ns, Tokens);
 
    //Tree.root = GetG(&Tree, Tokens, ns, &p);

    //TreeDump(&Tree, &TreeLogCtx);

    LogDeinit(&TreeLogCtx);
    TreeDtor(&Tree);

    return 0;
}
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


    Token_t tokens[MAX_TOKENS] = {};

    char buf[DATA_SIZE] = {};
    int offset = 0;
    scanf("%[^$]%n", buf, &offset);
    buf[offset] = '$';
    Lexer(buf, &p, tokens);

    //for (int i = 0; i < 10; i++)
    //{
    //    printf("Token[%d]:\n", i);
    //    printf("type = %d\n", tokens[i].type);
    //    printf("data = %lg\n\n", tokens[i].data);
    //}

    //tokens[0] = {
    //    .type = VAR,
    //    .data = 1
    //};
    //tokens[1] = {
    //    .type = OP,
    //    .data = ASSIGN
    //};
    //tokens[2] = {
    //    .type = NUM,
    //    .data = 6
    //};
    //tokens[3] = {
    //    .type = OP,
    //    .data = IF
    //};
    //tokens[4] = {
    //    .type = OP,
    //    .data = OBR
    //};
    //tokens[5] = {
    //    .type = NUM,
    //    .data = 3
    //};
    //tokens[6] = {
    //    .type = OP,
    //    .data = CBR
    //};
    //tokens[7] = {
    //    .type = VAR,
    //    .data = 2
    //};
    //tokens[8] = {
    //    .type = OP,
    //    .data = ASSIGN
    //};
    //tokens[9] = {
    //    .type = NUM,
    //    .data = 5
    //};
    //tokens[10] = {
    //    .type = OP,
    //    .data = TERMINAL
    //};

    p = 0; 

    Tree.root = GetG(&Tree, tokens, &p);

    TreeDump(&Tree, &TreeLogCtx);

    LogDeinit(&TreeLogCtx);
    TreeDtor(&Tree);

    return 0;
}
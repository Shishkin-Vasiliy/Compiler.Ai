#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <stdarg.h>
#include <unistd.h>
#include <ctype.h>
#include <math.h>

typedef double TreeElem_t;

const TreeElem_t POIZON_VAL = 0x0D01B0EB;

const int DATA_SIZE  = 64;
const int MAX_VARS   = 100;
const int MAX_FUNCS  = 100;
const int MAX_TOKENS = 1000;
const int CODE_SIZE  = 1000000;
const TreeElem_t ERROR_VAL = 0xFFFFFFFF;

enum Type_t {
    OP,
    NUM,
    KEYWORD,
    NAME,
    DIVIDER,
    TERMINAL,
    UNKNOWN_TYPE
};
 
enum Operator_t {
    ADD,
    SUB,
    MUL,
    DIV,
    POW,
    ASSIGN,
    OBR,
    CBR,
    FOBR,
    FCBR,
    OP_COUNT
};

enum KeyWord_t {
    IF,
    WHILE,
    FUNC,
    KEYWORD_COUNT
};

enum FuncOrVar_t {
    FuncName = 1,
    VarName  = 2
}

struct NameNode
{
    char *name;
    FuncOrVar_t type;
    int index;
};

union Value_t
{
    TreeElem_t num;
    NameNode name;
    Operator_t op;
    KeyWord_t keyword;
};


enum IsOptimized_t {
    TREE_IS_OPTIMIZED,
    TREE_IS_CHANGING
};

struct TreeNode_t {
    Type_t type;
    TreeElem_t data;
    TreeNode_t *left;
    TreeNode_t *right;
};

struct Var_t {
    int num;
    char *name;
};

struct Func_t {
    int num;
    char *name;
};

struct Vars {
    Var_t VarTable[MAX_VARS];
    int size;
};

struct Funcs {
    Func_t FuncTable[MAX_FUNCS];
    int size;
};

struct NameTable_t {
    Vars *Vars;
    Funcs *Funcs;
};

struct Tree_t {
    TreeNode_t *root;
    NameTable_t *NameTable;
};

struct Token_t {
    Type_t type;
    Value_t value;
};

struct KeyWordCtx_t {
    const char *name;
    KeyWord_t KeyWord;
};

enum TreeErr_t {
    TREE_OK,
    CALLOC_FAIL,
    BAD_PTR,
    FILE_OPEN_FAIL,
    TREE_EMPTY,
    TREE_CORRUPTED
};

struct TreeLogCtx_t {
    char **pict_index;
    size_t num_picts;
};

#endif
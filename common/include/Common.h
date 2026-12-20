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
#include <assert.h>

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
    COMA,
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
    RETURN,
    KEYWORD_COUNT
};

enum FuncOrVar_t {
    FuncName = 1,
    VarName  = 2
};

struct NameNode_t
{
    char *name;
    FuncOrVar_t type;
    int index;
};

union Value_t
{
    TreeElem_t num;
    NameNode_t name;
    Operator_t op;
    KeyWord_t keyword;
};

enum IsOptimized_t {
    TREE_IS_OPTIMIZED,
    TREE_IS_CHANGING
};

struct TreeNode_t {
    Type_t type;
    Value_t value;
    TreeNode_t *left;
    TreeNode_t *right;
};

struct Var_t {
    char *name;
    int offset;
};

struct VarsCtx_t {
    Var_t VarTable[MAX_VARS];
    int size;
};

struct Func_t {
    char *name;
    VarsCtx_t *Vars;
};

struct FuncsCtx_t {
    Func_t FuncTable[MAX_FUNCS];
    int size;
};

struct NameTable_t {
    VarsCtx_t *Vars;
    FuncsCtx_t *Funcs;
    VarsCtx_t *GlobalVars;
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

struct LabelCountCtx_t {
    int if_count;
    int while_count;
    int call_count;
};

#endif
#include "Common.h"
#include "Tree.h"
#include "Dump.h"
#include "colors.h"
#include "Tools.h"

int LogInit(TreeLogCtx_t *TreeLogCtx)
{
    const int MAX_PICTS = 16;

    int DirNotFound = system("[ -d Log ]");

    if (DirNotFound)
    {
        int err = system("mkdir Log");
        if (err)
        {
            return EOF;
        }
    }
    else 
    {
        system("rm -f Log/*");
    }

    TreeLogCtx->pict_index = (char **)calloc(MAX_PICTS, sizeof(char *));
    if (!TreeLogCtx->pict_index)
        return EOF;
    
    return 0;
}

int LogDeinit(TreeLogCtx_t *TreeLogCtx)
{
    for (size_t i = 0; i < TreeLogCtx->num_picts; i++)
        free(TreeLogCtx->pict_index[i]);

    free(TreeLogCtx->pict_index);

    return 0;
}

int TreeDump(Tree_t *Tree, TreeLogCtx_t *TreeLogCtx)
{
    const int PATH_SIZE    = 30;
    const int COMMAND_SIZE = 80;

    char dot_path[PATH_SIZE]   = {};
    char png_path[PATH_SIZE]   = {};
    char command[COMMAND_SIZE] = {};

    size_t num_picts = TreeLogCtx->num_picts;

    SlowPrintf("TreeDump processing...\n");

    snprintf(dot_path, PATH_SIZE, "Log/pict_%lu.dot", num_picts);

    FILE *dot_fp = fopen(dot_path, "w");
    if (!dot_fp)
        return EOF;

    ConstructDot(Tree, dot_fp);
    fclose(dot_fp);

    snprintf(command, COMMAND_SIZE, "dot %s -Tpng -o Log/pict_%lu.png", dot_path, num_picts);
    system(command);

    snprintf(png_path, PATH_SIZE, "pict_%lu.png", num_picts);

    char *temp = strdup(png_path);
    if (!temp)
        return EOF;

    TreeLogCtx->pict_index[num_picts] = temp;
    TreeLogCtx->num_picts++;

    SlowPrintf("TreeDump complete!\n");

    return 0;
}

void ConstructDot(Tree_t *Tree, FILE *fp)
{
    if (!fp)
        return;

    fprintf(fp, "digraph {\n");
    fprintf(fp, "bgcolor=\"#FFE4E1\";\n");
    fprintf(fp, "rankdir=TB;\n");      
    fprintf(fp, "nodesep=0.8;\n");
    fprintf(fp, "ranksep=0.9;\n");

    DescribeTree(Tree, Tree->root, fp);

    fprintf(fp, "}\n");
}

typedef void (*Dot_t)(TreeNode_t *Curr, FILE *fp);

static Dot_t DotOperatorTable[] = {
    dot_ADD,
    dot_SUB,
    dot_MUL,
    dot_DIV,
    dot_POW,
    dot_ASSIGN
}; 

static Dot_t DotKeyWordTable[] = {
    dot_IF,
    dot_WHILE,
    dot_FUNC,
    dot_RETURN
};

void DescribeTree(Tree_t *Tree, TreeNode_t *Curr, FILE *fp)
{
    assert(Curr);

    DescribeNodes(Tree, Curr, fp);
    DescribeEdges(Tree, Curr, fp);
}

void DescribeNodes(Tree_t *Tree, TreeNode_t *Curr, FILE *fp)
{
    assert(Curr);

    switch(Curr->type)
    {
        case OP:      DotOperatorTable[Curr->value.op](Curr, fp);      break;
        case NUM:     dot_NUM(Curr, fp);                               break;
        case KEYWORD: DotKeyWordTable[Curr->value.keyword](Curr, fp);  break;
        case NAME:    dot_NAME(Tree->NameTable, Curr, fp);             break;
        case DIVIDER: dot_DIVIDER(Curr, fp);                           break;
        case COMA:    dot_COMA(Curr, fp);                              break;
        default: ;
    }

    if (Curr == Tree->root)
        fprintf(fp, "{ rank=source; node_%p };\n", Tree->root);
    if (Curr->left)
        DescribeNodes(Tree, Curr->left, fp);
    if (Curr->right)
        DescribeNodes(Tree, Curr->right, fp);

    if (!(Curr->left) && !(Curr->right))
        fprintf(fp, "{ rank=sink; node_%p };\n", Curr);
}

void DescribeEdges(Tree_t *Tree, TreeNode_t *Curr, FILE *fp)
{
    assert(Curr);

    if (!Curr->left && !Curr->right)
        return;

    if (Curr->left)
    {
        fprintf(fp, "edge [color=\"#FFFFFF\"];\n");
        fprintf(fp, "node_%p:sw -> node_%p:n [color=\"#228B22\"];\n", Curr, Curr->left);
    }
    if (Curr->right)
    {
        fprintf(fp, "edge [color=\"#FFFFFF\"];\n");
        fprintf(fp, "node_%p:se -> node_%p:n [color=\"#228B22\"];\n", Curr, Curr->right);       
    }
 
    if (Curr->left)
        DescribeEdges(Tree, Curr->left, fp);
    if (Curr->right)
        DescribeEdges(Tree, Curr->right, fp);
}

void WriteAstToFile(NameTable_t *NameTable, TreeNode_t *Node, FILE *fp)
{
    if (!Node)
        return;

    fprintf(fp, "(");

    switch(Node->type)
    {
        case OP:
        {
            switch(Node->value.op)
            {
                case ADD:    fprintf(fp, "+");    break;
                case SUB:    fprintf(fp, "-");    break;
                case MUL:    fprintf(fp, "*");    break;
                case DIV:    fprintf(fp, "/");    break;
                case POW:    fprintf(fp, "^");    break;
                case ASSIGN: fprintf(fp, "=");    break;
                case OBR:  
                case CBR:  
                case FOBR: 
                case FCBR:
                default: ;
            }
            break;
        }
        case KEYWORD:
        {
            switch(Node->value.keyword)
            {
                case IF:     fprintf(fp, "if");     break;
                case WHILE:  fprintf(fp, "while");  break;
                case FUNC:   fprintf(fp, "func");   break;
                case RETURN: fprintf(fp, "return"); break;
                default: ;
            }
            break;
        }
        case NAME:
        {
            if (Node->value.name.type == FuncName)
                fprintf(fp, "%s", NameTable->Funcs->FuncTable[Node->value.name.index].name);
            else 
                fprintf(fp, "%s", NameTable->Vars->VarTable[Node->value.name.index].name);
            break;
        }
        case NUM:
            fprintf(fp, "%lg", Node->value.num);
            break;

        case COMA:
            fprintf(fp, ",");
            break;

        case DIVIDER:
            fprintf(fp, ";");
            break;
            
        default: ;
    }

    if (Node->left)
        WriteAstToFile(NameTable, Node->left, fp);
    else if (Node->left == NULL && Node->right != NULL)
        fprintf(fp, "()");
    if (Node->right)
        WriteAstToFile(NameTable, Node->right, fp);
    else if (Node->right == NULL && Node->left != NULL)
        fprintf(fp, "()");

    fprintf(fp, ")");
}

void WriteFuncsToFile(NameTable_t *NameTable, FILE *fp)
{
    int i = 0;
    for (; i < NameTable->Funcs->size - 1; i++)
    {
        if (NameTable->Funcs->FuncTable[i].name != NULL)
            fprintf(fp, "%s ", NameTable->Funcs->FuncTable[i].name);
        else 
            fprintf(fp, "(nil) ");
    }

    if (NameTable->Funcs->FuncTable[i].name != NULL)
        fprintf(fp, "%s", NameTable->Funcs->FuncTable[i].name);
    else if (NameTable->Funcs->size != 0)
        fprintf(fp, "(nil)");
}

void WriteVarsToFile(NameTable_t *NameTable, FILE *fp)
{
    int i = 0;
    for (; i < NameTable->Vars->size - 1; i++)
    {
        if (NameTable->Vars->VarTable[i].name != NULL)
            fprintf(fp, "%s ", NameTable->Vars->VarTable[i].name);
        else if (NameTable->Vars->size != 0) 
            fprintf(fp, "(nil) ");
    }

    if (NameTable->Vars->VarTable[i].name != NULL)
            fprintf(fp, "%s", NameTable->Vars->VarTable[i].name);
        else 
            fprintf(fp, "(nil)");
}

void dot_NUM(TreeNode_t *Curr, FILE *fp)
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { %lg }\"];\n", Curr->value.num);
}

void dot_ADD(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { + }\"];\n");
}

void dot_SUB(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { - }\"];\n");
}

void dot_MUL(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { * }\"];\n");
}

void dot_DIV(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { / }\"];\n");
}

void dot_POW(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { ^ }\"];\n");
}

void dot_ASSIGN(TreeNode_t *Curr, FILE *fp)
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { = }\"];\n");
}

void dot_IF(TreeNode_t *Curr, FILE *fp)
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { if }\"];\n");
}

void dot_WHILE(TreeNode_t *Curr, FILE *fp)
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { while }\"];\n");
}

void dot_FUNC(TreeNode_t *Curr, FILE *fp)
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { func }\"];\n");
}

void dot_RETURN   (TreeNode_t *Curr, FILE *fp)
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { return }\"];\n");
}

void dot_DIVIDER(TreeNode_t *Curr, FILE *fp)
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { ; }\"];\n");
}

void dot_COMA(TreeNode_t *Curr, FILE *fp)
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { , }\"];\n");    
}

void dot_NAME(NameTable_t *NameTable, TreeNode_t *Curr, FILE *fp)
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    if (Curr->value.name.type == FuncName)
        fprintf(fp, "       label=\"  { %s }\"];\n", NameTable->Funcs->FuncTable[Curr->value.name.index].name);
    else
        fprintf(fp, "       label=\"  { %s }\"];\n", NameTable->Vars->VarTable[Curr->value.name.index].name);
}
#include "Common.h"
#include "Tree.h"
#include "DSL.h"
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


typedef void (*DotOperator_t)(TreeNode_t *Curr, FILE *fp);

static DotOperator_t DotOperatorTable[] = {
    dot_ADD,
    dot_SUB,
    dot_MUL,
    dot_DIV,
    dot_POW,
    dot_SIN,
    dot_COS,
    dot_LOG,
    dot_ASSIGN,
    dot_IF,
    dot_WHILE,
    dot_OBR,
    dot_CBR,
    dot_DIVIDER
};  

void DescribeTree(Tree_t *Tree, TreeNode_t *Curr, FILE *fp)
{
    DescribeNodes(Tree, Curr, fp);
    DescribeEdges(Tree, Curr, fp);
}

void DescribeNodes(Tree_t *Tree, TreeNode_t *Curr, FILE *fp)
{
    if (Curr->type == OP)
        DotOperatorTable[(Operator_t)Curr->data](Curr, fp);

    else if (Curr->type == NUM)
    {
        fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
        fprintf(fp, "       label=\"  { NUM | %lg }\"];\n", Curr->data);
    }
    else
    {
        fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
        fprintf(fp, "       label=\"  { VAR | %d }\"];\n", Tree->VarList[(int)Curr->data].address);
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
    if (Curr->type == NUM || Curr->type == VAR)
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
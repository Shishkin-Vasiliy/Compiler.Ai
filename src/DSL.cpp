#include "Common.h"
#include "DSL.h"
#include "Tools.h"
#include "Tree.h"

void dot_ADD(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { OP | ADD }\"];\n");
}

void dot_SUB(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { OP | SUB }\"];\n");
}

void dot_MUL(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { OP | MUL }\"];\n");
}

void dot_DIV(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { OP | DIV }\"];\n");
}

void dot_POW(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { OP | POW }\"];\n");
}

void dot_SIN(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { OP | SIN }\"];\n");
}

void dot_COS(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { OP | COS }\"];\n");
}

void dot_LOG(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { OP | LOG }\"];\n");
}
#include "Common.h"
#include "DSL.h"
#include "Tools.h"
#include "Tree.h"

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

void dot_SIN(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { sin }\"];\n");
}

void dot_COS(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { cos }\"];\n");
}

void dot_LOG(TreeNode_t *Curr, FILE *fp) 
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { log }\"];\n");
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

void dot_OBR      (TreeNode_t *Curr, FILE *fp)
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { ( }\"];\n");
}

void dot_CBR      (TreeNode_t *Curr, FILE *fp)
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { ) }\"];\n");
}
void dot_DIVIDER   (TreeNode_t *Curr, FILE *fp)
{
    fprintf(fp, "node_%p [shape=Mrecord; style=filled; fillcolor=\"#DB7093\"; fontcolor=\"#FFFFFF\";\n", Curr);
    fprintf(fp, "       label=\"  { ; }\"];\n");
}
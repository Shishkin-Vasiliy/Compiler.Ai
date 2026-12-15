#include "Common.h"
#include "DSL.h"
#include "Tools.h"
#include "Tree.h"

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

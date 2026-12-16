#ifndef DUMP_H
#define DUMP_H

void dot_NUM      (TreeNode_t *Curr, FILE *fp);
void dot_ADD      (TreeNode_t *Curr, FILE *fp);
void dot_SUB      (TreeNode_t *Curr, FILE *fp);
void dot_MUL      (TreeNode_t *Curr, FILE *fp);
void dot_DIV      (TreeNode_t *Curr, FILE *fp);
void dot_POW      (TreeNode_t *Curr, FILE *fp);
void dot_ASSIGN   (TreeNode_t *Curr, FILE *fp);
void dot_IF       (TreeNode_t *Curr, FILE *fp);
void dot_WHILE    (TreeNode_t *Curr, FILE *fp);
void dot_FUNC     (TreeNode_t *Curr, FILE *fp);
void dot_RETURN   (TreeNode_t *Curr, FILE *fp);
void dot_DIVIDER  (TreeNode_t *Curr, FILE *fp);
void dot_COMA     (TreeNode_t *Curr, FILE *fp);
void dot_NAME     (NameTable_t *NameTable, TreeNode_t *Curr, FILE *fp);

void WriteFuncsToFile(NameTable_t *NameTable, FILE *fp);
void WriteVarsToFile(NameTable_t *NameTable, FILE *fp);

#endif
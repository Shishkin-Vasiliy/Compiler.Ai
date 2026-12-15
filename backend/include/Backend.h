#ifndef BACKEND_H
#define BACKEND_H

void TranslateToAsm(Tree_t *Tree);
void Translate(Tree_t *Tree, TreeNode_t *Curr, FILE *fp);

#endif
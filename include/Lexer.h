#ifndef LEXER_H
#define LEXER_H

#include "Common.h"

void Lexer(char *s, char *ns, Token_t Tokens[]);
void FirstPass(char *s, char *ns);
void SkipSpaces(char *s, int *i);
TreeElem_t ReadNum(char *s, int *p);
int ReadIdentifier(char *s, int *p, char *buf);
int ReadOperator(char *s, int *p, char *buf);

#endif
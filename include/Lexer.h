#ifndef LEXER_H
#define LEXER_H

#include "Common.h"

void Lexer(char *s, int *p, Token_t Tokens[]);
TreeElem_t ReadNum(char *s, int *p);
int ReadIdentifier(char *s, int *p, char *buf);
int ReadOperator(char *s, int *p, char *buf);

#endif
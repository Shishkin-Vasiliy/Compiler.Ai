#ifndef LEXER_H
#define LEXER_H

#include "Common.h"

void Lexer(char *s, char *ns, Token_t Tokens[]);
void FirstPass(char *s, char *ns);
void SkipSpaces(char *s, int *i);
TreeElem_t ReadNum(Token_t Tokens[], int *num_tokens, char *s, int *p);
int IsMathOp(char ch);
void ReadOperator(Token_t Tokens[], int *num_tokens, char *ns, int *p);
int ReadKeyWord(Token_t Tokens[], int *num_tokens, char *buf);
int ReadName(Token_t Tokens[], int *num_tokens, char *buf);

#endif
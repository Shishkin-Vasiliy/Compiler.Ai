#ifndef LEXER_H
#define LEXER_H

#include "Common.h"

int Lexer(char *s, char *ns, Token_t Tokens[]);
void RemoveComments(char *s, char *ns);
void SkipSpaces(char *s, int *i);
TreeElem_t ReadNum(Token_t Tokens[], int *num_tokens, char *s, int *p);
int IsMathOp(char ch);
void ReadOperator(Token_t Tokens[], int *num_tokens, char *ns, int *p);
void ReadDivider(Token_t Tokens[], int *num_tokens, char *s, int *p);
void ReadComa(Token_t Tokens[], int *num_tokens, char *ns, int *p);
void ReadWord(Token_t Tokens[], int *num_tokens, char *ns, int *p);
int ReadKeyWord(Token_t Tokens[], int *num_tokens, char *buf);
int ReadName(Token_t Tokens[], int *num_tokens, char *buf);

void PrintTokens(Token_t Tokens[], int num_tokens);
void FreeTokens(Token_t Tokens[], int num_tokens);

#endif
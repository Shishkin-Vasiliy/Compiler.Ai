#include "Lexer.h"

struct OperatorCtx_t {
    const char *name;
    Operator_t Op;
};

static const OperatorCtx_t OperatorTable[] = {
    {"+",     ADD},
    {"-",     SUB},
    {"*",     MUL},
    {"/",     DIV},
    {"^",     POW},
    {"sin",   SIN},
    {"cos",   COS},
    {"log",   LOG},
    {"=",     ASSIGN},
    {"if",    IF},
    {"while", WHILE},
    {"(",     OBR},
    {")",     CBR},
    {";",     DUMMY},
    {"$",     TERMINAL}
};

void Lexer(char *s, int *p, Token_t Tokens[])
{
    int num_tokens      = 0;
    int num_vars        = 0;
    char buf[DATA_SIZE] = {};
    int is_identifier   = 0;
    int is_operator     = 0;

    while (s[*p] != '$')
    {
        is_identifier   = 0;
        is_operator     = 0;

        if ('0' <= s[*p] && s[*p] <= '9')
        {
            TreeElem_t val = ReadNum(s, p);
            Tokens[num_tokens].type = NUM;
            Tokens[num_tokens].data = val;
            num_tokens++; 
            continue;
        }

        else
        {
            is_operator = ReadOperator(s, p, buf);

            if (is_operator)
            {
                for (int i = 0; i < OP_COUNT; i++)
                {
                    if (strcmp(buf, OperatorTable[i].name) == 0)
                    {
                        Tokens[num_tokens].type = OP;
                        Tokens[num_tokens].data = OperatorTable[i].Op;
                        num_tokens++;
                        break;
                    }
                }
            }

            if (!is_operator)
                is_identifier = ReadIdentifier(s, p, buf);

            if (is_identifier && !is_operator)
            {
                Tokens[num_tokens].type = VAR;
                Tokens[num_tokens].data = (TreeElem_t)num_vars;
                num_tokens++;
                num_vars++;
                continue;
            }
        }
    }

    Tokens[num_tokens].type = OP;
    Tokens[num_tokens].data = TERMINAL;
}

TreeElem_t ReadNum(char *s, int *p)
{
    TreeElem_t val  = 0;
    char *start_ptr = s + (*p);
    char *end_ptr   = s;

    val = strtod(start_ptr, &end_ptr);
    (*p) += end_ptr - start_ptr;

    if (end_ptr == start_ptr)
        return ERROR_VAL;

    return val;
}

int ReadIdentifier(char *s, int *p, char *buf)
{
    int is_identifier = 0;
    int num_elems = 0;

    while (strchr("+-*/^=();$", s[*p]) == NULL)
    {
        buf[num_elems] = s[*p];
        num_elems++;
        (*p)++;
    }
    buf[num_elems] = '\0';

    if (num_elems != 0)
        is_identifier = 1;

    return is_identifier;
}

int ReadOperator(char *s, int *p, char *buf)
{
    int is_operator = 0;

    switch(s[*p])
    {
        case '+': case '-': case '*': case '/': case '^': 
        case '=': case '(': case ')': case ';': case '$':
        {
            buf[0] = s[*p];
            buf[1] = '\0';
            is_operator = 1;
            (*p)++;
        }
        break;

        case 'i': case 'w': case 'c': case 's': case 'l':
        {
            int i = 0;
            while (strchr("+-*/^=();$", s[*p]) == NULL) 
            {
                buf[i] = s[*p];
                i++;
                (*p)++;
            }
            if (i != 0)
                is_operator = 1;
        }
        break;
    }

    return is_operator;
}
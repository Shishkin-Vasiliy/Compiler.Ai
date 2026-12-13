#include "Lexer.h"

static const KeyWordCtx_t KeyWordTable[] = {
    {"if",    IF},
    {"while", WHILE},
    {"func",  FUNC}
};

void Lexer(char *s, char *ns, Token_t Tokens[])
{
    int num_tokens      = 0;
    int p               = 0;

    FirstPass(s, ns);

    while (ns[p] != '$')
    {
        if (isdigit(ns[p]))
            ReadNum(Tokens, &num_tokens, ns, &p);
        else if (ns[p] == ';')
            ReadDivider(Tokens, &num_tokens, ns, &p);
        else if (IsMathOp(s[p]))
            ReadOperator(Tokens, &num_tokens, ns, &p);
        else 
            ReadWord(Tokens, &num_tokens, ns, &p);
    }

    Tokens[num_tokens].type = TERMINAL;
}

TreeElem_t ReadNum(Token_t Tokens[], int *num_tokens, char *s, int *p)
{
    TreeElem_t val  = 0;
    char *start_ptr = s + (*p);
    char *end_ptr   = s;

    val = strtod(start_ptr, &end_ptr);
    (*p) += end_ptr - start_ptr;

    if (end_ptr == start_ptr)
        return ERROR_VAL;

    Tokens[*num_tokens].type      = NUM;
    Tokens[*num_tokens].value.num = val; 
    
    (*num_tokens)++;

    return val;
}

void ReadDivider(Token_t Tokens[], int *num_tokens, char *s, int *p)
{
    Tokens[*num_tokens].type = DIVIDER;

    (*num_tokens)++;
    (*p)++;
}

int IsMathOp(char ch)
{
    if (strchr("+-*/^=()", ch) != NULL)
        return 1;
    return 0;
}

void ReadOperator(Token_t Tokens[], int *num_tokens, char *ns, int *p)
{
    char symbol = ns[*p];

    Tokens[*num_tokens].type = OP;

    switch(symbol)
    {
        case '+':
            Tokens[*num_tokens].value.op = ADD;
        break;

        case '-':
            Tokens[*num_tokens].value.op = SUB;
        break;

        case '*':
            Tokens[*num_tokens].value.op = MUL;
        break;

        case '/':
            Tokens[*num_tokens].value.op = DIV;
        break;

        case '^':
            Tokens[*num_tokens].value.op = POW;
        break;

        case '=':
            Tokens[*num_tokens].value.op = ASSIGN;
        break;

        case '(':
            Tokens[*num_tokens].value.op = OBR;
        break;

        case ')':
            Tokens[*num_tokens].value.op = CBR;
        break;

        case '{':
            Tokens[*num_tokens].value.op = FOBR;
        break;

        case '}':
            Tokens[*num_tokens].value.op = FCBR;
        break;

        default:
            ;
    }    

    (*num_tokens)++;
    (*p)++;
}

void ReadWord(Token_t Tokens[], int *num_tokens, char *ns, int *p);
{
    char buf[DATA_SIZE] = {};
    int i = 0;
    int is_keyword = 0;

    while (strchr("+-*/^=();$", s[*p]) == NULL)
    {
        buf[i] = ns[*p];
        num_elems++;
        (*p)++;
    }
    buf[num_elems] = '\0';

    is_keyword = ReadKeyWord(Tokens, num_tokens, buf);

    if (!is_keyword)
        is_name = ReadName(Tokens, num_tokens, buf);
}

int ReadKeyWord(Token_t Tokens[], int *num_tokens, char *buf)
{
    int is_keyword = 0;

    for (int i = 0; i < KEYWORD_COUNT; i++)
    {
        if (strcmp(buf, KeyWordTable) == 0)
        {
            Tokens[*num_tokens].type    = KEYWORD;
            Tokens[*num_tokens].keyword = (KeyWord_t)i; 
            (*num_tokens)++;
            is_keyword = 1;
            break;
        }
    }
}

int ReadName(Token_t Tokens[], int *num_tokens, char *buf)
{
    Tokens[*num_tokens].type       = NAME;
    Tokens[*num_tokens].value.name = strdup(buf);
    (*num_tokens)++;
    
    return 0;
}

void FirstPass(char *s, char *ns)
{
    int i = 0;
    int j = 0;

    while (s[i] != '$' && i < CODE_SIZE - 1)
    {
        SkipSpaces(s, &i);

        if (s[i] == '/' && s[i + 1] == '*')
        {
            i += 2;
            while (s[i] != '*' && s[i + 1] != '/')
                i++;
            i += 2;

            SkipSpaces(s, &i);
        }

        ns[j] = s[i];
        j++;
        i++;
    }

    ns[j] = '$';
}

void SkipSpaces(char *s, int *i)
{
    while (isspace(s[*i]))
        (*i)++;
}
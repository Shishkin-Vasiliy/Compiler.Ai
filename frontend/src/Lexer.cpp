#include "Lexer.h"
#include "Tools.h"

static const KeyWordCtx_t KeyWordTable[] = {
    {"if",     IF},
    {"while",  WHILE},
    {"func",   FUNC},
    {"return", RETURN}
};

int Lexer(char *s, char *ns, Token_t Tokens[])
{
    int num_tokens      = 0;
    int p               = 0;

    RemoveComments(s, ns);

    while (ns[p] != '$')
    {
        SkipSpaces(s, &p);

        if (isdigit(ns[p]))
            ReadNum(Tokens, &num_tokens, ns, &p);
        else if (ns[p] == ';')
            ReadDivider(Tokens, &num_tokens, ns, &p);
        else if (ns[p] == ',')
            ReadComa(Tokens, &num_tokens, ns, &p);
        else if (IsMathOp(s[p]))
            ReadOperator(Tokens, &num_tokens, ns, &p);
        else 
            ReadWord(Tokens, &num_tokens, ns, &p);

        SkipSpaces(s, &p);
    }

    Tokens[num_tokens].type = TERMINAL;

    PrintTokens(Tokens, num_tokens);

    return num_tokens;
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

void ReadComa(Token_t Tokens[], int *num_tokens, char *ns, int *p)
{
    Tokens[*num_tokens].type = COMA;

    (*num_tokens)++;
    (*p)++;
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

void ReadWord(Token_t Tokens[], int *num_tokens, char *ns, int *p)
{
    char buf[DATA_SIZE] = {};
    int i = 0;
    int is_keyword = 0;

    while (strchr("+-*/^=(){};,$", ns[*p]) == NULL && !isspace(ns[*p]))
    {
        buf[i] = ns[*p];
        i++;
        (*p)++;
    }
    buf[i] = '\0';  ////////////////////

    is_keyword = ReadKeyWord(Tokens, num_tokens, buf);

    if (!is_keyword)
        int is_name = ReadName(Tokens, num_tokens, buf);
}

int ReadKeyWord(Token_t Tokens[], int *num_tokens, char *buf)
{
    int is_keyword = 0;

    for (int i = 0; i < KEYWORD_COUNT; i++)
    {
        if (strcmp(buf, KeyWordTable[i].name) == 0)
        {
            Tokens[*num_tokens].type          = KEYWORD;
            Tokens[*num_tokens].value.keyword = (KeyWord_t)i; 
            (*num_tokens)++;
            is_keyword = 1;
            break;
        }
    }

    return is_keyword;
}

int ReadName(Token_t Tokens[], int *num_tokens, char *buf)
{
    Tokens[*num_tokens].type            = NAME;
    Tokens[*num_tokens].value.name.name = strdup(buf);
    (*num_tokens)++;
    
    return 0;
}

void RemoveComments(char *s, char *ns)
{
    int i = 0;
    int j = 0;

    while (s[i] != '$' && i < CODE_SIZE - 1)
    {
        if (s[i] == '/' && s[i + 1] == '*')
        {
            i += 2;
            while (s[i] != '*' && s[i + 1] != '/')
                i++;
            i += 2;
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

void PrintTokens(Token_t Tokens[], int num_tokens)
{
    for (int i = 0; i <= num_tokens; i++)
    {
        switch(Tokens[i].type)
        {
            case OP:
            {
                printf("OP\n");
                switch(Tokens[i].value.op)
                {
                    case ADD:
                    {
                        printf("+\n\n");
                        break;
                    }
                    case SUB:
                    {
                        printf("-\n\n");
                        break;
                    }
                    case MUL:
                    {
                        printf("*\n\n");
                        break;
                    }
                    case DIV:
                    {
                        printf("/\n\n");
                        break;
                    }
                    case POW:
                    {
                        printf("^\n\n");
                        break;
                    }
                    case ASSIGN:
                    {
                        printf("=\n\n");
                        break;
                    }
                    case OBR:
                    {
                        printf("(\n\n");
                        break;
                    }
                    case CBR:
                    {
                        printf(")\n\n");
                        break;
                    }
                    case FOBR:
                    {
                        printf("{\n\n");
                        break;
                    }
                    case FCBR:
                    {
                        printf("}\n\n");
                        break;
                    }
                    default:
                        ;
                }
                break;
            }
            case NUM:
            {
                printf("NUM\n");
                printf("%lg\n\n", Tokens[i].value.num);
                break;
            }
            case KEYWORD:
            {
                printf("KEYWORD\n");
                switch(Tokens[i].value.keyword)
                {
                    case IF:
                    {
                        printf("if\n\n");
                        break;
                    }
                    case WHILE:
                    {
                        printf("while\n\n");
                        break;
                    }
                    case FUNC:
                    {
                        printf("func\n\n");
                        break;
                    }
                    case RETURN:
                    {
                        printf("return\n\n");
                        break;
                    }
                    default:
                        ;
                }
                break;
            }
            case NAME:
            {
                printf("NAME\n");
                printf("%s\n\n", Tokens[i].value.name.name);
                break;
            }
            case DIVIDER:
            {
                printf("DIVIDER\n");
                printf(";\n\n");
                break;
            }
            case COMA:
            {
                printf("COMA\n");
                printf(",\n\n");
                break;
            }
            case TERMINAL:
            {
                printf("TERMINAL\n");
                printf("$\n\n");
                break;
            }
            default:
                ;
        }
    }
}

void FreeTokens(Token_t Tokens[], int num_tokens)
{
    for (int i = 0; i < num_tokens; i++)
    {
        if (Tokens[i].type == NAME && Tokens[i].value.name.name != NULL)
        {
            free(Tokens[i].value.name.name);
            Tokens[i].value.name.name = NULL;
        }
    }
}
#include "Common.h"
#include "Tools.h"

void SlowPrintf(const char *fmt, ...)
{
    const int MAX_STR = 256;
    const int SLEEP_TIME = 10000;

    char buf[MAX_STR] = {};
    va_list args = {};

    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    va_end(args);
    
    char *ptr = buf;

    for (; *ptr; ptr++)
    {
        printf("%c", *ptr);
        fflush(stdout);

        usleep(SLEEP_TIME);
    }
}

int HashString(char *s)
{
    int i = 0;
    unsigned long long int Hash = 0;

    for (; s[i] != '\0'; i++)
    {
        Hash = ((Hash << 5) - Hash) + (unsigned long long)s[i];
    }

    return (int)(Hash % MAX_VARS);
}

size_t ReadFromFile(char **buf, const char *file_name)
{   
    FILE *fp = fopen(file_name, "r");
    if (!fp)
        return 0;

    ssize_t file_size = GetFileSize(file_name);

    *buf = (char *)calloc((size_t)file_size + 1, sizeof(char));
    if (!(*buf))
        return 0;

    size_t count      = fread(*buf, sizeof(char), (size_t)file_size + 1, fp);

    fclose(fp);

    return count;
}

ssize_t GetFileSize(const char *file_name)
{
    struct stat stat_buf = {};
    stat(file_name, &stat_buf);

    return stat_buf.st_size;
}

int IsMathOp(char ch)
{
    if (strchr("+-*/^=(){}", ch) != NULL)
        return 1;
    return 0;
}

void PrintNode(TreeNode_t *Curr)
{
    switch(Curr->type)
    {
        case OP:
        {
            printf("OP\n");
            switch(Curr->value.op)
            {
                case ADD:    printf("+\n");   break;
                case SUB:    printf("-\n");   break;
                case MUL:    printf("*\n");   break;
                case DIV:    printf("/\n");   break;
                case POW:    printf("^\n");   break;
                case ASSIGN: printf("=\n");   break;
                default: ;
            }
            break;
        }
        case NUM:
        {
            printf("NUM\n");
            printf("%lg\n", Curr->value.num);
            break;
        }
        case KEYWORD:
        {
            printf("KEYWORD\n");
            switch(Curr->value.keyword)
            {
                case IF:    printf("if\n");    break;
                case WHILE: printf("while\n"); break;
                case FUNC:  printf("func\n");  break;
                default: ;
            }
            break;
        }
        case NAME:
        {
            printf("NAME\n");
            printf("%d\n", Curr->value.name.index);  
            break;
        }
        case DIVIDER:
        {
            printf("DIVIDER\n");
            printf(";\n");
            break;
        } 
        case COMA:
        {
            printf("COMA\n");
            printf(",\n");
            break;
        }
        case UNKNOWN_TYPE:
            printf("UEBAN\n");
            break;
    }
    printf("left  = %p\n", Curr->left);
    printf("right = %p\n\n", Curr->right);
}
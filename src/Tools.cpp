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
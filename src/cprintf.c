#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdarg.h>
#define NULL ((void *)0)


/*Converting an integer to a string returns the digits count*/
int itoc(int num, unsigned char *str)
{
    int i = 0;
    int isNegative = 0;
    unsigned char *c, *s;
            
    if(num == 0)
    {
        str[i] = 48;
        str[++i] = '\0';//null termination
    }

    if(num < 0)
    {
        isNegative = 1;
        num *= -1;
    }

    while(num != 0)
    {
        /*The digits be processed in a reverse order to avoid fractions*/
        int digit = num % 10;
        str[i++] = digit + '0';
        num /= 10;
    }
    
    if(isNegative)
    {
        str[i++] = '-';

    }

    /* Reversing the string*/
    c = str+(i-1);

    for(s = str; s < c; s++, c--)
    {
        *s ^= *c;
        *c ^= *s;
        *s ^= *c;
    }

    s = NULL;
    c = NULL;
    return i;
}



/*Implementation of the custom print function*/
int cprintf(const char *__restrict__ format, ...)
{
    va_list ap;
    va_start(ap, format);
    int count;
    unsigned char buf[12];

    
    int length = 0;
    char *f = format;
    while(*f != '\0')
    {
        if(*f == '%')
        {
            f++; /*Consuming the string to the next character*/
            switch(*f)
            {
                case 'i':
                /*This is an int specifier*/
                int num = va_arg(ap, int);
                length = itoc(num, buf);
                write(1, buf, length);
                f++;
                break;
            }
        }
        write(1, f, 1);
        f++;
    }
    va_end(ap);
    
}

int main(void)
{
    cprintf("hello world %i today", 13530);
}
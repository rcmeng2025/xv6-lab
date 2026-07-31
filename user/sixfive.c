#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"
#include <stddef.h>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(2, "usage: sixfive [text file name]\n");
        exit(1);
    }
    for (int i = 1; i < argc; i++)
    {
        int fd;
        if ((fd = open(argv[i], O_RDONLY)) < 0)
        {
            fprintf(2, "file not exists!\n");
        }
        // fprintf(1, "fd=%d\n", fd);
        char ch;
        int n;
        int num = 0;
        int has_digit = 0;
        int has_alpha = 0;
        int printed = 1;
        char *separators = "-\r\t\n./,";
        char buf[512];
        while ((n = read(fd, buf, sizeof(buf))) > 0)
        {
            for (int j = 0; j < n; j++)
            {
                ch = buf[j];
                if ('0' <= ch && ch <= '9' && !has_alpha)
                {
                    has_digit = 1;
                    num = num * 10 + ch - '0';
                    printed = 0;
                }
                else if (strchr(separators, ch))
                {
                    if (!has_alpha && has_digit)
                    {
                        if (num % 5 == 0 || num % 6 == 0)
                        {
                            fprintf(1, "%d\n", num);
                            printed = 1;
                        }
                    }
                    num = 0;
                    has_alpha = 0;
                    has_digit = 0;
                }
                else
                {
                    has_alpha = 1;
                }
            }
        }
        if (!printed)
        {
            fprintf(1, "%d\n", num);
        }
        if (n < 0)
        {
            fprintf(2, "read file fail!\n");
        }
        close(fd);
    }

    exit(0);
}
/*
** EPITECH PROJECT, 2025
** disp_stdarg.c
** File description:
** Displays either a string, a int or a char.
*/
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <time.h>
#include <dirent.h>
#include "include/my.h"

int type(const char c)
{
    if (c == 'i')
        return my_putchar(c);
    return 0;
}

int my_ls(char *argv)
{
    struct stat sb;
    int fd = 0;

    if (argv == NULL) {
        fd = opendir(".");
        readdir(fd);
        closedir(".");
        return 0;
    }
    if (stat(argv, &sb) != -1)
        return info_file(argv);
    for (int i = 0; argv[i] != '\0'; i++) {
        type(argv[i]);
    }
    return 1;
}

int main(int argc, char *argv[])
{
    my_ls(argv[1]);
    return 0;
}

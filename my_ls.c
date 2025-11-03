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

void print_working_directory(char *argv[])
{
    DIR *dirp;
    struct dirent *dp;

    dirp = opendir(".");
    while ((dp = readdir(dirp)) != NULL) {
        if (dp->d_name[0] != '.') {
            my_putstr(dp->d_name);
            my_putchar(' ');
        }
    }
    closedir(dirp);
    my_putchar('\n');
}

int my_ls(char *argv[])
{
    struct stat sb;
    int fd = 0;

    if (argv[1][0] == '.') {
        print_working_directory(argv);
        return 0;
    }
    if (stat(argv[1], &sb) != -1)
        return info_file(argv[1]);
    for (int i = 0; argv[1][i] != '\0'; i++) {
        type(argv[1][i]);
    }
    return 1;
}

int main(int argc, char *argv[])
{
    my_ls(argv);
    return 0;
}

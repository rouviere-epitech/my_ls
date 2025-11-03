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

static char *alpha_tri(int y, int save_pos, char **array, int z)
{
    char *max = malloc(64 * sizeof(char));
    int i = 0;

    max = "z";
    for (int x = 0; x <= save_pos; x++) {
        // while (array[x][i] == max[i])
        //     i++;
        if (array[x][i] < max[i])
            max = array[x];
        i = 0;
    }
    while (array[z] != max)
        z++;
    array[z] = "xxxxxxxxxx";
    return max;
}

static void correct_array(int pos, int z, char *max, char **array)
{
    char **correct_array = malloc(1000);
    int save_pos = pos - 1;

    for (int y = 0; y <= save_pos; y++) {
        z = 0;
        max = alpha_tri(y, save_pos, array, z);
        correct_array[y] = max;
    }
    for (int a = 0; a != save_pos + 1; a++) {
        my_putstr(correct_array[a]);
        my_putchar(' ');
    }
    free(correct_array);
}

static void print_working_directory(char *argv)
{
    DIR *dirp;
    struct dirent *dp;
    char **array = malloc(1000);
    char *max = malloc(64 * sizeof(char));
    int pos = 0;
    int z = 0;

    dirp = opendir(argv);
    dp = readdir(dirp);
    while (dp != NULL) {
        if (dp->d_name[0] != '.') {
            array[pos] = dp->d_name;
            pos++;
        }
        dp = readdir(dirp);
    }
    correct_array(pos, z, max, array);
    free(array);
    closedir(dirp);
}

static void print_working_directory_with_a(char *argv)
{
    DIR *dirp;
    struct dirent *dp;
    char **array = malloc(1000);
    char *max = malloc(64 * sizeof(char));
    int pos = 0;
    int z = 0;

    dirp = opendir(argv);
    dp = readdir(dirp);
    while (dp != NULL) {
        array[pos] = dp->d_name;
        pos++;
        dp = readdir(dirp);
    }
    correct_array(pos, z, max, array);
    free(array);
    closedir(dirp);
}

static int type(char *argv[])
{
    if (argv[1][0] == '-' && argv[1][1] == 'a')
        print_working_directory_with_a(argv[2]);
    my_putchar('\n');
    return 0;
}

int my_ls(char *argv[])
{
    struct stat sb;
    int fd = 0;

    if (argv[1][0] == '.') {
        print_working_directory(argv[1]);
        my_putchar('\n');
        return 0;
    }
    if (stat(argv[1], &sb) != -1) {
        print_working_directory(argv[1]);
        my_putchar('\n');
        return 0;
    }
    type(argv);
    return 1;
}

int main(int argc, char *argv[])
{
    my_ls(argv);
    return 0;
}

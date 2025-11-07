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

static int decaps_alpha(int x, char *str, int i)
{
    x = str[i];
    if (x > 64 && x < 91)
        x += 32;
    return x;
}

static char try_first_letter(char c, char *str, int i)
{
    c = decaps_alpha(c, str, i);
    if (str[0] == '.' && str[1] != '.')
        c = str[1];
    return c;
}

static char *compare_strings(int save_pos, char **array, char *max, int i)
{
    int t = 0;
    int a = 0;

    for (int x = 0; x <= save_pos; x++) {
        i = 0;
        a = 0;
        a = try_first_letter(a, max, i);
        t = try_first_letter(t, array[x], i);
        while (t == max[i]) {
            i++;
            t = decaps_alpha(t, array[x], i);
            a = decaps_alpha(a, max, i);
        }
        if (t < a)
            max = array[x];
        i = 0;
    }
    return max;
}

static char *alpha_tri(int y, int save_pos, char **array, int z)
{
    char *max = malloc(64 * sizeof(char));
    int i = 0;
    int t = 0;
    int a = 0;

    max = "{";
    max = compare_strings(save_pos, array, max, i);
    while (array[z] != max)
        z++;
    array[z] = "{";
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
        my_putstr("  ");
    }
    free(correct_array);
}

static int print_working_directory(char *argv)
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
    return my_putchar('\n');;
}

static int print_working_directory_with_a(char *argv)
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
    return my_putchar('\n');;
}

static int type(char *argv[])
{
    if (argv[1][0] == '-' && argv[1][1] == 'a' && argv[2] == NULL)
        return print_working_directory_with_a(".");
    if (argv[1][0] == '-' && argv[1][1] == 'a')
        return print_working_directory_with_a(argv[2]);
    return 84;
}

int my_ls(char *argv[])
{
    struct stat sb;
    int fd = 0;

    if (argv[1][0] == '-' && argv[1][1] == 'd' && argv[2] == NULL)
        return my_putstr(".\n");
    if (argv[1][0] == '-' && argv[1][1] == 'd' && stat(argv[2], &sb) != -1) {
        my_putstr(argv[2]);
        return my_putchar('\n');
    }
    if (argv[1] == NULL)
        return print_working_directory(".");
    if (argv[1][0] == '.')
        return print_working_directory(argv[1]);
    if (stat(argv[1], &sb) != -1)
        return print_working_directory(argv[1]);
    if (argv[1][0] == '-' && argv[1][1] == 'a' && argv[2] == NULL)
        return print_working_directory_with_a(".");
    if (argv[1][0] == '-' && argv[1][1] == 'a' && stat(argv[2], &sb) != -1)
        return print_working_directory_with_a(argv[2]);
    return 84;
}

int main(int argc, char *argv[])
{
    return my_ls(argv);;
}

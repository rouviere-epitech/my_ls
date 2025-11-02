/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <time.h>
#include "my.h"

static void my_switchcase_part2(struct stat *sb)
{
    if (S_ISLNK(sb->st_mode)) {
        my_putstr("l\n");
        return;
    }
    if (S_ISREG(sb->st_mode)) {
        my_putstr("f\n");
        return;
    }
    if (S_ISFIFO(sb->st_mode)) {
        my_putstr("p\n");
        return;
    }
}

static void my_switchcase_part1(struct stat *sb)
{
    if (S_ISBLK(sb->st_mode)) {
        my_putstr("b\n");
        return;
    }
    if (S_ISCHR(sb->st_mode)) {
        my_putstr("c\n");
        return;
    }
    if (S_ISDIR(sb->st_mode)) {
        my_putstr("d\n");
        return;
    }
    if (S_ISSOCK(sb->st_mode)) {
        my_putstr("s\n");
        return;
    }
    my_switchcase_part2(sb);
}

static void head(char *str, int pos, struct stat *sb)
{
    my_putstr("Name : ");
    if (str[0] == '.' && str[1] == '/' && str[2] == '\0') {
        my_putstr(str);
        my_putchar('\n');
        my_putstr("Type : ");
        return;
    }
    while (str[pos - 1] == '/')
        pos--;
    while (str[pos - 1] != '/' && pos != 0)
        pos--;
    for (int i = 0; str[i] != '\0'; pos++) {
        str[i] = str[pos];
        i++;
    }
    my_putstr(str);
    my_putchar('\n');
    my_putstr("Type : ");
}

static void body(struct stat *sb)
{
    my_putstr("Inode: ");
    my_put_nbr((uintmax_t) sb->st_ino, 0);
    my_putchar('\n');
    my_putstr("Hardlink: ");
    my_put_nbr((uintmax_t) sb->st_nlink, 0);
    my_putchar('\n');
    my_putstr("Size: ");
    my_put_nbr((intmax_t) sb->st_size, 0);
    my_putchar('\n');
    my_putstr("Allocated space: ");
    my_put_nbr((intmax_t) sb->st_blocks * 512, 0);
    my_putchar('\n');
    my_putstr("Minor: ");
    if (S_ISCHR(sb->st_mode) || S_ISBLK(sb->st_mode))
        my_put_nbr(minor(sb->st_rdev), 0);
    else
        my_putstr("N/A");
    my_putchar('\n');
}

static void bottom(struct stat *sb)
{
    my_putstr("Major: ");
    if (S_ISCHR(sb->st_mode) || S_ISBLK(sb->st_mode))
        my_put_nbr(major(sb->st_rdev), 0);
    else
        my_putstr("N/A");
    my_putchar('\n');
    my_putstr("UID: ");
    my_put_nbr((uintmax_t) sb->st_uid, 0);
    my_putstr("\nGID: ");
    my_put_nbr((uintmax_t) sb->st_gid, 0);
    my_putchar('\n');
}

int info_file(char *str)
{
    struct stat sb;
    char *buffer = str;
    int pos = my_strlen(buffer);

    if (stat(buffer, &sb) == -2)
        return 84;
    head(buffer, pos, &sb);
    my_switchcase_part1(&sb);
    body(&sb);
    bottom(&sb);
    return 0;
}

/*
** EPITECH PROJECT, 2025
** disp_stdarg.c
** File description:
** Displays either a string, a int or a char.
*/
#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdio.h>
#include "../lib/my/my.h"

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(test_int, simple_string, .init = redirect_all_std)
{
    my_ls("Makefile");
    cr_assert_stdout_eq_str("Name : Makefile\nType : f\nInode: 2001547\nHardlink: 1\nSize: 1005\nAllocated space: 4096\nMinor: N/A\nMajor: N/A\nUID: 1000\n");
}

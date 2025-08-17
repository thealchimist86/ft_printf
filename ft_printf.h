#ifndef FT_PRINTF_H
#define FT_PRINTF_H

#include <unistd.h>
#include <stdlib.h>
#include <stdarg.h>
#define TRUE 1
#define FALSE 0

typedef struct l_flag{
    int zero;
    int point;
    int neg_sign; 
    int diese;
    int pos_sign; 
    int space;
    char *flag;
    char conv; 
    char *val;
} t_flag;

int ft_isconv(char c);
char *ft_itoa(int n);
void ft_putchr(char c);
void ft_putstr(char *s);


int ft_strlen(char *s);
char *ft_strdup(char *s);
void *ft_memcpy(void *dest, const void *src, size_t n);
int ft_printf(char *s, ...);
char *return_val(char conv, va_list *args);

void push_flag(t_flag *data);

char *ft_strcpy(char *dest, char *src);

void print_vararg(t_flag *data);
char *ret_prefix(char *val, char prefix);
int ft_strcmp(char *s1, char *s2);
#endif
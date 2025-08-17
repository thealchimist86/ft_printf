#include "ft_printf.h"
#include <stdio.h>

char *ret_prefix(char *val, char prefix){
    int len_val = ft_strlen(val);
    char *ret_val = NULL;

    switch (prefix){
        case ' ':
        case '+':
            if (val[0] != '-') {
                ret_val = malloc(len_val + 2);
                if (!ret_val) return NULL;
                ret_val[0] = prefix;
                for (int i = 0; i < len_val; i++) {
                    ret_val[i+1] = val[i];
                }
                ret_val[len_val+1] = '\0';
            } else {
                ret_val = ft_strdup(val); // pas de modif
            }
            break;

        case 'x':
            // On suppose ici conv == 'x' ou 'X' → à adapter
            ret_val = malloc(len_val + 3);
            
            if (!ret_val) return NULL;
            ret_val[0] = '0';
            ret_val[1] = 'x';  // ou 'X' selon conv
            for (int i = 0; i < len_val; i++) {
                ret_val[i+2] = val[i];
            }
            ret_val[len_val+2] = '\0';
            
            break;
        case 'X':
            // On suppose ici conv == 'x' ou 'X' → à adapter
            ret_val = malloc(len_val + 3);
            
            if (!ret_val) return NULL;
            ret_val[0] = '0';
            ret_val[1] = 'X';  // ou 'X' selon conv
            for (int i = 0; i < len_val; i++) {
                ret_val[i+2] = val[i];
            }
            ret_val[len_val+2] = '\0';
            
            break;
        default:
            ret_val = ft_strdup(val);
            break;
    }

    return ret_val;
}

int ft_strcmp(char *s1, char *s2){
    while(*s1 &&(*s1==*s2)){
        s1++;
        s2++;
    }
    return *s1 -*s2;
}
void print_vararg(t_flag *data){
    char *val = data->val;  
    char *out = NULL;
   
    // partie sur les prefix
    if (data->conv == 'x' && data->diese && ft_strcmp(val, "0") != 0) {
        
        out = ret_prefix(val, 'x');   
    }
    else if (data->conv == 'X' && data->diese && ft_strcmp(val, "0") != 0) {
        out = ret_prefix(val, 'X');  
    }
    else if ((data->conv == 'd' || data->conv == 'i')) {
        if (val[0] != '-') {
            if (data->pos_sign)
                out = ret_prefix(val, '+'); 
            else if (data->space)
                out = ret_prefix(val, ' '); 
        }
    }

    // Partie sur les flag avec padding Aie, Aie, Aie....

    
    if (out == NULL)
        out = ft_strdup(val);  

   
    ft_putstr(out);

   
    free(out);
}


int ft_isconv(char c){
    char *valid_conv ="cspdiuxX%";
    while(*valid_conv){
        if(*valid_conv==c) return TRUE;
        valid_conv++;
    }
    return FALSE;
}
char *ft_strdup(char *s){
    int len_s = ft_strlen(s);
    char *c_s = malloc(sizeof(char)*(len_s+1));
    if(!c_s) return NULL;
    ft_memcpy(c_s, s, len_s+1);
    return c_s;
}
void *ft_memcpy(void *dest, const void *src, size_t n){
    unsigned char *pt_dest = (unsigned char*)dest;
    const unsigned char *pt_src = (const unsigned char*)src;
    if(dest==src) return dest;
    while(n--){
        *pt_dest = *pt_src;
        pt_dest++;
        pt_src++;
    }
    return dest;
}
int ft_strlen(char *s){
    int len = 0;
    while(*s){
        len++;
        s++;
    }
    return len;
}
char *ft_itoa(int n){
    int is_neg = 0;
    if(n<0) {
        is_neg=1;
        n*=-1;
    }
    int cp_n = n;
    int len_n = 1+is_neg;
    
    while(cp_n/10!=0){
        len_n++;
        cp_n/=10;
    }
   
    char *itoa =malloc(sizeof(char)*len_n+1);
    if(is_neg) itoa[0]='-';
    for (int i = len_n-1; i>=is_neg; i--){
        itoa[i]='0' +(n%10);
        n/=10;
    }
    itoa[len_n+1]='\0';
    return itoa;
   
}


char *ft_ret_char_hex(unsigned long data, char *ret_hex, int len_ret_hex){
    char chr_hexa[]="0123456789abcdef";
    for(int i = len_ret_hex-1; i>=0;i--){
        ret_hex[i]= chr_hexa[data%16];

        data/=16;
    }
    ret_hex[len_ret_hex]= '\0';
    
    return ret_hex;
    
}

char *ret_adress_hex(void *addr){
    unsigned long addrInt = (unsigned long)addr;
    char *ret_addr = malloc(17);
   
    
    ft_ret_char_hex(addrInt, ret_addr, 16);
    return ret_addr;

}

int ft_isdigit(int c){
    if(c>='0' && c<='9') return 1;
    return 0; 
}

void ft_putchr(char c){
    write(1, &c, 1);
    
}
int is_flag(char c){
     char *magic_flag = "0-#. +";
     while(*magic_flag){
        if(c==*magic_flag) return TRUE;
        magic_flag++;
    }
    return FALSE;

}


void push_flag(t_flag *data) {
    char *flag = data->flag;
    
    while (*flag) {
        int padding = 0;
        
        if (is_flag(*flag)==TRUE) {
            
            char *cp_flag = flag + 1;

           
            while (*cp_flag && !is_flag(*cp_flag) && ft_isdigit(*cp_flag)) {
               
                padding = padding * 10 + (*cp_flag - '0');
                cp_flag++;
            }

          
            switch (*flag) {
               
                case '0': data->zero = padding; break;
                case '-': data->neg_sign = padding; break;
                case '#': data->diese = 1; break;
                case '.': data->point = padding; break;
                case ' ': data->space = 1; break;
                case '+': data->pos_sign = 1; break;
            }
        }
        flag++;
    }
}
int base_is_good(char *base){
    char *cp_base = base;
    int len_base=0;
     while(*cp_base) {
        
        len_base++;
        cp_base++;
    }
    if(len_base<2) return 0;
    for (int i = 0; base[i]!='\0'; i++){
        if(base[i]=='+' || base[i]=='-') return 0;
        for(int j=i+1; base[j]!='\0'; j++){
            if(base[i]=='+' || base[i]=='-' || base[i]==base[j]) return 0;
        }
    }
    return 1;
}

char *ft_strcpy(char *dest, char *src){
    while(*src!='\0'){
        *dest = *src;
        dest++;
        src++;
    }
    *dest='\0';
    return dest;
}

char *retnbr_base(int nbr, char *base){
    if(!base_is_good(base)) return NULL; 
    int is_neg = 0;
    if (nbr <0) {
        nbr*=-1;
        is_neg=1;

    }
    char *cp_base = base;
    int len_base=0 , len_nbr_to_base = 1,  cp_nbr=nbr; 
    
    while(*cp_base) {
        
        len_base++;
        cp_base++;
    }
    while(cp_nbr/len_base > 0){
        len_nbr_to_base++;
        cp_nbr/=len_base;

    }
    char *nbr_to_base = malloc(len_nbr_to_base+1);
    for (int i = len_nbr_to_base-1; i>=0;i--){
        nbr_to_base[i]=base[nbr%len_base];
        nbr/=len_base;
    }
    nbr_to_base[len_nbr_to_base]='\0';
    return nbr_to_base;
}

   


void ft_putstr(char *s){
    while(*s){
        write(1, s, 1);
        s++;
    }
}


char *return_val(char conv, va_list *args){
    char *ret_val;
    switch (conv){
                case 'c':{
                    char c = (char)va_arg(*args, int);
                    ret_val = malloc(2);
                    ret_val[0] = c;
                    ret_val[1] = '\0';
                   
                    break;

                }
                    
                case 'i' :
                case 'd':{
                    
                    int d = va_arg(*args, int);
                    ret_val = ft_itoa(d);
                    break;

                }
                    
                
                case 's':{
                   
                    ret_val =  va_arg(*args, char*);
                    break;

                }
                   
                
                case 'p':{
                    void *p = va_arg(*args, void *);
                    ret_val =ret_adress_hex(p);
                    break;

                }
                             
                   
                
                case 'u':{
                    int u = va_arg(*args, int);
                    
                    if(u<0) u*=-1;
                    ret_val = ft_itoa(u);
                    break;

                }
                    
                
                case 'x':{
                    int x = va_arg(*args, int);
                    ret_val= retnbr_base(x, "0123456789abcdef");
                    break;

                }
                    
                
                case 'X':{
                    int X = va_arg(*args, int);
                    ret_val = retnbr_base(X, "0123456789ABCDEF");
                    break;

                }
                    
                
                case '%':
                    ret_val = malloc(2);
                    ret_val[0] = '%';
                    ret_val[1] = '\0';
                    break;

                default:
                    ft_putstr("Error");
                    break;


                

            }
            return ret_val;

}

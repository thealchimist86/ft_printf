#include "ft_printf.h"


int ft_printf(char *s, ...){
    
    va_list args;
    va_start(args, s);

    while(*s){
        if(*s=='%'){
           
            s++;
            
            int len_flag = 0;
            
            char conv;
            t_flag data;
            data.flag=NULL;
            data.diese = 0;
            data.point = 0;
            data.neg_sign =0;
            data.pos_sign =0 ;
            data.zero = 0;
            data.space = 0;
           while (!ft_isconv(*s)) {
                char *tmp_flag;
                
                if (data.flag != NULL) {
                    int len_flag = ft_strlen(data.flag);
                    tmp_flag = malloc(len_flag + 2); // +1 pour le nouveau char +1 pour '\0'
                    ft_strcpy(tmp_flag, data.flag);     // copie l'ancien contenu
                    tmp_flag[len_flag] = *s;         // ajoute le nouveau char
                    tmp_flag[len_flag + 1] = '\0';
                    free(data.flag);                 // libère l'ancien buffer
                } else {
                    tmp_flag = malloc(2);
                    tmp_flag[0] = *s;
                    tmp_flag[1] = '\0';
                }

                data.flag = tmp_flag; // on garde le pointeur
               
                s++;
            }
            
            data.conv = *s; // ici on stock le conv
            data.val = return_val(data.conv, &args);
            if(data.flag!=NULL){
               
                push_flag(&data);
                print_vararg(&data);
                
            }else{
                 ft_putstr(data.val);

            }
           

        
        s++;    
            

        }else{
            ft_putchr(*s);
            s++;
        }
       
    }
return 0;

}
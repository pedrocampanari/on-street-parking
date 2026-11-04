#include <stdio.h>
#include "on-parking-street-lib.h"

int main(){
    int opt;
    do {
        list_options();
        scanf(" %c", &opt);
        clear_buffer();

        switch(opt - 48) {
            case 1: {  
                break;
            }
            case 2: {
                break;
            }
            case 3: {
                printf("\n\tVocê escolheu encerrar o programa!");
                printf("\n\tLiberando memória ...\n");
                free_up_memory();

                return 0;
            }

            default: {
                    printf("A opção %c não é válida!\n", opt);
                }
        }

    } while ((opt - 48)!= 3); 
    return 0;
}
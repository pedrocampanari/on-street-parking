#include <stdio.h>
#include <stdlib.h>
#include "on-parking-street-lib.h"

int main(){
    char opt;
    start_application();
    do {
        list_options();
        scanf(" %c", &opt);
        clear_buffer();

        switch(atoi(&opt)) {
            case 1: {  
                printf("Voce escolheu estacionar!\n");
                park_vehicle();
                break;
            }
            case 2: {
                printf("Voce escolheu sair da vaga!\n");
                leaving_park();
                break;
            }
            case 3: {
                printf("Você escolheu encerrar o programa!\n");
                printf("Liberando memória ...\n");
                free_up_memory();

                return 0;
            }
            default: {
                    printf("\nA opção %c não é válida!\n", opt);
                }
        }


    } while ((opt - 48)!= 3); 
    return 0;
}
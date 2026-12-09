#include "hash-table-lib.h"
#include "red-black-tree-lib.h"
#include "on-street-parking-lib.h"
#include "structures-lib.h"
#include <stdio.h>
#include <stdlib.h>

int track_length;
float capacity;
Tree *available_parking_spaces = NULL;
Tree *sections_of_the_road = NULL;
HashTable *vehicles_list = NULL;
WaitingList *waiting_list = NULL;

void status() {
    capacity = occupied_rb(sections_of_the_road, sections_of_the_road->root) * 100.0f / track_length;
    printf("\n===================================================\n");
    printf("\nVia: %.2f m\tOcupação: %.2f %%\n", track_length / 100.0, capacity);
    inOrderPrint(sections_of_the_road, sections_of_the_road->root);
    printf("\n\nÁRVORE DE VAGAS LIVRES: \n");
    print_rb(available_parking_spaces, available_parking_spaces->root, 0);
    print_ht(vehicles_list);
    printf("\nFILA DE ESPERA: ");
    print_ll(waiting_list->list);
    printf("\n");
}

int first_allocation(){
    if (available_parking_spaces == NULL && sections_of_the_road == NULL && vehicles_list == NULL){
        int initial_size = 1;
        available_parking_spaces = create_tree_rb(0);
        sections_of_the_road = create_tree_rb(1);
        vehicles_list = create_ht(initial_size);
        waiting_list = create_wl();

        if (available_parking_spaces == NULL){
            printf("ERR: falha ao alocar arvore 'avaliable_parking_spaces'\n");
            return 1;
        }
        if (sections_of_the_road == NULL){
            printf("ERR: falha ao alocar arvore 'sections_of_the_road'\n");
            return 1;
        }

        if (vehicles_list == NULL){
            printf("ERR: falha ao alocar tabela hash 'vehicles_list'\n");
            return 1;
        }

        if (waiting_list == NULL){
            printf("ERR: falha ao alocar tabela hash 'waiting_list'\n");
            return 1;
        }

        Space *s = create_space(0, track_length);
        insertion_rb(sections_of_the_road, s);
        insertion_rb(available_parking_spaces, s);

        status();
    }
    return 0;
}

void query_wl() {
    while (waiting_list->list->size != 0) {
        Vehicle * v = waiting_list->list->start->vehicle;
        if (query_space_rb(available_parking_spaces, v) == NULL) {
            printf("\nNenhuma vaga disponível para fila de espera\n");
            return;
        }

        printf("\nExiste uma vaga para o veículo %d, que aguarda na fila.", v->id);
        printf("\nQuer estacionar?\n");
        vehicle_print(v);

        if (confirm() == 0) {
            return;
        }

        delete_one_wl(waiting_list->list);
        searchForSpace(available_parking_spaces, sections_of_the_road, v, waiting_list);
    }   
}

void park_vehicle(){
    if (first_allocation()){
        printf("ERR: Falha de alocacao fatal, encerrando programa...");
        exit(1);
    }

    Vehicle *v;
    v = create_vehicle_menu();
    if (v == NULL){
        return;
    }

    if (v->size > track_length){
        printf("ERR: veículo de %.2f m é maior que a via, recusado\n", v->size / 100.0);
        free(v);
        return;
    }

    if (((float)(vehicles_list->n + 1) / (float)(vehicles_list->m)) * 100 > 70){
        printf("\n===================================================\n");
        printf("REDIMENSIONANDO TABELA HASH\n");
        vehicles_list = resize_ht(vehicles_list);
    }

    int statusCode = insert_ht(vehicles_list, v);
    if (statusCode != 200){
        if (statusCode == 401){
            int i = 0, result;
            do{
                printf("Por-favor, informe um ID diferente: ");
                scanf("%d", &v->id); 
                result = insert_ht(vehicles_list, v);
                i++;
            } while (result != 201 && i < 2);

            if (result != 201) {
                free(v);
                return;
            }
        }
    }

    searchForSpace(available_parking_spaces, sections_of_the_road, v, waiting_list);

    printf("\n===================================================\n");

    status();

}

void leaving_park(){
    if (first_allocation()){
        printf("ERR: Falha de alocacao fatal, encerrando programa...");
        exit(1);
    }
    if (vehicles_list->n == 0){
        printf("ERR: Não foi possível remover, sem veículos registrados\n");
        return;
    }

    int k;
    printf("\nInforme o ID do veículo desejado: ");
    scanf(" %d", &k);

    Vehicle *v = search_ht(vehicles_list, k);
    if (v == NULL){
        printf("ERR: Veículo %d não encontrado\n", k);
        return;
    }

    Space *s = v->space;

    if (s == NULL){
        printf("Veículo está na lista de espera\n");
        return;
    }

    if (delete_one_ht(vehicles_list, k) != 0){
        return;
    }

    if (s != NULL){
        s->v = NULL;
        merge_space_rb(available_parking_spaces, sections_of_the_road, s);
    }
    printf("\n===================================================\n");
    query_wl();
    status();
}

int confirm(){
    int opt;
    for (int i = 2; i >= 0; i--){
        printf("\t 1. SIM\n");
        printf("\t 0. NÃO\n");
        printf("\nDigite uma opcao: ");
        scanf("%d", &opt);
        if (!(opt == 0 || opt == 1))
        {
            printf("\nERR: Opcao inv'alida, restam %d tentativas!\n", i);
            break;
        }
        return opt;
    }
    return 0;
}

void free_up_memory(){   
    if (sections_of_the_road == NULL) {
        return;
    }
    
    free_rb(available_parking_spaces);
    free_rb(sections_of_the_road);
    free_vehicles_ht(vehicles_list);
    free_ht(vehicles_list);
    free_ll(waiting_list->list);
    free(waiting_list);
}

void clear_buffer() {
    int c;
    while ((c = fgetc(stdin)) != '\n' && c != EOF)
    {
    };
}
void list_options(){
    printf("\n===================================================\n");
    printf("\n\tOPERAÇÕES: \n");
    printf("\t1. Estacionamento de Veículo\n");
    printf("\t2. Saída de Veículo\n");
    printf("\t3. Encerrar programa\n");
    printf("\n===================================================\n");
    printf("Digite uma opção: ");
}

void start_application(){
    double m;
    printf("Comprimento M da via: ");
    scanf("%lf", &m);
    track_length = m_to_cm(m);
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contatos.h"
int main(){
    int total = 0;
    cadastro *array = NULL;
    int opc;
    contatos_noobs(&total, &array);
    do{
        printf("digite: 1 para adicionar um novo contato;\n2 para exibir;\n3 para buscar;\n4 para deletar alguem da existencia;\n5 para ver as estatisticas;\n 6 para editar;\n7 para sair.\n");
        scanf("%d", &opc);
        getchar();
        switch (opc){
            case 1:
                subtrair(&array, &total); break;
            case 2:
                zote(&total, array); break;
            case 3:
                onibus_carro(&total, array); break;
            case 4: 
                painkiller(&total, &array); break;
            case 5:
                estatisticas(&total); break;
            case 6:
                tiktok(&total, &array); break;
            case 7:
                salvar_contato(&total, array);
                printf("saindo..."); break;
            default:
                printf("opcao invalida\n");
            break;
        }
    }while(opc != 7);
}
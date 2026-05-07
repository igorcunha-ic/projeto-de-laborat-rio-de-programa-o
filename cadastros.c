#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contatos.h"
void subtrair(cadastro **array, int *total){
    // ironicamente é a função pra adicionar contatos
    cadastro novo;
    printf("nome, email e telefone\n");
    fgets(novo.nome, 50, stdin);
    fgets(novo.email, 30, stdin);
    novo.nome[strcspn(novo.nome, "\n")] = '\0';
    novo.email[strcspn(novo.email, "\n")] = '\0';
    scanf("%d", &novo.tel);
    getchar();
    cadastro *temporario;
    temporario = realloc(*array, (*total + 1) * sizeof(cadastro));
    if (temporario == NULL){
        printf("falha ao adicionar cadastro");
        return;
    }
    *array = temporario;
    (*array)[*total] = novo;
    (*total)++;
}
void zote(int *total, cadastro *array){
    //função pra exibir, tem alguem mais exibido que o zote
        for(int i = 0; i < *total; i++){
        printf("nome: %s\n", array[i].nome);
        printf("email: %s\n", array[i].email);
        printf("terlefone: %d\n\n", array[i].tel);
    }
}
void mini(char *pal){
    for(int i = 0; pal[i] != '\0'; i++){
        pal[i] = tolower(pal[i]);
    }
}
int onibus_carro(int *total, cadastro *array){
    //como é onibus em ingles? bus
    //e carro? car
    //ou seja: bus-car
    //essa é a função de busca
    char temp[50];
    char bus[50];
    int found = 0, cont = 0;
    printf("digite o nome da busca\n");
    fgets(bus, 50, stdin);
    bus[strcspn(bus, "\n")] = '\0';
    mini(bus);
    for(int i = 0; i < *total; i++){
        strcpy(temp, array[i].nome);
        mini(temp);
        if(strstr(temp, bus) != NULL){
            printf("id do contato: %d\n", i);
            printf("nome: %s\n", array[i].nome);
            printf("email: %s\n", array[i].email);
            printf("telefone: %d\n\n", array[i].tel);
            found = 1;
            cont++;
            if(cont == 1 && i == *total - 1){
                return i;
            }
        }
    }
    if (cont > 1){
        printf("pelo id, qual desses é o contato desejado\n");
        int i;
        scanf("%d", &i);
        printf("id do contato: %d\n", i);
        printf("nome: %s\n", array[i].nome);
        printf("email: %s\n", array[i].email);
        printf("telefone: %d\n\n", array[i].tel);
        return i;
    }
    if(found == 0){
        printf("esse desgracado nao existe\n\n");
        return -1;
    }
    return -892395856;
    //so pra tirar o warning fds
}
void painkiller(int *total, cadastro **array){
    // tem alguma coisa com mais cara de apagar que uma figura do apocalipse criada pelo judas priest que vem para matar todo o mal da humanidade?
    //se voce quer deletar um contato bem ele nao ta fazendo, encixa muito bem
    int ind = onibus_carro(total, *array), opc;
    if(ind == -1){
        printf("ninguem que eu possa matar foi encontrado, busca direito");
        return;
    }
    printf("voce tem certeza que quer excluir isso?\ndigite um se sim e 0 se nao");
    scanf("%d", &opc);
    if(opc == 0){
        printf("eu to doido pra destruir, entao da proxima ve se escolhe um trem que eu posso matar");
        return;
    }
    for(int i = ind; i < *total -1; i++){
        (*array)[i] = (*array)[i + 1];
    }
    (*total)--;
    *array = realloc(*array, *total * sizeof(cadastro));

}
void tiktok(int *total, cadastro **array){
    // essa é a função pra editar, tem lugar com mais edit que o tiktok?
    int ind = onibus_carro(total, *array);
    int opc;
    cadastro novo;
    printf("digite 1 para alterar o nome;\n2 para alterar o email;\n3 para alterar o telefone");
    scanf("%d", &opc);
    getchar();
    switch (opc)
    {
    case 1:
        printf("digite o novo nome");
        fgets(novo.nome, 50, stdin);
        novo.nome[strcspn(novo.nome, "\n")] = '\0';
        strcpy((*array)[ind].nome, novo.nome);
    break;
    case 2:
        printf("digite o novo email");
        fgets(novo.email, 30, stdin);
        novo.email[strcspn(novo.email, "\n")] = '\0';
        strcpy((*array)[ind].email, novo.email);
    break;
    case 3:
        printf("digite o novo telefone");
        scanf("%d", &novo.tel);
        getchar();
        (*array)[ind].tel = novo.tel;
    break;
    
    default:
    printf("opcao invalida");
        break;
    }
}
void estatisticas(int *total){
    printf("numero de contatos: %d\n", *total + 1);
}
void salvar_contato(int *total, cadastro *array){
    FILE *f = fopen("agenda.txt", "w");
    if(f == NULL){
        perror("Erro ao salvar contatos");
        return;
    }
    for (int i = 0; i < *total; i++) {
        fprintf(f, "%s;%s;%d\n", array[i].nome, array[i].email, array[i].tel);
    }
    fclose(f);
}
void contatos_noobs(int *total, cadastro **array){
    //o contato é noob, então tem que ser carregado
    FILE *f = fopen("agenda.txt", "r");
    if (f == NULL) {
        printf("arquivo inexistente");
        *total = 0;
        *array = NULL;
        return;
    }
char linha[100];
    int count = 0;
    while (fgets(linha, sizeof(linha), f)) {
        count++;
    }
    *total = count;
    *array = malloc(count * sizeof(cadastro));
    if (*array == NULL) {
        printf("Erro de memória!\n");
        *total = 0;
        fclose(f);
        return;
    }
    fseek(f, 0, SEEK_SET);
    int i = 0;
    while (fgets(linha, sizeof(linha), f)) {
        sscanf(linha, "%49[^;];%29[^;];%d", (*array)[i].nome, (*array)[i].email, &(*array)[i].tel);
        i++;
    }
    fclose(f);
}
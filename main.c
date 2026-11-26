#include <stdio.h>
#include <stdbool.h>
#define mapa 3

int main() {
    int matriz_p1[mapa][mapa], matriz_p2[mapa][mapa], verificar_p1 = 0, verificar_p2 = 0, ad, i, j;
    
    for(i = 0; i < mapa; i++) {
        for(j = 0; j < mapa; j++) {
            matriz_p1[i][j] = 0;
            matriz_p2[i][j] = 0;
        }
    }

    printf("Player 1, agora e sua vez de adcionar uma estrutura no seu mapa 3x3.\n");
    printf("para colocar a estrutura, basta digitar dois numeros, com espaco, para colocar no seu mapa: \n");
    for(ad = 0; ad < mapa; ad++) {
        printf("(atualmente voce tem %d estrutura de %d, no seu mapa)\n", ad, mapa);
        scanf("%d %d", &i, &j);
        if (matriz_p1[i][j] == 0) {
            printf("estrutura adicionada com sucesso.\n");
            matriz_p1[i][j] = 1;    
        } else {
            printf("neste local voce ja adicionou uma estrutura.\n");
            ad--;
        }
    }
    
    printf("\nseu mapa atual, Player 1:\n");
    for(i = 0; i < mapa; i++) {
        for(j = 0; j < mapa; j++) {
            printf("%d ", matriz_p1[i][j]);
        }
        printf("\n");
    }
    
    printf("\n");
    
    printf("Player 2, agora e sua vez de adcionar uma estrutura no seu mapa 3x3.\n");
    printf("para colocar a estrutura, basta digitar dois numeros, com espaco, para colocar no seu mapa: \n");
    for(ad = 0; ad < mapa; ad++) {
        printf("(atualmente voce tem %d estruta de %d, no seu mapa)\n", ad, mapa);
        scanf("%d %d", &i, &j);
        if (matriz_p2[i][j] == 0) {
            printf("estrutura adicionada com sucesso.\n");
            matriz_p2[i][j] = 1;    
        } else {
            printf("neste local, voce ja adicionou uma estrutura.\n");
            ad--;
        }
    }
    
    printf("\nseu mapa atual, Player 2:\n");
    for(i = 0; i < mapa; i++) {
        for(j = 0; j < mapa; j++) {
            printf("%d ", matriz_p2[i][j]);
        }
        printf("\n");
    }
    
    printf("\no jogo agora vai comecar.\n");
    while (true) {
        printf("\nPlayer 1, agora é sua vez.\n");
        printf("digite dois numeros, com espaco, para acertar uma estrutura do Player 2: \n");
        scanf("%d %d", &i, &j);
        if (matriz_p2[i][j] == 1) {
            printf("voce acertou uma estrutura\n");
            matriz_p2[i][j] = -1;
        } else if(matriz_p2[i][j] == 0) {
            printf("voce nao acertou nenhuma estrutura\n");
            matriz_p2[i][j] = -1;
        } else {
            printf("voce acertou um local que ja tinha marcado\n");
        }
        
        for(i = 0; i < mapa; i++) {
            for(j = 0; j < mapa; j++) {
                if (matriz_p2[i][j] != 1) {
                    verificar_p2++;
                }
            }
        }
        
        if (verificar_p2 == (mapa * mapa)) {
            printf("O Player 1, Venceu!");
            break;
        }
        
        printf("\nPlayer 2, agora é sua vez.\n");
        printf("digite dois numeros, com espaco, para acertar uma estrutura do Player 1: \n");
        scanf("%d %d", &i, &j);
        if (matriz_p1[i][j] == 1) {
            printf("voce acertou uma estrutura\n");
            matriz_p1[i][j] = -1;
        } else if (matriz_p1[i][j] == 0) {
            printf("voce nao acertou nenhuma estrutura\n");
            matriz_p1[i][j] = -1;
        } else {
            printf("voce acertou um local que ja tinha marcado\n");
        }
        
        for(i = 0; i < mapa; i++) {
            for(j = 0; j < mapa; j++) {
                if (matriz_p1[i][j] != 1) {
                    verificar_p1++;
                }
            }
        }
        
        if (verificar_p1 == (mapa * mapa)) {
            printf("O Player 2, Venceu!");
            break;
        }
        
        verificar_p1 = 0;
        verificar_p2 = 0;
    }
}

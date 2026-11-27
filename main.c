#include <stdio.h>
#include <stdbool.h>
#define mapa 3

void criar_mapa();
void mostrar_mapa();
void ad_mapa();
int verificar();
void atacar_mapa();

void criar_mapa(int matriz_p[][mapa]) {
	int i, j;
	for(i = 0; i < mapa; i++) {
		for(j = 0; j < mapa; j++) {
			matriz_p[i][j] = 0;
		}
	}
}

void mostrar_mapa(int matriz_p[][mapa]) {
	int i, j;
	for(i = 0; i < mapa; i++) {
		for(j = 0; j < mapa; j++) {
			printf("%d ", matriz_p[i][j]);
		}
		printf("\n");
	}
}

void ad_mapa(int matriz_p[][mapa]) {
	int ad, i = 0, j = 0;
	for(ad = 0; ad < mapa; ad++) {
		printf("(atualmente voce tem %d estrutura de %d, no seu mapa)\n", ad, mapa);
		scanf("%d %d", &i, &j);

		if(i >= mapa || i < (mapa - mapa) || j >= mapa || j < (mapa - mapa)) {
			printf("\naonde voce colocou a estruta, esta fora do mapa:\n");
			ad--;
		} else {
			if (matriz_p[i][j] == 0) {
				printf("estrutura adicionada com sucesso.\n");
				matriz_p[i][j] = 1;
			} else {
				printf("neste local, voce ja adicionou uma estrutura.\n");
				ad--;
			}
		}
	}
}

int verificar(int matriz_p[][mapa]) {
	int verificar_p = 0, i, j;
	for(i = 0; i < mapa; i++) {
		for(j = 0; j < mapa; j++) {
			if (matriz_p[i][j] != 1) {
				verificar_p++;
			}
		}
	}
	return verificar_p;
}

void atacar_mapa(int matriz_p[][mapa]) {
    int i, j;
    for(int atk = 0; atk < 1; atk++) {
        scanf("%d %d", &i, &j);
        if(i >= mapa || i < (mapa - mapa) || j >= mapa || j < (mapa - mapa)) {
            printf("\naonde voce atacou, esta fora do mapa, tente de novo\n");
            atk--;
        } else {
        	if (matriz_p[i][j] == 1) {
        		printf("voce acertou uma estrutura\n");
        		matriz_p[i][j] = -1;
        	} else if(matriz_p[i][j] == 0) {
        		printf("voce nao acertou nenhuma estrutura\n");
        		matriz_p[i][j] = -1;
        	} else {
        		printf("voce acertou um local que ja tinha marcado\n");
        	}
        }
    }
}

int main() {
	int matriz_p1[mapa][mapa], matriz_p2[mapa][mapa], verificar_p1 = 0, verificar_p2 = 0, i, j;

	criar_mapa(matriz_p1);
	criar_mapa(matriz_p2);

	printf("Player 1, agora e sua vez de adcionar uma estrutura no seu mapa 3x3, indo de 0 a %d.\n", mapa - 1);
	printf("para colocar a estrutura, basta digitar dois numeros, com espaco, para colocar no seu mapa: \n");
	ad_mapa(matriz_p1);

	printf("\nseu mapa atual, Player 1:\n");
	mostrar_mapa(matriz_p1);

	printf("\n");

	printf("Player 2, agora e sua vez de adcionar uma estrutura no seu mapa 3x3 0 a %d.\n", mapa - 1 );
	printf("para colocar a estrutura, basta digitar dois numeros, com espaco, para colocar no seu mapa: \n");
	ad_mapa(matriz_p2);

	printf("\nseu mapa atual, Player 2:\n");
	mostrar_mapa(matriz_p2);

	printf("\no jogo agora vai comecar.\n");
	while (true) {
		printf("\nPlayer 1, agora é sua vez.\n");
		printf("digite dois numeros, com espaco, para acertar uma estrutura do Player 2: \n");
		atacar_mapa(matriz_p2);

		verificar_p2 = verificar(matriz_p2);


		if (verificar_p2 == (mapa * mapa)) {
			printf("O Player 1, Venceu!");
			break;
		}

		printf("\nPlayer 2, agora é sua vez.\n");
		printf("digite dois numeros, com espaco, para acertar uma estrutura do Player 1: \n");
		atacar_mapa(matriz_p1);

		verificar_p1 = verificar(matriz_p1);

		if (verificar_p1 == (mapa * mapa)) {
			printf("O Player 2, Venceu!");
			break;
		}

		verificar_p1 = 0;
		verificar_p2 = 0;
	}
	return 0;
}

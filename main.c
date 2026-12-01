#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define aux 10
#define mapa 3
#define nome 50

void comecar_jogo(char *jogo);
void nome_player(char *player);
void criar_mapa(int matriz_p[][mapa]);
void mostrar_mapa(int matriz_p[][mapa]);
void ad_mapa(int matriz_p[][mapa]);
bool verificar(int matriz_p[][mapa]);
void atacar_mapa(int matriz_p[][mapa]);

typedef struct {
    char player_1[nome], player_2[nome];
    int pontos_p1, pontos_p2, matriz_p1[mapa][mapa], matriz_p2[mapa][mapa], melhor_3_p1, melhor_3_p2;
} players;

int main() {
    players p;
    p.pontos_p1 = 0, p.pontos_p2 = 0, p.melhor_3_p1 = 0, p.melhor_3_p2 = 0;
	char jogar[aux];
	
	printf("Digite o nome do Player 1: ");
	nome_player(p.player_1);
	
	printf("Digite o nome do Player 2: ");
	nome_player(p.player_2);
	
    printf("\nesse jogo é um batalha naval simplificado\n");
    printf("e é uma melhor de 3, o primero a ganhar 2 rodadas, ganha 1 ponto\n");
        	
	while(true){
        printf("\natualmente, %s está com %d pontos, e %s está com %d pontos\n", p.player_1, p.pontos_p1, p.player_2, p.pontos_p2);
        printf("deseja começar um novo jogo com os pontos atuais ou quer encerrar o jogo?\n");
        printf("digite 'continuar' ou 'sair': ");
        comecar_jogo(jogar);
        
        if (strcmp(jogar, "continuar") == 0){
            printf("\no jogo vai se iniciar\n");
        } else if (strcmp(jogar, "sair") == 0) {
            printf("\nencerrando o jogo.");
            break;
        } else {
            printf("voce digitou algo fora do script, tente novamente");
            continue;
        }
        do {
        	criar_mapa(p.matriz_p1);
        	criar_mapa(p.matriz_p2);
        	
        	printf("\natualmente, %s ganhou %d rodadas, e %s ganhou %d rodadas\n", p.player_1, p.melhor_3_p1, p.player_2, p.melhor_3_p2);
        
        	printf("\n%s, agora e sua vez de adicionar uma estrutura no seu mapa 3x3, indo de 0 a %d.\n", p.player_1, mapa - 1);
        	printf("para colocar a estrutura, basta digitar dois numeros, com espaco, para colocar no seu mapa: \n");
        	ad_mapa(p.matriz_p1);
        
        	printf("\nseu mapa atual, %s:\n", p.player_1);
        	mostrar_mapa(p.matriz_p1);
        
        	printf("\n");
        
        	printf("\n%s, agora e sua vez de adicionar uma estrutura no seu mapa 3x3 0 a %d.\n", p.player_2, mapa - 1 );
        	printf("para colocar a estrutura, basta digitar dois numeros, com espaco, para colocar no seu mapa: \n");
        	ad_mapa(p.matriz_p2);
        
        	printf("\nseu mapa atual, %s:\n", p.player_2);
        	mostrar_mapa(p.matriz_p2);
        
        	printf("\no jogo agora vai comecar.\n");
    	
    	    while (true) {
        		printf("\n%s, agora é sua vez.\n", p.player_1);
        		printf("digite dois numeros, com espaco, para acertar uma estrutura do %s: \n", p.player_2);
        		atacar_mapa(p.matriz_p2);
        
        		if (verificar(p.matriz_p2)) {
        			printf("O %s, Venceu essa rodada!\n", p.player_1);
        			p.melhor_3_p1++;
        			break;
        		}
        
        		printf("\n%s, agora é sua vez.\n", p.player_2);
        		printf("digite dois numeros, com espaco, para acertar uma estrutura do %s: \n", p.player_1);
        		atacar_mapa(p.matriz_p1);
        
        		if (verificar(p.matriz_p1)) {
        			printf("O %s, Venceu essa rodada!\n", p.player_2);
        			p.melhor_3_p2++;
        			break;
        		}
    	    }
    	} while (p.melhor_3_p1 < 2 && p.melhor_3_p2 < 2);
    	
    	if(p.melhor_3_p1 == 2) {
    	    printf("%s Venceu!", p.player_1);
    	    p.pontos_p1++;
    	} else if (p.melhor_3_p2 == 2) {
    	    printf("%s Venceu!", p.player_2);
    	    p.pontos_p2++;
    	}
    	
    	p.melhor_3_p1 = 0;
    	p.melhor_3_p2 = 0;
	}
	return 0;
}

void comecar_jogo(char *jogo) {
    fgets(jogo, aux, stdin);
    
    if(jogo != NULL) {
        jogo[strcspn(jogo, "\n")] = '\0';
    }
}

void nome_player(char *player) {
    fgets(player, nome, stdin);
    
    if(player != NULL) {
        player[strcspn(player, "\n")] = '\0';
    }
}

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
	int ad, i = 0, j = 0, c;
	for(ad = 0; ad < mapa; ad++) {
		printf("(atualmente voce tem %d estrutura de %d, no seu mapa)\n", ad, mapa);
		scanf("%d %d", &i, &j);
		
		while((c = getchar()) != '\n' && c != EOF) {continue;}

		if(i >= mapa || i < 0 || j >= mapa || j < 0) {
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

bool verificar(int matriz_p[][mapa]) {
	int i, j;
	for(i = 0; i < mapa; i++) {
		for(j = 0; j < mapa; j++) {
			if (matriz_p[i][j] == 1) {
				return false;
			}
		}
	}
	return true;
}

void atacar_mapa(int matriz_p[][mapa]) {
    int i, j, c;
    bool atk = true;
    do {
        scanf("%d %d", &i, &j);
        
        while((c = getchar()) != '\n' && c != EOF) {continue;}
        
        if(i >= mapa || i < 0 || j >= mapa || j < 0) {
            printf("\naonde voce atacou, esta fora do mapa, tente de novo\n");
            atk = false;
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
        	atk = true;
        }
    } while (!atk);
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
//------------------------------- CONSTANTES
#define LINHAS 5
#define COLUNAS 10
#define CASA_FINAL 50
#define MAX_JOGADAS 1000
#define JOGADOR_A 0
#define JOGADOR_B 1
#define ROBO_C 2
//------------------------------- VARIAVEIS DO JOGO
int tabuleiro[LINHAS][COLUNAS];
int cartas[3][3];
int posicoes[3];
int vez;
int vencedor;
int totalJogadas;
int ultimaCarta[3];
int ultimaSaida[3];
int ultimaChegada[3];
int ultimoAtalho[3];
int atalhoOrigem[6]  = { 2, 17, 22, 14, 30, 47 };
int atalhoDestino[6] = { 10, 32, 41, 7, 21, 15 };
int atalhoUsado[3][6];
int histQuem[MAX_JOGADAS];
int histCarta[MAX_JOGADAS];
int histSaida[MAX_JOGADAS];
int histChegada[MAX_JOGADAS];
int histAtalho[MAX_JOGADAS];
int histFinal[MAX_JOGADAS];
//------------------------------- ARQUIVO E MENSAGEM
int numeroArquivo;
char nomeArquivo[80];
char mensagemVitoria[250];
//------------------------------- TEXTOS
char letras[3] = { 'A', 'B', 'C' };
char nomes[3][12]      = { "Jogador 1", "Jogador 2", "Robo" };
char nomesTxt[3][12]   = { "Jogador A", "Jogador B", "Robo C" };
char coresNomes[3][12] = { "azul", "amarelo", "roxo" };
char corParticipante[3][12] = { "\033[1;34m", "\033[1;33m", "\033[1;35m" };
char corVerde[12]    = "\033[1;32m";
char corVermelho[12] = "\033[1;31m";
char corReset[12]    = "\033[0m";
//------------------------------- ENTRADA DE DADOS
int lerNumero(char pergunta[], int minimo, int maximo) {
	int numero;
	int caractere;

	while (1) {
		printf("%s", pergunta);

		if (scanf("%d", &numero) != 1) {
			if (feof(stdin)) {
				printf("\nEntrada encerrada. Fim do programa.\n");
				exit(0);
			}

			while ((caractere = getchar()) != '\n' && caractere != EOF) {
			}

			printf("Entrada invalida. Digite um numero.\n");
		} else {
			while ((caractere = getchar()) != '\n' && caractere != EOF) {
			}

			if (numero >= minimo && numero <= maximo) {
				return numero;
			}

			printf("Entrada invalida. Digite um numero de %d a %d.\n", minimo, maximo);
		}
	}
}
//------------------------------- TABULEIRO E ATALHOS
void inicializarTabuleiro() {
	for (int faixa = 0; faixa < LINHAS; faixa++) {
		int linha = LINHAS - 1 - faixa;
		for (int p = 0; p < COLUNAS; p++) {
			int coluna;
			if (faixa % 2 == 0) {
				coluna = COLUNAS - 1 - p;
			} else {
				coluna = p;
			}
			tabuleiro[linha][coluna] = faixa * COLUNAS + p + 1;
		}
	}
}
int indiceAtalho(int casa) {
	for (int i = 0; i < 6; i++) {
		if (casa == atalhoOrigem[i]) {
			return i;
		}
	}
	return -1;
}
int verificarAtalho(int quem) {
	int i = indiceAtalho(posicoes[quem]);
	if (i < 0) {
		return 0;
	}
	if (atalhoUsado[quem][i] == 1) {
		return 0;
	}
	atalhoUsado[quem][i] = 1;
	posicoes[quem] = atalhoDestino[i];
	return atalhoDestino[i];
}
int verificarVitoria() {
	for (int i = 0; i < 3; i++) {
		if (posicoes[i] >= CASA_FINAL) {
			return i;
		}
	}
	return -1;
}
//------------------------------- CARTAS
void embaralharCartas() {
	int valores[9] = { 1, 2, 3, 4, 5, 6, 0, 0, 0 };
	for (int i = 8; i > 0; i--) {
		int j = rand() % (i + 1);
		int guardado = valores[i];
		valores[i] = valores[j];
		valores[j] = guardado;
	}
	for (int k = 0; k < 9; k++) {
		cartas[k / 3][k % 3] = valores[k];
	}
}
//------------------------------- TEXTO DO ATALHO
void atalhoTexto(int chegada, int destino, char texto[]) {
	if (chegada < 0) {
		strcpy(texto, "-");
	} else if (destino == 0) {
		strcpy(texto, "Nenhum");
	} else {
		snprintf(texto, 20, "%d -> %d", chegada, destino);
	}
}
//------------------------------- TELA DO TERMINAL
void mostrarCabecalho() {
	printf("\n========================================\n");
	printf("             PERCURSO 50\n");
	printf("========================================\n");
	if (vencedor < 0) {
		printf("Rodada %d | Vez do %s%s (%c)%s\n", totalJogadas / 3 + 1,
		       corParticipante[vez], nomes[vez], letras[vez], corReset);
	} else {
		printf("FIM DA PARTIDA\n");
	}
}
void mostrarBordaTabuleiro() {
	for (int c = 0; c < COLUNAS; c++) {
		printf("+-----");
	}
	printf("+\n");
}
void mostrarTabuleiro() {
	printf("\nTABULEIRO\n");
	for (int l = 0; l < LINHAS; l++) {
		mostrarBordaTabuleiro();
		for (int c = 0; c < COLUNAS; c++) {
			int casa = tabuleiro[l][c];
			int i = indiceAtalho(casa);
			if (i >= 0 && i < 3) {
				printf("| %s%02d+%s ", corVerde, casa, corReset);
			} else if (i >= 3) {
				printf("| %s%02d-%s ", corVermelho, casa, corReset);
			} else {
				printf("| %02d  ", casa);
			}
		}
		printf("|\n");
		for (int c = 0; c < COLUNAS; c++) {
			int casa = tabuleiro[l][c];
			int quantos = 0;
			printf("| ");
			for (int i = 0; i < 3; i++) {
				if (posicoes[i] == casa) {
					printf("%s%c%s", corParticipante[i], letras[i], corReset);
					quantos++;
				}
			}
			for (int k = quantos; k < 4; k++) {
				printf(" ");
			}
		}
		printf("|\n");
	}
	mostrarBordaTabuleiro();
	printf("Inicio (casa 0): ");
	for (int i = 0; i < 3; i++) {
		if (posicoes[i] == 0) {
			printf("%s%c%s ", corParticipante[i], letras[i], corReset);
		}
	}
	printf("\n");
}
void mostrarLegenda() {
	printf("\nLEGENDA\n");
	for (int i = 0; i < 3; i++) {
		printf("  %s%c%s = %s (%s)\n", corParticipante[i], letras[i], corReset, nomes[i], coresNomes[i]);
	}
	printf("  %s+%s atalho positivo: 2->10, 17->32, 22->41\n", corVerde, corReset);
	printf("  %s-%s atalho negativo: 14->7, 30->21, 47->15\n", corVermelho, corReset);
}
void mostrarCartas(int revelada) {
	printf("\nCARTAS (posicao:valor)\n");
	for (int l = 0; l < 3; l++) {
		printf("  ");
		for (int c = 0; c < 3; c++) {
			int posicao = l * 3 + c;
			if (posicao == revelada) {
				printf("[%d:%d] ", posicao + 1, cartas[l][c]);
			} else {
				printf("[%d:?] ", posicao + 1);
			}
		}
		printf("\n");
	}
}
void mostrarJogadores() {
	char atalho[20];
	printf("\nSITUACAO DOS PARTICIPANTES\n");
	printf("+---------+-------+-------+----------------+-----------+---------------+\n");
	printf("| Jogador | Carta | Saida | Chegada normal | Atalho    | Posicao final |\n");
	printf("+---------+-------+-------+----------------+-----------+---------------+\n");
	for (int i = 0; i < 3; i++) {
		atalhoTexto(ultimaChegada[i], ultimoAtalho[i], atalho);
		if (ultimaCarta[i] < 0) {
			printf("| %s%-7c%s | %5s | %5s | %14s | %-9s | %13d |\n",
			       corParticipante[i], letras[i], corReset, "-", "-", "-", atalho, posicoes[i]);
		} else {
			printf("| %s%-7c%s | %5d | %5d | %14d | %-9s | %13d |\n",
			       corParticipante[i], letras[i], corReset,
			       ultimaCarta[i], ultimaSaida[i], ultimaChegada[i], atalho, posicoes[i]);
		}
	}
	printf("+---------+-------+-------+----------------+-----------+---------------+\n");
}
void mostrarHistorico() {
	char atalho[20];
	printf("\nHISTORICO COMPLETO\n");
	if (totalJogadas == 0) {
		printf("  Nenhuma jogada ainda.\n");
	}
	for (int j = 0; j < totalJogadas; j++) {
		int quem = histQuem[j];
		if (j % 3 == 0) {
			printf("  --- RODADA %d ---\n", j / 3 + 1);
		}
		atalhoTexto(histChegada[j], histAtalho[j], atalho);
		printf("  %s%c%s: saiu da casa %d | carta %d | chegada normal %d | atalho %s | final %d",
		       corParticipante[quem], letras[quem], corReset,
		       histSaida[j], histCarta[j], histChegada[j], atalho, histFinal[j]);
		if (histCarta[j] == 0) {
			printf(" (perdeu a vez)");
		}
		if (histFinal[j] >= CASA_FINAL) {
			printf(" (VENCEU)");
		}
		printf("\n");
	}
}
void mostrarSituacao() {
	mostrarCabecalho();
	mostrarTabuleiro();
	mostrarLegenda();
	mostrarCartas(-1);
	mostrarJogadores();
	mostrarHistorico();
}
//------------------------------- JOGADA
void realizarJogada(int escolha) {
	int quem = vez;
	int valor = cartas[escolha / 3][escolha % 3];
	int saida = posicoes[quem];
	int chegada;
	int destino = 0;
	if (valor > 0) {
		posicoes[quem] = posicoes[quem] + valor;
		if (posicoes[quem] > CASA_FINAL) {
			posicoes[quem] = CASA_FINAL;
		}
	}
	chegada = posicoes[quem];
	if (valor > 0 && chegada < CASA_FINAL) {
		destino = verificarAtalho(quem);
	}
	ultimaCarta[quem] = valor;
	ultimaSaida[quem] = saida;
	ultimaChegada[quem] = chegada;
	ultimoAtalho[quem] = destino;
	histQuem[totalJogadas] = quem;
	histCarta[totalJogadas] = valor;
	histSaida[totalJogadas] = saida;
	histChegada[totalJogadas] = chegada;
	histAtalho[totalJogadas] = destino;
	histFinal[totalJogadas] = posicoes[quem];
	totalJogadas++;
	printf("\n>>> Carta escolhida: posicao %d\n", escolha + 1);
	mostrarCartas(escolha);
	printf("\n%s%s (%c)%s: ", corParticipante[quem], nomes[quem], letras[quem], corReset);
	if (valor == 0) {
		printf("carta 0! Nao avanca nenhuma casa e perde a vez (continua na casa %d).\n", saida);
	} else {
		printf("carta %d! Saiu da casa %d e chegou na casa %d.\n", valor, saida, chegada);
		if (destino != 0) {
			if (destino > chegada) {
				printf("    Atalho POSITIVO! Vai da casa %d para a casa %d.\n", chegada, destino);
			} else {
				printf("    Atalho NEGATIVO! Volta da casa %d para a casa %d.\n", chegada, destino);
			}
		}
	}
	vencedor = verificarVitoria();
}
void jogarTurno() {
	int escolha;
	embaralharCartas();
	printf("\n\n################################################\n");
	mostrarSituacao();
	if (vez == ROBO_C) {
		escolha = rand() % 9;
		printf("\nO Robo (C) esta escolhendo uma carta... escolheu a posicao %d.\n", escolha + 1);
	} else {
		printf("\n%s (%c), escolha uma posicao de 1 a 9: ", nomes[vez], letras[vez]);
		escolha = lerNumero("", 1, 9) - 1;
	}
	realizarJogada(escolha);
	vez = (vez + 1) % 3;
}
//------------------------------- ARQUIVO TXT
int salvarHistoricoTXT() {
	FILE *arquivo;
	char atalho[20];
	while (1) {
		snprintf(nomeArquivo, sizeof(nomeArquivo), "historico_percurso50_%d.txt", numeroArquivo);
		arquivo = fopen(nomeArquivo, "r");
		if (arquivo == NULL) {
			break;
		}
		fclose(arquivo);
		numeroArquivo++;
	}
	arquivo = fopen(nomeArquivo, "w");
	if (arquivo == NULL) {
		return 0;
	}
	fprintf(arquivo, "             PERCURSO 50\n");
	fprintf(arquivo, "          HISTORICO DA PARTIDA\n");
	fprintf(arquivo, "========================================\n\n");
	fprintf(arquivo, "Partida numero: %d\n", numeroArquivo);
	fprintf(arquivo, "Total de jogadas: %d\n", totalJogadas);
	fprintf(arquivo, "Resultado final: %s chegou a casa %d na rodada %d.\n",
	        nomesTxt[vencedor], CASA_FINAL, (totalJogadas - 1) / 3 + 1);
	fprintf(arquivo, "Vencedor: %s\n\n", nomesTxt[vencedor]);
	for (int j = 0; j < totalJogadas; j++) {
		int quem = histQuem[j];
		if (j % 3 == 0) {
			fprintf(arquivo, "RODADA %d\n\n", j / 3 + 1);
		}
		atalhoTexto(histChegada[j], histAtalho[j], atalho);
		fprintf(arquivo, "%s:\n", nomesTxt[quem]);
		fprintf(arquivo, "  Carta escolhida: %d\n", histCarta[j]);
		fprintf(arquivo, "  Casa de saida: %d\n", histSaida[j]);
		fprintf(arquivo, "  Chegada normal: %d\n", histChegada[j]);
		fprintf(arquivo, "  Atalho: %s\n", atalho);
		fprintf(arquivo, "  Posicao final: %d\n", histFinal[j]);
		if (histCarta[j] == 0) {
			fprintf(arquivo, "  Resultado: Perdeu a vez.\n");
		}
		if (histFinal[j] >= CASA_FINAL) {
			fprintf(arquivo, "  Resultado: Chegou a casa %d e venceu.\n", CASA_FINAL);
		}
		fprintf(arquivo, "\n");
		if (j % 3 == 2 || j == totalJogadas - 1) {
			fprintf(arquivo, "----------------------------------------\n\n");
		}
	}
	fprintf(arquivo, "RESULTADO FINAL\n\n");
	fprintf(arquivo, "Vencedor: %s\n\n", nomesTxt[vencedor]);
	fprintf(arquivo, "========================================\n");
	fprintf(arquivo, "          FIM DA PARTIDA\n");
	fprintf(arquivo, "========================================\n");
	if (fclose(arquivo) != 0) {
		return 0;
	}
	return 1;
}
//------------------------------- PARTIDA E MENU
void reiniciarPartida() {
	for (int i = 0; i < 3; i++) {
		posicoes[i] = 0;
		ultimaCarta[i] = -1;
		ultimaSaida[i] = -1;
		ultimaChegada[i] = -1;
		ultimoAtalho[i] = 0;
		for (int a = 0; a < 6; a++) {
			atalhoUsado[i][a] = 0;
		}
	}
	totalJogadas = 0;
	vencedor = -1;
	vez = JOGADOR_A;
	mensagemVitoria[0] = '\0';
}
void jogarPartida() {
	reiniciarPartida();
	while (vencedor < 0 && totalJogadas < MAX_JOGADAS) {
		jogarTurno();
	}
	if (vencedor < 0) {
		snprintf(mensagemVitoria, sizeof(mensagemVitoria),
		         "Partida encerrada: limite de %d jogadas do historico.", MAX_JOGADAS);
		return;
	}
	printf("\n\n################################################\n");
	mostrarSituacao();
	printf("\n****************************************\n");
	printf("  %s%s (%c) VENCEU A PARTIDA!%s\n", corParticipante[vencedor], nomes[vencedor], letras[vencedor], corReset);
	printf("****************************************\n");
	if (salvarHistoricoTXT() == 1) {
		printf("\nHistorico salvo com sucesso no arquivo: %s\n", nomeArquivo);
		snprintf(mensagemVitoria, sizeof(mensagemVitoria),
		         "Ultima partida: %s (%c) venceu!\nHistorico salvo em: %s",
		         nomes[vencedor], letras[vencedor], nomeArquivo);
		numeroArquivo++;
	} else {
		printf("\nERRO: nao foi possivel salvar o arquivo %s.\n", nomeArquivo);
		snprintf(mensagemVitoria, sizeof(mensagemVitoria),
		         "Ultima partida: %s (%c) venceu!\nERRO: o historico nao pode ser salvo.",
		         nomes[vencedor], letras[vencedor]);
	}
}
void mostrarMenu() {
	printf("\n========================================\n");
	printf("             PERCURSO 50\n");
	printf("========================================\n");
	if (mensagemVitoria[0] != '\0') {
		printf("\n%s\n", mensagemVitoria);
	}
	printf("\n1 - Iniciar partida\n");
	printf("2 - Sair\n\n");
}
void inicializarJogo() {
	srand((unsigned int)time(NULL));
	inicializarTabuleiro();
	numeroArquivo = 1;
	mensagemVitoria[0] = '\0';
	vencedor = -1;
}
int main() {
	int opcao;
	inicializarJogo();
	while (1) {
		mostrarMenu();
		opcao = lerNumero("Escolha uma opcao: ", 1, 2);
		if (opcao == 1) {
			jogarPartida();
		} else {
			printf("\nEncerrando...\n");
			return 0;
		}
	}
}

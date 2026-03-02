#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <math.h>

#define SEARCH_LIMIT (65536 * 2) 

void read_file(char* file_name, char* buffer) {
	FILE* file = fopen(file_name, "r");
	if (file == NULL) {
		perror("[ERROR] Erro ao abrir o arquivo.\n");
		return;
	}

	char temp[500];
	int cont = 0;
	while (fgets(temp, sizeof(temp), file) != NULL) {
		
		for (int i = 0; i < (int)strlen(temp); i++) {
			buffer[cont] = temp[i];
			cont++;
		}
	}
	
}

void remove_newline_char(char* text) {
	int cont = 0;
	while (text[cont] != '\0') {
		if (text[cont] == '\n') {
			text[cont] = ' ';
		}

		cont++;
	}
}

int find_word(char* word, char* buffer, int size) {
	int cont = 0;
	int j = 0;
	char temp[500];
				
	for (int i = 0; i < size; i++) {
		int k = 0;

		while (buffer[j] != 32 && buffer[j] != '\0') {
			temp[k] = buffer[j];
			j++;
			k++;
		}

		if (buffer[j] != '\0') {
			j++;
		}

		temp[k] = '\0';

		if (strcmp(word, temp) == 0) {
			cont++;
		}

		for (int a = 0; a < 500; a++) {
			temp[a] = 0;
		}
		
	}

	printf("Ocorrencias da palavra \"%s\": %d.\n", word, cont);

	return cont;
}

void change_word(char* word, char* buffer, int quantity, char* substitute) {
	char temp[500];
	int counter = 0;
	int i = 0;
	int k = 0;

	int difference = sqrt(pow((int)strlen(substitute), 2) + pow((int)strlen(word), 2));
	
	int new_size = SEARCH_LIMIT + difference + 1;

	char new_buffer[new_size];	

	for (int j = 0; j < quantity; j++) {

		for (counter = 0; counter < (int)strlen(buffer); counter++);

		buffer[counter - 1] = ' '; // retirando o '\0'
		buffer[counter] = '\0'; 
		
		k = 0;
		while (buffer[i] != 32 && buffer[i] != '\0') {
			temp[k] = buffer[i];
			k++;
			i++;
		}

		if (buffer[i] != '\0') {
			i++;
		}

		temp[k] = '\0';

		if (strcmp(word, temp) == 0) {
			int b = 0;
			int c = 0;
			int aux = 0;
			for (b = 0; b <= i - (int)strlen(word) - 2; b++) {
				new_buffer[b] = buffer[b];
			}

			aux = b - 1;

			for (c = 0; c < (int)strlen(substitute); c++) {
				new_buffer[b] = substitute[c];
				b++;
			}

			new_buffer[b] = ' ';
			b += 1;

			for (int d = (aux + (int)strlen(word) + 2); d < (int)strlen(buffer); d++) {
				new_buffer[b] = buffer[d];
				b++;
			}

			new_buffer[b] = ' ';
			new_buffer[b + 1] = '\0';

		} else {
			quantity--;
		}

		for (int a = 0; a < (int)strlen(temp); a++) temp[a] = '0';

	}

	buffer = &new_buffer[0];
	printf("Palavra modificada com sucesso!\n");
	printf("%s\n", buffer);
}

int main(void) {
	char file_name[101];
	char buffer[SEARCH_LIMIT];
	char word[50];
	char substitute[50];
	int option = 0;

	printf("Digite o nome do seu arquivo presente na mesma pasta para localizar a palavra: ");
	scanf("%s", file_name);
	
	read_file(file_name, buffer);
	remove_newline_char(buffer);
	
	printf("\n[DEBUG]\nBuffer: %s\n\n", buffer);
	printf("Agora digite a palavra a ser buscada: ");
	scanf("%s", word);

	int occurrences = find_word(word, buffer, SEARCH_LIMIT);

	printf("Deseja alterar alguma ocorrencia da sua palavra? Se sim, digite a quantidade: ");
	scanf("%d", &option);
	printf("Digite a palavra pela qual quer substituir: ");
	scanf("%s", substitute);
	
	change_word(word, buffer, occurrences, substitute);

	return 0;
}

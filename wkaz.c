#include <stdio.h>
#include <stdlib.h>
#define SIZE 8

void* alokuj(char typ, int n);
void zwolij(char typ, int n);
void store(char** krzyrzowka, int n);

int main() {

	return 0;
}


void* alokuj(char typ, int n){
	switch (typ) {
		case 'l':
			return malloc(sizeof(int));
		case 't':
			return malloc(sizeof(int) * n);
		case 's':
			return malloc(sizeof(char) * n);
		case 'd': {
			char** tab = malloc(sizeof(char*) * n);
			for (int i = 0; i < n; i++) {
				tab[i] = malloc(sizeof(char) * SIZE);
			}
			return (void*) tab;
		}	
	}
	return NULL;
}

void zwolnij(char typ, int n, void** p) {
	if (*p == NULL) return;
	if (typ == 'd') {
		char** tab = (char**) *p;
		for(int i = 0; i < n; i++) {
			free(tab[i]);
		}
	}
	free(*p);
	*p = NULL;
}

void store(char** krzyrzowka, int n) {

}

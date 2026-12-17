    #include <stdio.h>
    #include <stdlib.h>

    typedef struct stos_el {
        int val;
        struct stos_el* next;
    } stos_el_t;

    typedef struct stos {
        struct stos_el* stos;
    } stos_t;



    void init(stos_t* s) {
        s->stos = NULL;
    }

    void push(stos_t* stos, int wartosc) {
        stos_el_t* nowy = malloc(sizeof(stos_el_t));
        nowy->val = wartosc;
        nowy->next = stos->stos;
        stos->stos = nowy;
    }

    int pop(stos_t *stos, int* wartosc) {
        if (stos == NULL || stos->stos == NULL) {
            return -1; //pusty stos
        }
        *wartosc = stos->stos->val;
        stos_el_t* tmp = stos->stos;
        stos->stos = tmp->next;
        free(tmp); 
        return 0;
    }

    int empty(stos_t* stos) {
        if (stos->stos == NULL) {
            return 1;
        } 
        return 0;
    }


    void print(stos_t* s) {
        if (s == NULL || s->stos == NULL) {
            printf("stos jest pusty\n");
            return;
        }
        stos_el_t* working = s->stos;
        while (working) {
            printf("%d ", working->val);
            working = working->next;
        } 
        printf("\n");
    }


int odwroc_liczbe(int l) {
    stos_t* stos = malloc(sizeof(stos_t));
    init(stos);
    while (l > 0) {
        push(stos, l % 10);
        l /= 10;
    }
    int w = 1;
    int a;
    while (!empty(stos)) {
        pop(stos, &a);
        l += w * a;
        w *= 10;
    }
    free(stos);
    return l;
}

void adjust(stos_t* s) {
    if (s == NULL || s->stos == NULL) {
        return;
    }
    stos_el_t* working = s->stos;
    while (working) {
        if (working->val < 0) {
            working->val *= -2;
        } else if (working->val == 0) {
            working->val = 100;
        }
        working = working->next;
    }
}

int main() {
    int n = 123456;
    printf("%d\n", odwroc_liczbe(n));

    stos_t* stos = malloc(sizeof(stos_t));
    init(stos);
    push(stos, 1);
    push(stos, 2);
    push(stos, 0);
    push(stos, -5);
    push(stos, -3);

    adjust(stos);

    print(stos);
    
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int busca_seq_v1(int x, int n, int v[]) {
    int j = 0;
    while (j < n && v[j] < x) {
        ++j;
    }
    return j;
}
int buscabinaria_v1(int x, int n, int v[]) {
    int e, m, d;
    if (v[n - 1] < x) return n;
    if (x <= v[0]) return 0; 
    e = 0;
    d = n - 1;
    while (e < d - 1) {
        m = (e + d) / 2;
        if (v[m] < x) e = m;
        else d = m;
    }
    return d;
}
int buscabinaria_v2(int x, int n, int v[]) {
    int e, m, d;
    e = -1;
    d = n;
    while (e < d - 1) {
        m = (e + d) / 2;
        if (v[m] < x) e = m;
        else d = m;
    }
    return d;
}
int busca_binaria_simples(int x, int n, int v[]) {
    int e = 0;
    int d = n - 1;
    while (e <= d) {
        int m = e + (d - e) / 2; 
        if (v[m] == x) {
            return m;
        } else if (v[m] < x) {
            e = m + 1;
        } else {
            d = m - 1;
        }
    }
    return -1;
}
int buscabinaria_ex13(int x, int n, int v[]) {
    int e = -1;
    int d = n;
    while (e < d - 1) {
        int m = (e + d) / 2;
        if (v[m] <= x) { 
            e = m;
        } else { 
            d = m;
        }
    }
    return d; 
}
int buscabinaria_ex14(int x, int n_mais_um, int v[]) {
    int e = -1;
    int d = n_mais_um;
    while (e < d - 1) {
        int m = (e + d) / 2;
        if (v[m] < x) {
            e = m;
        } else {
            d = m;
        }
    }
    return d; 
}
int buscabinaria_ex15(int x, int n, int v[]) {
    int e = 1, d = n + 1;
    while (e < d) {
        int m = e + (d - e) / 2;
        if (v[m - 1] < x) { 
            e = m + 1;
        } else {
            d = m;
        }
    }
    return d;
}
int busca_binaria_recursiva_aux(int x, int v[], int e, int d) {
    if (e > d) {
        return -1;
    }
    int m = e + (d - e) / 2;
    if (v[m] == x) {
        return m;
    }
    if (v[m] < x) {
        return busca_binaria_recursiva_aux(x, v, m + 1, d);
    }
    return busca_binaria_recursiva_aux(x, v, e, m - 1);
}
int busca_binaria_recursiva(int x, int n, int v[]) {
    return busca_binaria_recursiva_aux(x, v, 0, n - 1);
}
int busca_string(const char *x, int n, char *v[]) {
    int e = 0;
    int d = n - 1;
    while (e <= d) {
        int m = e + (d - e) / 2;
        int cmp = strcmp(v[m], x);
        if (cmp == 0) {
            return m; 
        } else if (cmp < 0) {
            e = m + 1; 
        } else {
            d = m - 1; 
        }
    }
    return -1; 
}
typedef struct {
    char nome[50];
    int numero;
} Aluno;
const char *busca_aluno_por_numero(int numero_aluno, int n, Aluno v[]) {
    int e = 0;
    int d = n - 1;
    while (e <= d) {
        int m = e + (d - e) / 2;
        if (v[m].numero == numero_aluno) {
            return v[m].nome;
        } else if (v[m].numero < numero_aluno) {
            e = m + 1;
        } else {
            d = m - 1;
        }
    }
    return ""; 
}
void testar_funcao(const char *nome, int (*func)(int, int, int[]), int x, int n, int v[], int esperado) {
    int resultado = func(x, n, v);
    printf("  %s(x=%d): Resultado = %d, Esperado = %d. %s\n",
           nome, x, resultado, esperado, (resultado == esperado ? "OK" : "FALHA"));
}
void testar_funcao_simples(const char *nome, int (*func)(int, int, int[]), int x, int n, int v[], int esperado) {
    int resultado = func(x, n, v);
    printf("  %s(x=%d): Resultado = %d, Esperado = %d. %s\n",
           nome, x, resultado, esperado, (resultado == esperado ? "OK" : "FALHA"));
}
void testar_funcao_recursiva(const char *nome, int (*func)(int, int, int[]), int x, int n, int v[], int esperado) {
    int resultado = func(x, n, v);
    printf("  %s(x=%d): Resultado = %d, Esperado = %d. %s\n",
           nome, x, resultado, esperado, (resultado == esperado ? "OK" : "FALHA"));
}
void testar_funcao_string(const char *nome, int (*func)(const char *, int, char *[]), const char *x, int n, char *v[], int esperado) {
    int resultado = func(x, n, v);
    printf("  %s(x='%s'): Resultado = %d, Esperado = %d. %s\n",
           nome, x, resultado, esperado, (resultado == esperado ? "OK" : "FALHA"));
}
void testar_funcao_struct(const char *nome, const char *(*func)(int, int, Aluno[]), int x, int n, Aluno v[], const char *esperado) {
    const char *resultado = func(x, n, v);
    printf("  %s(numero=%d): Resultado = '%s', Esperado = '%s'. %s\n",
           nome, x, resultado, esperado, (strcmp(resultado, esperado) == 0 ? "OK" : "FALHA"));
}
int main() {
    int v[] = {1, 5, 8, 12, 15, 20};
    int n = 6; 
    printf("================================================================\n");
    printf("TESTES DE IMPLEMENTAÇÃO (Vetor: [1, 5, 8, 12, 15, 20], n=6)\n");
    printf("================================================================\n");
    printf("\nEXERCÍCIO 7: Busca Binária Simplificada (v[j] == x ou -1)\n");
    testar_funcao_simples("busca_binaria_simples", busca_binaria_simples, 8, n, v, 2);
    testar_funcao_simples("busca_binaria_simples", busca_binaria_simples, 1, n, v, 0);
    testar_funcao_simples("busca_binaria_simples", busca_binaria_simples, 20, n, v, 5);
    testar_funcao_simples("busca_binaria_simples", busca_binaria_simples, 10, n, v, -1);
    testar_funcao_simples("busca_binaria_simples", busca_binaria_simples, 0, n, v, -1);
    testar_funcao_simples("busca_binaria_simples", busca_binaria_simples, 25, n, v, -1);
    printf("\nEXERCÍCIO 13: Busca Binária (v[j-1] <= x < v[j])\n");
    testar_funcao("buscabinaria_ex13", buscabinaria_ex13, 8, n, v, 3); 
    testar_funcao("buscabinaria_ex13", buscabinaria_ex13, 1, n, v, 1); 
    testar_funcao("buscabinaria_ex13", buscabinaria_ex13, 10, n, v, 3); 
    testar_funcao("buscabinaria_ex13", buscabinaria_ex13, 0, n, v, 0); 
    testar_funcao("buscabinaria_ex13", buscabinaria_ex13, 20, n, v, 6); 
    testar_funcao("buscabinaria_ex13", buscabinaria_ex13, 25, n, v, 6); 
    int v_ex14[] = {1, 5, 8, 12, 15, 20, 25};
    int n_mais_um = 7;
    printf("\nEXERCÍCIO 14: Busca Binária (v[0..n], n+1=7 elementos)\n");
    testar_funcao("buscabinaria_ex14", buscabinaria_ex14, 8, n_mais_um, v_ex14, 2); 
    testar_funcao("buscabinaria_ex14", buscabinaria_ex14, 10, n_mais_um, v_ex14, 3); 
    testar_funcao("buscabinaria_ex14", buscabinaria_ex14, 0, n_mais_um, v_ex14, 0);
    testar_funcao("buscabinaria_ex14", buscabinaria_ex14, 30, n_mais_um, v_ex14, 7);
    printf("\nEXERCÍCIO 15: Busca Binária (v[1..n], n=6 elementos)\n");
    testar_funcao("buscabinaria_ex15", buscabinaria_ex15, 8, n, v, 3); 
    testar_funcao("buscabinaria_ex15", buscabinaria_ex15, 10, n, v, 4);
    testar_funcao("buscabinaria_ex15", buscabinaria_ex15, 1, n, v, 1);
    testar_funcao("buscabinaria_ex15", buscabinaria_ex15, 0, n, v, 1); 
    testar_funcao("buscabinaria_ex15", buscabinaria_ex15, 25, n, v, 7); 
    printf("\nEXERCÍCIO 22: Busca Binária Recursiva Simplificada (v[j] == x ou -1)\n");
    testar_funcao_recursiva("busca_binaria_recursiva", busca_binaria_recursiva, 8, n, v, 2);
    testar_funcao_recursiva("busca_binaria_recursiva", busca_binaria_recursiva, 1, n, v, 0);
    testar_funcao_recursiva("busca_binaria_recursiva", busca_binaria_recursiva, 20, n, v, 5);
    testar_funcao_recursiva("busca_binaria_recursiva", busca_binaria_recursiva, 10, n, v, -1);
    testar_funcao_recursiva("busca_binaria_recursiva", busca_binaria_recursiva, 0, n, v, -1);
    char *v_strings[] = {"abacaxi", "banana", "laranja", "maca", "uva"};
    int n_strings = 5;
    printf("\nEXERCÍCIO 24: Busca Binária de Strings\n");
    testar_funcao_string("busca_string", (int (*)(const char *, int, char *[]))busca_string, "laranja", n_strings, v_strings, 2);
    testar_funcao_string("busca_string", (int (*)(const char *, int, char *[]))busca_string, "abacaxi", n_strings, v_strings, 0);
    testar_funcao_string("busca_string", (int (*)(const char *, int, char *[]))busca_string, "uva", n_strings, v_strings, 4);
    testar_funcao_string("busca_string", (int (*)(const char *, int, char *[]))busca_string, "pera", n_strings, v_strings, -1);
    Aluno alunos[] = {
        {"Alice", 101},
        {"Bob", 105},
        {"Carlos", 108},
        {"Diana", 112}
    };
    int n_alunos = 4;
    printf("\nEXERCÍCIO 25: Busca Binária de Structs (por número)\n");
    testar_funcao_struct("busca_aluno_por_numero", busca_aluno_por_numero, 108, n_alunos, alunos, "Carlos");
    testar_funcao_struct("busca_aluno_por_numero", busca_aluno_por_numero, 101, n_alunos, alunos, "Alice");
    testar_funcao_struct("busca_aluno_por_numero", busca_aluno_por_numero, 112, n_alunos, alunos, "Diana");
    testar_funcao_struct("busca_aluno_por_numero", busca_aluno_por_numero, 110, n_alunos, alunos, "");
    testar_funcao_struct("busca_aluno_por_numero", busca_aluno_por_numero, 99, n_alunos, alunos, "");
    printf("\n================================================================\n");
    printf("FIM DOS TESTES. O código C completo está no arquivo lista_exercicios_busca.c\n");
    printf("As respostas teóricas estão como comentários no código.\n");
    printf("================================================================\n");
    return 0;
}

void testar_funcao(const char *nome, int (*func)(int, int, int[]), int x, int n, int v[], int esperado) {
    int resultado = func(x, n, v);
    printf("  %s(x=%d): Resultado = %d, Esperado = %d. %s\n",
           nome, x, resultado, esperado, (resultado == esperado ? "OK" : "FALHA"));
}

void testar_funcao_simples(const char *nome, int (*func)(int, int, int[]), int x, int n, int v[], int esperado) {
    int resultado = func(x, n, v);
    printf("  %s(x=%d): Resultado = %d, Esperado = %d. %s\n",
           nome, x, resultado, esperado, (resultado == esperado ? "OK" : "FALHA"));
}

void testar_funcao_recursiva(const char *nome, int (*func)(int, int, int[]), int x, int n, int v[], int esperado) {
    int resultado = func(x, n, v);
    printf("  %s(x=%d): Resultado = %d, Esperado = %d. %s\n",
           nome, x, resultado, esperado, (resultado == esperado ? "OK" : "FALHA"));
}

void testar_funcao_string(const char *nome, int (*func)(const char *, int, char *[]), const char *x, int n, char *v[], int esperado) {
    int resultado = func(x, n, v);
    printf("  %s(x='%s'): Resultado = %d, Esperado = %d. %s\n",
           nome, x, resultado, esperado, (resultado == esperado ? "OK" : "FALHA"));
}

void testar_funcao_struct(const char *nome, const char *(*func)(int, int, Aluno[]), int x, int n, Aluno v[], const char *esperado) {
    const char *resultado = func(x, n, v);

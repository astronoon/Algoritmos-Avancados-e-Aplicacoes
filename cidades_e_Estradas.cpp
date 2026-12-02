/*Grupo BL
Bruna Rafaela de Souza Weber - 15744172*/

#include <iostream>

//define os tamanhos do modulo e limite maximo das cidades
#define MOD 1000000007LL
#define MAX_N 55

//multiplica duas matrizes quadradas com o modulo
void multiplicar_matrizes(long long matriz_a[MAX_N][MAX_N], long long matriz_b[MAX_N][MAX_N], long long resultado[MAX_N][MAX_N], int num_cidades) {

    long long temp[MAX_N][MAX_N];
    int linha, coluna, pivo;

    //calcula o produto em uma matriz auxiliar
    for (linha = 0; linha < num_cidades; linha++) {
        for (coluna = 0; coluna < num_cidades; coluna++) {
            temp[linha][coluna] = 0;
            for (pivo = 0; pivo < num_cidades; pivo++) {
                temp[linha][coluna] += (matriz_a[linha][pivo] * matriz_b[pivo][coluna]) % MOD;
                temp[linha][coluna] %= MOD;
            }
        }
    }

    //faz uma copia do resultado calculado e atualiza o resultado
    for (linha = 0; linha < num_cidades; linha++) {
        for (coluna = 0; coluna < num_cidades; coluna++) {
            resultado[linha][coluna] = temp[linha][coluna];
        }
    }
}

//exponencia a matriz base
void exponenciar_matriz(long long base[MAX_N][MAX_N], long long expoente, long long resultado[MAX_N][MAX_N], int num_cidades) {
    int linha, coluna;

    //inicializa resultado como matriz identidade
    for (linha = 0; linha < num_cidades; linha++) {
        for (coluna = 0; coluna < num_cidades; coluna++) {
            if (linha == coluna) {
                resultado[linha][coluna] = 1;
            } else {
                resultado[linha][coluna] = 0;
            }
        }
    }

    //divisao e conquista no expoente
    while (expoente > 0) {
        if (expoente % 2 == 1) {
            multiplicar_matrizes(resultado, base, resultado, num_cidades);
        }
        multiplicar_matrizes(base, base, base, num_cidades);
        expoente = expoente / 2;
    }
}

int main() {

    //variaveis
    int num_cidades, num_estradas;
    long long num_passos;
    int origem, destino;

    // le a entrada
    if (!(std::cin >> num_cidades)) {
    return 0;
    }
    
    //le os outros componentes da entrada
    std::cin >> num_estradas >> num_passos;
    std::cin >> origem >> destino;
    
    //variaveis da matriz
    long long adjacencia[MAX_N][MAX_N];
    long long matriz_potencia[MAX_N][MAX_N];
    int linha, coluna, estrada_idx;

    //zera a matriz de adjacencia
    for (linha = 0; linha < num_cidades; linha++) {
        for (coluna = 0; coluna < num_cidades; coluna++) {
            adjacencia[linha][coluna] = 0;
        }
    }

    //preenche o grafo com as estradas direcionadas
    for (estrada_idx = 0; estrada_idx < num_estradas; estrada_idx++) {
        int cidade_origem, cidade_destino;
        std::cin >> cidade_origem >> cidade_destino;
        //ajuste para indice baseado em zero
        adjacencia[cidade_origem - 1][cidade_destino - 1] = 1;
    }

    //calcula a potencia da matriz de adjacencia
    exponenciar_matriz(adjacencia, num_passos, matriz_potencia, num_cidades);


    //imprime a saida
    std::cout << matriz_potencia[origem - 1][destino - 1] << "\n";

    return 0;
}
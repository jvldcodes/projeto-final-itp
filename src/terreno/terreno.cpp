#include "terreno.h"
#include <fstream>

Terreno::Terreno(int n) {
    matriz = nullptr;
    n_tamanho = 0;
    tamanhoReal = 0;
    alocarMatriz(n);
}

Terreno::~Terreno() {
    liberarMatriz();
}

void Terreno::alocarMatriz(int n) {
    n_tamanho = n;
    tamanhoReal = std::pow(2, n_tamanho) + 1;
    matriz = new double*[tamanhoReal];
    for (int i = 0; i < tamanhoReal; i++) {
        matriz[i] = new double[tamanhoReal];
    }
    for (int i = 0; i < tamanhoReal; i++) {
        for (int j = 0; j < tamanhoReal; j++) {
            matriz[i][j] = 0.0;
        }
    }
}

void Terreno::liberarMatriz() {
    if (matriz == nullptr) return;
    for (int i = 0; i < tamanhoReal; i++) {
        delete[] matriz[i];
    }
    delete[] matriz;
    matriz = nullptr;
}


double deslocamento(double amp) {
    return ((double)std::rand() / RAND_MAX * 2.0 - 1.0) * amp;
}

void Terreno::diamond(int passo, double amplitude) {
    int meio = passo / 2;
    for (int y = 0; y < tamanhoReal - 1; y += passo) {
        for (int x = 0; x < tamanhoReal - 1; x += passo) {
            double media = (matriz[y][x]
                          + matriz[y][x + passo]
                          + matriz[y + passo][x]
                          + matriz[y + passo][x + passo]) / 4.0;
            matriz[y + meio][x + meio] = media + deslocamento(amplitude);
        }
    }
}

void Terreno::square(int passo, double amplitude) {
    int meio = passo / 2;
    for (int y = 0; y < tamanhoReal; y += meio) {
        int xInicial = ((y / meio) % 2 == 0) ? meio : 0;
        for (int x = xInicial; x < tamanhoReal; x += passo) {
            double soma = 0.0;
            int cont = 0;

            if (y - meio >= 0) {
                soma += matriz[y - meio][x];
                cont++;
            }
            if (y + meio < tamanhoReal) {
                soma += matriz[y + meio][x];
                cont++;
            }
            if (x - meio >= 0) {
                soma += matriz[y][x - meio];
                cont++;
            }
            if (x + meio < tamanhoReal) {
                soma += matriz[y][x + meio];
                cont++;
            }

            matriz[y][x] = (soma / cont) + deslocamento(amplitude);
        }
    }
}

void Terreno::gerarMatriz(int n, double rugosidade) {
    // Se n mudou, realoca a matriz. Caso contrário, apenas limpa os valores.
    if (n != n_tamanho || matriz == nullptr) {
        liberarMatriz();
        alocarMatriz(n);
    } else {
        for (int i = 0; i < tamanhoReal; i++) {
            for (int j = 0; j < tamanhoReal; j++) {
                matriz[i][j] = 0.0;
            }
        }
    }

    // Rugosidade 0.0 significa sem deslocamento algum (conforme especificação).
    double amplitude = (rugosidade == 0.0) ? 0.0 : 1.0;

    // Define os quatro cantos com valores iniciais aleatórios.
    matriz[0][0] = deslocamento(amplitude);
    matriz[0][tamanhoReal - 1] = deslocamento(amplitude);
    matriz[tamanhoReal - 1][0] = deslocamento(amplitude);
    matriz[tamanhoReal - 1][tamanhoReal - 1] = deslocamento(amplitude);

    int passo = tamanhoReal - 1;
    while (passo > 1) {
        diamond(passo, amplitude);
        square(passo, amplitude);

        passo /= 2;
        // Conforme a especificação: fator 0.5 faz o deslocamento cair pela metade.
        amplitude *= rugosidade;
    }
}

double Terreno::obterAltitude(int lin, int col) {
    if (lin < 0 || lin >= tamanhoReal || col < 0 || col >= tamanhoReal) {
        return 0.0;
    }
    return matriz[lin][col];
}

int Terreno::obterLargura() {
    return tamanhoReal;
}

int Terreno::obterProfundidade() {
    return tamanhoReal;
}




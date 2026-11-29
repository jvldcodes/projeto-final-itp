#pragma once
#include <cmath>
#include <cstdlib>
#include <string>

class Terreno {
private:
    int n_tamanho;
    int tamanhoReal;
    double** matriz;

    void alocarMatriz(int n);
    void liberarMatriz();

public:
    Terreno(int n);

    ~Terreno();

    void alocarMatriz(int n);
    void liberarMatriz ();

    void gerarMatriz(int n, double rugosidade);

    // Etapas do Diamond-Square expostas para testes passo-a-passo.
    void diamond(int passo, double amplitude);
    void square(int passo, double amplitude);

    double obterAltitude(int lin, int col);

    int obterLargura();

    int obterProfundidade();

    bool salvarMatriz(std::string nomeArquivo);

    bool lerMatriz(std::string nomeArquivo);
};
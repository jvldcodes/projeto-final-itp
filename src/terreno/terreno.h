#pragma once
#include <cmath>
#include <cstdlib>
#include <string>
#include "../paleta/paleta.h"
#include "../imagem/imagem.h"

// Terrain stored as a square matrix of altitudes (2^N + 1 rows and columns),
// generated with the Diamond-Square algorithm
class Terreno {
private:
    int n_tamanho;
    int tamanhoReal;
    double** matriz;


    


    

public:

    // Create a terrain with all altitudes set to 0 (size is 2^n + 1)
    Terreno(int n);

    // Free the memory allocated by the terrain
    ~Terreno();
   // Allocate a (2^n + 1) x (2^n + 1) matrix with every altitude set to 0
    void alocarMatriz(int n);

    // Free the matrix memory
    void liberarMatriz();
    

    // Generate the altitudes with Diamond-Square, discarding the old content
    // rugosidade scales the random offset each iteration (0.0 means no offset)
    void gerarMatriz(int n, double rugosidade);

    // Diamond-Square stages laid out for step-by-step testing.
    void diamond(int passo, double amplitude);
    void square(int passo, double amplitude);

    // Altitude at (lin, col), or 0 if the position is outside the map
    double obterAltitude(int lin, int col);

    // Number of columns
    int obterLargura();

    // Number of rows
    int obterProfundidade();

    // Save to file: first line "rows columns", then one matrix row per line
    // Returns false if the file can't be created
    bool salvarMatriz(std::string nomeArquivo);

    
    // Read a file in the format of salvarMatriz and reallocate the matrix to its size
    // Returns false if the file can't be read or the size is not 2^N + 1
    bool lerMatriz(std::string nomeArquivo);

    Imagem criarImagem(Paleta& paleta);
};
#include "terreno.h"
#include <fstream>

// Start with no matrix, then allocate it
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
    // Size is 2^n + 1 (shifting 1 left n times gives 2^n)
    n_tamanho = n;
    tamanhoReal = std::pow(2, n_tamanho) + 1;
    matriz = new double*[tamanhoReal];
    // The trailing () sets every altitude to 0.0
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
    // Free each row first, then the array of rows
    for (int i = 0; i < tamanhoReal; i++) {
        delete[] matriz[i];
    }
    delete[] matriz;
    matriz = nullptr;
}

// Random value between -amp and +amp
double deslocamento(double amp) {
    return ((double)std::rand() / RAND_MAX * 2.0 - 1.0) * amp;
}

void Terreno::diamond(int passo, double amplitude) {
    int meio = passo / 2;
    // For each square, the center is the average of its 4 corners plus a random offset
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
        // Alternate rows start at column meio or 0, so only the edge midpoints are visited
        int xInicial = ((y / meio) % 2 == 0) ? meio : 0;
        for (int x = xInicial; x < tamanhoReal; x += passo) {
            double soma = 0.0;
            int cont = 0;
            // Use only the neighbors (up, down, left, right) that are inside the map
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
    // If it hasn't changed, reallocate the matrix. Otherwise, simply clear the values.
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

    // Roughness 0.0 means no displacement whatsoever (as per specification).
    double amplitude = (rugosidade == 0.0) ? 0.0 : 1.0;

    // Set the four corners to random initial values.
    matriz[0][0] = deslocamento(amplitude);
    matriz[0][tamanhoReal - 1] = deslocamento(amplitude);
    matriz[tamanhoReal - 1][0] = deslocamento(amplitude);
    matriz[tamanhoReal - 1][tamanhoReal - 1] = deslocamento(amplitude);

    int passo = tamanhoReal - 1;
    while (passo > 1) {
        diamond(passo, amplitude);
        square(passo, amplitude);

        passo /= 2;
        // According to the specification, a factor of 0.5 reduces the displacement by half.
        amplitude *= rugosidade;
    }
}

double Terreno::obterAltitude(int lin, int col) {
    // 0 for positions outside the map
    if (lin < 0 || lin >= tamanhoReal || col < 0 || col >= tamanhoReal) {
        return 0.0;
    }
    return matriz[lin][col];
}

int Terreno::obterLargura() {
    // Number of columns
    return tamanhoReal;
}

int Terreno::obterProfundidade() {
    // Number of rows
    return tamanhoReal;
}

bool Terreno::salvarMatriz(std::string nomeArquivo){
    // Create the file; if it can't be opened, stop
    std::ofstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        return false;
    }
    // First line: number of rows and columns
    arquivo << tamanhoReal << " " << tamanhoReal << "\n";

    // Write the altitudes, one matrix row per line
    for (int i = 0; i < tamanhoReal; i++) {
        for (int j = 0; j < tamanhoReal; j++) {
            arquivo << matriz[i][j] << " ";
        }
        arquivo << "\n";
    }

    // Saved successfully
    return true;
}

bool Terreno::lerMatriz(std::string nomeArquivo) {
    // Open the file; if it can't be opened, stop
    std::ifstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        return false;
    }
    // Read the dimensions from the first line
    int linhas = 0, colunas = 0;
    arquivo >> linhas >> colunas;

    // Find n such that 2^n + 1 equals the number of rows
    int n = 1;
    while (std::pow(2, n) + 1 < linhas) {
        n++;
    }
    // Invalid if the size is not 2^n + 1 or the matrix is not square
    if (std::pow(2, n) + 1 != linhas || linhas != colunas) {
        return false;
    }
    
    // Replace the old matrix by a new one with the file's size
    liberarMatriz();
    alocarMatriz(n);

    // Read the altitudes, one matrix row at a time
    for (int i = 0; i < tamanhoReal; i++) {
        for (int j = 0; j < tamanhoReal; j++) {
            arquivo >> matriz[i][j];
        }
    }

    // Read successfully
    return true;
}
Imagem Terreno::criarImagem(Paleta& paleta){//cria a imagem pra ser salva em ppm no main
    double max_alt = matriz[0][0];
    double min_alt = matriz[0][0];
    for(int i = 0; i < tamanhoReal; i++){
        for(int j = 0; j < tamanhoReal;j++){//verifica qual é a maior e a menor altura da matriz
            if(matriz[i][j] < min_alt){
                min_alt = matriz[i][j];
            }
            if(matriz[i][j] > max_alt){
                max_alt = matriz[i][j];
            }
        }
    }
    Imagem img(obterLargura(),obterProfundidade());//criamos a imagem vazia por enquanto
    for(int i = 0; i < tamanhoReal; i++){
        for(int j = 0; j < tamanhoReal; j++){
            double t;//"posicao" daquela altura na paleta
            double h = matriz[i][j];
            if(max_alt == min_alt){
                t = 0;
            }else{
                t = (h - min_alt)/(max_alt - min_alt);
            }
            int q = paleta.obterQuantidade();//verificando que o indice daquela altura está dentro da paleta
            int indice = (int)(t*(q-1));
            if(indice > q - 1){
                indice = q - 1;

            }
            if(indice < 0){
                indice = 0;
            }
            img.definePixel(j,i,paleta.obterCor(indice));//criar o pixel com aquela cor e colocar na matriz
            if ( i > 0 && j > 0 && matriz[i][j] < matriz[i-1][j-1]){//aplicando o sombreamento
                Pixel a_sombrear = img.obterPixel(j,i);
                a_sombrear.r = (a_sombrear.r) * 0.5;
                a_sombrear.g = (a_sombrear.g) * 0.5;
                a_sombrear.b = (a_sombrear.b) * 0.5;
                img.definePixel(j,i,a_sombrear);

            }
        }
    }
    return img;
    
}
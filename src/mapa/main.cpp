/**
 * Arquivo com a função principal do programa, que executa os testes das classes Paleta, Imagem e Terreno.
 */
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "../paleta/paleta.h"
#include "../imagem/imagem.h"
#include "../terreno/terreno.h"

// integre aqui as demais classes para criar o seu programa, conforme especificado no enunciado da última etapa do projeto.

int main() {
    // inicializa o gerador de números aleatórios uma única vez no programa.
    std::srand(time(nullptr));

    // Pede os dados ao usuário
    std::string arquivoPaleta, arquivoImagem;
    int n;
    std::cout << "Arquivo da paleta de cores: ";
    std::cin >> arquivoPaleta;
    std::cout << "Valor de N (tamanho 2^N + 1): ";
    std::cin >> n;
    std::cout << "Nome do arquivo da imagem (.ppm): ";
    std::cin >> arquivoImagem;

    // Carrega a paleta; para se o arquivo estiver vazio ou não existir
    Paleta paleta(arquivoPaleta);
    if (paleta.obterQuantidade() == 0) {
        std::cout << "Paleta invalida ou arquivo nao encontrado.\n";
        return 1;
    }

    // Gera o terreno e cria a imagem (a função retorna o objeto)
    Terreno terreno(n);
    terreno.gerarMatriz(n, 0.5);
    Imagem img = terreno.criarImagem(paleta);

    // Salva a imagem
    if (img.salvarPPM(arquivoImagem)) {
        std::cout << "Imagem salva em " << arquivoImagem << "\n";
    } else {
        std::cout << "Erro ao salvar a imagem.\n";
    }

    return 0;
}
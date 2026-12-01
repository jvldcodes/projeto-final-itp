#define DOCTEST_CONFIG_IMPLEMENT
#include <cstdlib>
#include <fstream>
#include <cstdio>
#include "../doctest.h"
#include "terreno.h"

// Criação: tamanho é sempre 2^n + 1.
TEST_CASE("Dimensoes do terreno") {
  Terreno pequeno(0); // 2^0 + 1 = 2
  CHECK(pequeno.obterLargura() == 2);
  CHECK(pequeno.obterProfundidade() == 2);

  Terreno medio(2); // 2^2 + 1 = 5
  CHECK(medio.obterLargura() == 5);
  CHECK(medio.obterProfundidade() == 5);
}

// Construtor deve deixar todas as altitudes em 0.
TEST_CASE("Mapa novo comeca todo zerado") {
  Terreno terreno(2); // 5x5
  for (int i = 0; i < terreno.obterLargura(); i++) {
    for (int j = 0; j < terreno.obterProfundidade(); j++) {
      CHECK(terreno.obterAltitude(i, j) == doctest::Approx(0.0));
    }
  }
}

// salvarMatriz: primeira linha "linhas colunas", depois a matriz.
TEST_CASE("Salvar mapa 5x5") {
  Terreno terreno(2);
  const std::string nome = "teste_salvar.txt";

  REQUIRE(terreno.salvarMatriz(nome));

  std::ifstream arquivo(nome);
  REQUIRE(arquivo.is_open());

  int linhas = 0, colunas = 0;
  arquivo >> linhas >> colunas;
  CHECK(linhas == 5);
  CHECK(colunas == 5);

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      double valor = -1.0;
      arquivo >> valor;
      CHECK(valor == doctest::Approx(0.0));
    }
  }

  arquivo.close();
  std::remove(nome.c_str());
}

// lerMatriz: le dimensoes do arquivo e realoca a matriz.
TEST_CASE("Ler mapa 3x3") {
  const std::string nome = "teste_ler.txt";
  {
    std::ofstream arquivo(nome);
    REQUIRE(arquivo.is_open());
    arquivo << "3 3\n";
    arquivo << "1 2 3\n";
    arquivo << "4 5 6\n";
    arquivo << "7 8 9\n";
  }

  Terreno terreno(0); // começa 2x2, deve ser realocado para 3x3
  REQUIRE(terreno.lerMatriz(nome));

  CHECK(terreno.obterLargura() == 3);
  CHECK(terreno.obterProfundidade() == 3);
  CHECK(terreno.obterAltitude(0, 0) == doctest::Approx(1.0));
  CHECK(terreno.obterAltitude(0, 2) == doctest::Approx(3.0));
  CHECK(terreno.obterAltitude(1, 1) == doctest::Approx(5.0));
  CHECK(terreno.obterAltitude(2, 0) == doctest::Approx(7.0));
  CHECK(terreno.obterAltitude(2, 2) == doctest::Approx(9.0));

  std::remove(nome.c_str());
}

// Rugosidade 0.0 = sem deslocamento: todas as alturas devem ser iguais.
TEST_CASE("Rugosidade 0.0 gera terreno uniforme") {
  Terreno terreno(3); // 9x9
  terreno.gerarMatriz(3, 0.0);

  double referencia = terreno.obterAltitude(0, 0);
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      CHECK(terreno.obterAltitude(i, j) == doctest::Approx(referencia));
    }
  }
}

// Teste parcial: 1 iteração (diamond + square) num 5x5 com cantos iguais a 10.
// Só o centro e o meio das laterais devem mudar.
TEST_CASE("Diamond e Square em uma iteracao") {
  const std::string nome = "teste_um_passo.txt";
  {
    std::ofstream arquivo(nome);
    REQUIRE(arquivo.is_open());
    arquivo << "5 5\n";
    arquivo << "10 0 0 0 10\n";
    arquivo << "0 0 0 0 0\n";
    arquivo << "0 0 0 0 0\n";
    arquivo << "0 0 0 0 0\n";
    arquivo << "10 0 0 0 10\n";
  }

  Terreno terreno(0);
  REQUIRE(terreno.lerMatriz(nome));
  std::remove(nome.c_str());

  terreno.diamond(4, 0.0); // centro = média dos 4 cantos = 10
  CHECK(terreno.obterAltitude(2, 2) == doctest::Approx(10.0));

  terreno.square(4, 0.0); // meio das laterais também vira 10
  CHECK(terreno.obterAltitude(0, 2) == doctest::Approx(10.0));
  CHECK(terreno.obterAltitude(2, 0) == doctest::Approx(10.0));
  CHECK(terreno.obterAltitude(2, 4) == doctest::Approx(10.0));
  CHECK(terreno.obterAltitude(4, 2) == doctest::Approx(10.0));

  // Os pontos internos ainda não visitados continuam 0.
  CHECK(terreno.obterAltitude(1, 1) == doctest::Approx(0.0));
}

// Com 2 iterações o 5x5 inteiro fica com a mesma altura.
TEST_CASE("Diamond e Square em duas iteracoes completam o mapa") {
  const std::string nome = "teste_dois_passos.txt";
  {
    std::ofstream arquivo(nome);
    REQUIRE(arquivo.is_open());
    arquivo << "5 5\n";
    arquivo << "10 0 0 0 10\n";
    arquivo << "0 0 0 0 0\n";
    arquivo << "0 0 0 0 0\n";
    arquivo << "0 0 0 0 0\n";
    arquivo << "10 0 0 0 10\n";
  }

  Terreno terreno(0);
  REQUIRE(terreno.lerMatriz(nome));
  std::remove(nome.c_str());

  terreno.diamond(4, 0.0);
  terreno.square(4, 0.0);
  terreno.diamond(2, 0.0);
  terreno.square(2, 0.0);

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      CHECK(terreno.obterAltitude(i, j) == doctest::Approx(10.0));
    }
  }
}

// o main foi implementado aqui para inicializar o gerador de números aleatórios antes dos testes.
int main(int argc, char** argv) {
  // inicializa o gerador de números aleatórios uma única vez no programa.
  // o valor é fixo para que os testes sejam reprodutíveis, ou seja, que sempre gerem os mesmos resultados.
  // isso é importante para debugar. você pode alterar o valor para gerar diferentes terrenos aleatórios.
  std::srand(100);

  doctest::Context context;
  context.applyCommandLine(argc, argv);
  return context.run();
}

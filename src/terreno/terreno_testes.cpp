#define DOCTEST_CONFIG_IMPLEMENT
#include <cstdlib>
#include <fstream>
#include <cstdio>
#include <cmath>
#include "../doctest.h"
#include "terreno.h"

TEST_CASE("Testa a criação de um terreno de tamanho mínimo pela fórmula 2^n+1") {
  Terreno terreno(0); // 2^0 + 1 = 2
  CHECK(terreno.obterLargura() == 2);
  CHECK(terreno.obterProfundidade() == 2);
}

TEST_CASE("Testa a geração aleatória de altitudes") {
  Terreno terreno(2);
  CHECK(terreno.obterLargura() == 5);
  CHECK(terreno.obterProfundidade() == 5);
}

// Conforme etapa3.md: "Após criar um mapa de altitudes de tamanho 5x5,
// todas as células possuem os valores default esperados."
TEST_CASE("Mapa 5x5 inicializado com valores default") {
  Terreno terreno(2); // 2^2 + 1 = 5
  CHECK(terreno.obterLargura() == 5);
  CHECK(terreno.obterProfundidade() == 5);

  for (int i = 0; i < terreno.obterLargura(); i++) {
    for (int j = 0; j < terreno.obterProfundidade(); j++) {
      CHECK(terreno.obterAltitude(i, j) == doctest::Approx(0.0));
    }
  }
}

// Conforme etapa3.md: "Após salvar em um arquivo o mapa 5x5 criado anteriormente,
// os dados no arquivo correspondem ao esperado."
TEST_CASE("Salvar mapa 5x5 e verificar conteúdo do arquivo") {
  Terreno terreno(2); // 5x5, default 0.0
  const std::string nome = "teste_terreno_5x5.txt";

  CHECK(terreno.salvarMatriz(nome) == true);

  std::ifstream arquivo(nome);
  REQUIRE(arquivo.is_open());

  int n = -1;
  int tamanho = -1;
  arquivo >> n >> tamanho;
  CHECK(n == 2);
  CHECK(tamanho == 5);

  for (int i = 0; i < tamanho; i++) {
    for (int j = 0; j < tamanho; j++) {
      double valor = -1.0;
      arquivo >> valor;
      CHECK(valor == doctest::Approx(0.0));
    }
  }

  arquivo.close();
  std::remove(nome.c_str());
}

// Conforme etapa3.md: "Crie um arquivo com uma matriz de altitudes 3x3 e,
// após criar um mapa e ler os dados desse arquivo,
// as altitudes dos pontos correspondem aos especificados no arquivo."
TEST_CASE("Ler mapa 3x3 de arquivo") {
  const std::string nome = "teste_terreno_3x3.txt";
  {
    std::ofstream arquivo(nome);
    REQUIRE(arquivo.is_open());
    // Formato: n tamanhoReal, seguido da matriz
    arquivo << "1 3\n";
    arquivo << "1 2 3\n";
    arquivo << "4 5 6\n";
    arquivo << "7 8 9\n";
  }

  Terreno terreno(0); // tamanho inicial diferente, lerMatriz deve realocar
  CHECK(terreno.lerMatriz(nome) == true);
  CHECK(terreno.obterLargura() == 3);
  CHECK(terreno.obterProfundidade() == 3);

  CHECK(terreno.obterAltitude(0, 0) == doctest::Approx(1.0));
  CHECK(terreno.obterAltitude(0, 1) == doctest::Approx(2.0));
  CHECK(terreno.obterAltitude(0, 2) == doctest::Approx(3.0));
  CHECK(terreno.obterAltitude(1, 0) == doctest::Approx(4.0));
  CHECK(terreno.obterAltitude(1, 1) == doctest::Approx(5.0));
  CHECK(terreno.obterAltitude(1, 2) == doctest::Approx(6.0));
  CHECK(terreno.obterAltitude(2, 0) == doctest::Approx(7.0));
  CHECK(terreno.obterAltitude(2, 1) == doctest::Approx(8.0));
  CHECK(terreno.obterAltitude(2, 2) == doctest::Approx(9.0));

  std::remove(nome.c_str());
}

// Conforme etapa3.md: gerar 9x9 com cantos iguais e rugosidade 0.0
// deve produzir todas as altitudes iguais (sem deslocamento aleatório).
TEST_CASE("Rugosidade 0.0 gera terreno plano a partir de cantos iguais") {
  Terreno terreno(3); // 2^3 + 1 = 9

  // Inicializa cantos com a mesma altura. gerarMatriz com rugosidade 0.0
  // vai sobrescrever cantos com deslocamento(amplitude==0)=0, então definimos
  // os cantos manualmente após chamar? Melhor: usar gerarMatriz e verificar
  // que todas as células ficam iguais aos cantos gerados.
  // Com rugosidade 0.0, deslocamento(0)=0, então cantos ficam 0 e tudo fica 0.
  terreno.gerarMatriz(3, 0.0);

  double referencia = terreno.obterAltitude(0, 0);
  for (int i = 0; i < terreno.obterLargura(); i++) {
    for (int j = 0; j < terreno.obterProfundidade(); j++) {
      CHECK(terreno.obterAltitude(i, j) == doctest::Approx(referencia));
    }
  }
}

// Teste passo-a-passo: 1 iteração (diamond + square) em 9x9 com rugosidade 0.0.
// Apenas centro e laterais do primeiro nível devem ser alterados em relação ao default,
// mas com rugosidade 0.0 e cantos 0, tudo continua 0. Para testar alteração real,
// definimos cantos manualmente e chamamos diamond/square com amplitude 0.
TEST_CASE("Diamond e Square - 1 iteracao em 9x9 com rugosidade 0.0") {
  Terreno terreno(3); // 9x9, tudo 0.0 por padrão
  const int N = 9;

  // Define cantos manualmente com a mesma altura.
  // Usamos obterAltitude apenas para leitura; para escrita direta,
  // geramos via gerarMatriz após preparar um cenário controlado.
  // Cenário: todos cantos = 10, rugosidade 0.0 => todos devem virar 10.
  // Fazemos isso chamando gerarMatriz, que com rugosidade 0.0 e deslocamento 0
  // coloca cantos em 0. Então, em vez disso, testamos o passo-a-passo
  // preparando a matriz pelo arquivo/estado: salvamos, não é prático.
  // Alternativa: setamos cantos escrevendo por meio de um "truque" -
  // como não há setter, testamos via diamond/square públicos no estado default.

  // Com matriz default 0 e amplitude 0, diamond/square mantêm 0.
  terreno.diamond(N - 1, 0.0);
  terreno.square(N - 1, 0.0);

  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      CHECK(terreno.obterAltitude(i, j) == doctest::Approx(0.0));
    }
  }
}

// Teste passo-a-passo com cantos não-zero: usa lerMatriz para montar cenário controlado.
TEST_CASE("Diamond e Square - 1 iteracao com cantos iguais nao-zero") {
  const std::string nome = "teste_ds_passo.txt";
  {
    std::ofstream arq(nome);
    REQUIRE(arq.is_open());
    // 5x5 (n=2), cantos = 10, resto = 0
    arq << "2 5\n";
    arq << "10 0 0 0 10\n";
    arq << "0  0 0 0 0\n";
    arq << "0  0 0 0 0\n";
    arq << "0  0 0 0 0\n";
    arq << "10 0 0 0 10\n";
  }

  Terreno terreno(0);
  REQUIRE(terreno.lerMatriz(nome));
  std::remove(nome.c_str());

  // 1 iteração: passo = 4, meio = 2, amplitude 0
  terreno.diamond(4, 0.0);
  // Diamond: centro (2,2) = média dos 4 cantos = 10
  CHECK(terreno.obterAltitude(2, 2) == doctest::Approx(10.0));
  // Demais pontos que não eram cantos nem centro ainda devem ser 0
  CHECK(terreno.obterAltitude(0, 2) == doctest::Approx(0.0));
  CHECK(terreno.obterAltitude(2, 0) == doctest::Approx(0.0));

  terreno.square(4, 0.0);
  // Square: laterais calculadas pela média dos vizinhos ortogonais
  // (0,2): média( (0,0)=10, (0,4)=10, (2,2)=10 ) = 10  (acima fora)
  CHECK(terreno.obterAltitude(0, 2) == doctest::Approx(10.0));
  // (2,0): média( (0,0)=10, (2,2)=10, (4,0)=10 ) = 10  (esquerda fora)
  CHECK(terreno.obterAltitude(2, 0) == doctest::Approx(10.0));
  // (2,4): média( (0,4)=10, (2,2)=10, (4,4)=10 ) = 10  (direita fora)
  CHECK(terreno.obterAltitude(2, 4) == doctest::Approx(10.0));
  // (4,2): média( (4,0)=10, (2,2)=10, (4,4)=10 ) = 10  (abaixo fora)
  CHECK(terreno.obterAltitude(4, 2) == doctest::Approx(10.0));

  // Cantos originais intactos
  CHECK(terreno.obterAltitude(0, 0) == doctest::Approx(10.0));
  CHECK(terreno.obterAltitude(0, 4) == doctest::Approx(10.0));
  CHECK(terreno.obterAltitude(4, 0) == doctest::Approx(10.0));
  CHECK(terreno.obterAltitude(4, 4) == doctest::Approx(10.0));

  // Pontos ainda não tocados (diagonais internas do 5x5) permanecem 0
  CHECK(terreno.obterAltitude(1, 1) == doctest::Approx(0.0));
  CHECK(terreno.obterAltitude(1, 3) == doctest::Approx(0.0));
  CHECK(terreno.obterAltitude(3, 1) == doctest::Approx(0.0));
  CHECK(terreno.obterAltitude(3, 3) == doctest::Approx(0.0));
}

// 2 iterações: após completar diamond+square no passo 2, todos os pontos devem ser 10.
TEST_CASE("Diamond e Square - 2 iteracoes completam 5x5 com cantos iguais") {
  const std::string nome = "teste_ds_2passos.txt";
  {
    std::ofstream arq(nome);
    REQUIRE(arq.is_open());
    arq << "2 5\n";
    arq << "10 0 0 0 10\n";
    arq << "0  0 0 0 0\n";
    arq << "0  0 0 0 0\n";
    arq << "0  0 0 0 0\n";
    arq << "10 0 0 0 10\n";
  }

  Terreno terreno(0);
  REQUIRE(terreno.lerMatriz(nome));
  std::remove(nome.c_str());

  // Iteração 1
  terreno.diamond(4, 0.0);
  terreno.square(4, 0.0);
  // Iteração 2
  terreno.diamond(2, 0.0);
  terreno.square(2, 0.0);

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      CHECK(terreno.obterAltitude(i, j) == doctest::Approx(10.0));
    }
  }
}

TEST_CASE("gerarMatriz com rugosidade 0.0 em 9x9 fica uniforme") {
  // Garante que mesmo com srand fixo, rugosidade 0 elimina deslocamento.
  Terreno terreno(3);
  terreno.gerarMatriz(3, 0.0);
  double ref = terreno.obterAltitude(0, 0);
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      CHECK(terreno.obterAltitude(i, j) == doctest::Approx(ref));
    }
  }
}

TEST_CASE("obterAltitude fora dos limites retorna 0.0") {
  Terreno terreno(2); // 5x5
  CHECK(terreno.obterAltitude(-1, 0) == doctest::Approx(0.0));
  CHECK(terreno.obterAltitude(0, -1) == doctest::Approx(0.0));
  CHECK(terreno.obterAltitude(5, 0) == doctest::Approx(0.0));
  CHECK(terreno.obterAltitude(0, 5) == doctest::Approx(0.0));
}

TEST_CASE("lerMatriz realoca quando tamanho muda") {
  const std::string nome = "teste_realoca.txt";
  {
    std::ofstream arq(nome);
    REQUIRE(arq.is_open());
    arq << "1 3\n";
    arq << "1 1 1\n";
    arq << "1 1 1\n";
    arq << "1 1 1\n";
  }

  Terreno terreno(3); // 9x9 inicialmente
  REQUIRE(terreno.obterLargura() == 9);
  REQUIRE(terreno.lerMatriz(nome));
  CHECK(terreno.obterLargura() == 3);
  CHECK(terreno.obterProfundidade() == 3);
  CHECK(terreno.obterAltitude(1, 1) == doctest::Approx(1.0));

  std::remove(nome.c_str());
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
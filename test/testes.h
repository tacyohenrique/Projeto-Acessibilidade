// Testes com nome: quando um quebra, dá para saber qual foi e em que linha.
#pragma once
#include <iostream>
#include <vector>

struct Teste {
  const char *nome;
  void (*rodar)();
};
inline std::vector<Teste> &lista() {
  static std::vector<Teste> l;
  return l;
}
struct Registro {
  Registro(const char *nome, void (*rodar)()) { lista().push_back({nome, rodar}); }
};
static int falhas = 0;

#define JUNTAR_(a, b) a##b
#define JUNTAR(a, b) JUNTAR_(a, b)
#define TESTE(nome)                                                       \
  static void JUNTAR(teste, __LINE__)();                                  \
  static Registro JUNTAR(registro, __LINE__)(nome, JUNTAR(teste, __LINE__)); \
  static void JUNTAR(teste, __LINE__)()
#define CONFERE(condicao)                                                 \
  do {                                                                    \
    if (!(condicao)) {                                                    \
      falhas++;                                                           \
      std::cout << "    linha " << __LINE__ << ": " << #condicao << "\n"; \
    }                                                                     \
  } while (0)

int main() {
  int quebrados = 0;
  for (const Teste &t : lista()) {
    falhas = 0;
    t.rodar();
    std::cout << (falhas ? "FALHOU  " : "ok      ") << t.nome << "\n";
    quebrados += falhas > 0;
  }
  std::cout << lista().size() - quebrados << " de " << lista().size() << " passaram\n";
  return quebrados > 0;
}

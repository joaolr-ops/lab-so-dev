#ifndef UI_H
#define UI_H

#include <string>
#include <vector>

// Funcoes utilitarias de interface de console.
namespace ui {

void limpar();
void esperarEnter();
void linha(char c = '=', int n = 60);
void titulo(const std::string& texto);
void subtitulo(const std::string& texto);
void caixa(const std::string& texto);
void falar(const std::string& personagem, const std::string& texto);
void narrar(const std::string& texto);
void info(const std::string& texto);
void aviso(const std::string& texto);
void sucesso(const std::string& texto);
void erro(const std::string& texto);

// Le uma opcao numerica em [min, max] do usuario.
int lerOpcao(int minimo, int maximo);

// Le uma string nao vazia (com prompt).
std::string lerTexto(const std::string& prompt);

// Mostra um menu e retorna a opcao escolhida (1-based).
int menu(const std::string& tituloMenu, const std::vector<std::string>& opcoes);

// Pequena pausa (efeito narrativo).
void pausa(int ms);

}

#endif

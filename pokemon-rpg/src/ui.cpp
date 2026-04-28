#include "ui.h"

#include <chrono>
#include <iostream>
#include <limits>
#include <sstream>
#include <thread>

namespace ui {

void limpar() {
    // ANSI clear screen + home cursor. Funciona em terminais POSIX e Windows 10+.
    std::cout << "\033[2J\033[H";
}

void esperarEnter() {
    std::cout << "\n[Pressione ENTER para continuar]";
    std::cout.flush();
    std::cin.clear();
    std::string linha;
    std::getline(std::cin, linha);
}

void linha(char c, int n) {
    for (int i = 0; i < n; i++) std::cout << c;
    std::cout << "\n";
}

void titulo(const std::string& texto) {
    linha('=', 60);
    std::cout << "  " << texto << "\n";
    linha('=', 60);
}

void subtitulo(const std::string& texto) {
    linha('-', 60);
    std::cout << "  " << texto << "\n";
    linha('-', 60);
}

void caixa(const std::string& texto) {
    linha('-', 60);
    std::cout << texto << "\n";
    linha('-', 60);
}

void falar(const std::string& personagem, const std::string& texto) {
    std::cout << "[" << personagem << "] " << texto << "\n";
}

void narrar(const std::string& texto) {
    std::cout << "  ~ " << texto << "\n";
}

void info(const std::string& texto) {
    std::cout << ">> " << texto << "\n";
}

void aviso(const std::string& texto) {
    std::cout << "!! " << texto << "\n";
}

void sucesso(const std::string& texto) {
    std::cout << "++ " << texto << "\n";
}

void erro(const std::string& texto) {
    std::cout << "XX " << texto << "\n";
}

int lerOpcao(int minimo, int maximo) {
    while (true) {
        std::cout << "> ";
        std::cout.flush();
        std::string entrada;
        if (!std::getline(std::cin, entrada)) {
            // EOF: retorna minimo para evitar loop infinito em automacao.
            return minimo;
        }
        std::stringstream ss(entrada);
        int valor = 0;
        if ((ss >> valor) && valor >= minimo && valor <= maximo) {
            return valor;
        }
        aviso("Entrada invalida. Digite um numero entre "
              + std::to_string(minimo) + " e " + std::to_string(maximo) + ".");
    }
}

std::string lerTexto(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::cout.flush();
        std::string entrada;
        if (!std::getline(std::cin, entrada)) {
            return "Treinador";
        }
        // Remove espacos das pontas
        size_t ini = entrada.find_first_not_of(" \t\r\n");
        size_t fim = entrada.find_last_not_of(" \t\r\n");
        if (ini == std::string::npos) {
            aviso("Digite um nome valido.");
            continue;
        }
        return entrada.substr(ini, fim - ini + 1);
    }
}

int menu(const std::string& tituloMenu, const std::vector<std::string>& opcoes) {
    subtitulo(tituloMenu);
    for (size_t i = 0; i < opcoes.size(); i++) {
        std::cout << "  " << (i + 1) << ") " << opcoes[i] << "\n";
    }
    return lerOpcao(1, static_cast<int>(opcoes.size()));
}

void pausa(int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

}

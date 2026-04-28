#include "tipos.h"

std::string nomeTipo(Tipo t) {
    switch (t) {
        case Tipo::Normal:    return "Normal";
        case Tipo::Fogo:      return "Fogo";
        case Tipo::Agua:      return "Agua";
        case Tipo::Planta:    return "Planta";
        case Tipo::Eletrico:  return "Eletrico";
        case Tipo::Pedra:     return "Pedra";
        case Tipo::Voador:    return "Voador";
        case Tipo::Psiquico:  return "Psiquico";
        case Tipo::Lutador:   return "Lutador";
        case Tipo::Veneno:    return "Veneno";
        case Tipo::Fantasma:  return "Fantasma";
        case Tipo::Dragao:    return "Dragao";
    }
    return "?";
}

// Tabela de vantagens simplificada. Usa if/else (atende ao requisito) com fallback 1.0.
double multiplicadorTipo(Tipo atacante, Tipo defensor) {
    // Vantagens fortes (2x)
    if (atacante == Tipo::Fogo    && defensor == Tipo::Planta)   return 2.0;
    if (atacante == Tipo::Agua    && defensor == Tipo::Fogo)     return 2.0;
    if (atacante == Tipo::Agua    && defensor == Tipo::Pedra)    return 2.0;
    if (atacante == Tipo::Planta  && defensor == Tipo::Agua)     return 2.0;
    if (atacante == Tipo::Planta  && defensor == Tipo::Pedra)    return 2.0;
    if (atacante == Tipo::Eletrico&& defensor == Tipo::Agua)     return 2.0;
    if (atacante == Tipo::Eletrico&& defensor == Tipo::Voador)   return 2.0;
    if (atacante == Tipo::Pedra   && defensor == Tipo::Fogo)     return 2.0;
    if (atacante == Tipo::Pedra   && defensor == Tipo::Voador)   return 2.0;
    if (atacante == Tipo::Voador  && defensor == Tipo::Planta)   return 2.0;
    if (atacante == Tipo::Voador  && defensor == Tipo::Lutador)  return 2.0;
    if (atacante == Tipo::Psiquico&& defensor == Tipo::Lutador)  return 2.0;
    if (atacante == Tipo::Psiquico&& defensor == Tipo::Veneno)   return 2.0;
    if (atacante == Tipo::Lutador && defensor == Tipo::Normal)   return 2.0;
    if (atacante == Tipo::Lutador && defensor == Tipo::Pedra)    return 2.0;
    if (atacante == Tipo::Veneno  && defensor == Tipo::Planta)   return 2.0;
    if (atacante == Tipo::Fantasma&& defensor == Tipo::Psiquico) return 2.0;
    if (atacante == Tipo::Fantasma&& defensor == Tipo::Fantasma) return 2.0;
    if (atacante == Tipo::Dragao  && defensor == Tipo::Dragao)   return 2.0;

    // Resistencias (0.5x)
    if (atacante == Tipo::Fogo    && defensor == Tipo::Agua)     return 0.5;
    if (atacante == Tipo::Fogo    && defensor == Tipo::Pedra)    return 0.5;
    if (atacante == Tipo::Agua    && defensor == Tipo::Planta)   return 0.5;
    if (atacante == Tipo::Planta  && defensor == Tipo::Fogo)     return 0.5;
    if (atacante == Tipo::Planta  && defensor == Tipo::Voador)   return 0.5;
    if (atacante == Tipo::Eletrico&& defensor == Tipo::Planta)   return 0.5;
    if (atacante == Tipo::Pedra   && defensor == Tipo::Lutador)  return 0.5;
    if (atacante == Tipo::Voador  && defensor == Tipo::Pedra)    return 0.5;
    if (atacante == Tipo::Veneno  && defensor == Tipo::Pedra)    return 0.5;
    if (atacante == Tipo::Lutador && defensor == Tipo::Voador)   return 0.5;
    if (atacante == Tipo::Lutador && defensor == Tipo::Psiquico) return 0.5;

    // Imunidades (0x)
    if (atacante == Tipo::Eletrico && defensor == Tipo::Pedra)   return 0.5;
    if (atacante == Tipo::Normal  && defensor == Tipo::Fantasma) return 0.0;
    if (atacante == Tipo::Lutador && defensor == Tipo::Fantasma) return 0.0;

    return 1.0;
}

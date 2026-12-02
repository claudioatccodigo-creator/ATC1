#pragma once
#include "Peca.h"
#include "Tabuleiro.h"

// Interface: a unica classe que usa o PDCurses.
class Ecra
{
public:
    Ecra();
    ~Ecra();

    int lerTecla() const;
    void desenhar(const Tabuleiro& tabuleiro, const Peca& Peca) const;

private:
    void desenharTabuleiro(const Tabuleiro& tabuleiro) const;
    void desenharPeca(const Peca& Peca) const;
};

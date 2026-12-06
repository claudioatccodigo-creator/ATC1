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
    void desenhar(const Tabuleiro& tabuleiro, const Peca& peca, const Peca& proximaPeca) const;

private:
    void desenharTabuleiro(const Tabuleiro& tabuleiro) const;
    void desenharCaixa() const;
    void desenharPeca(const Peca& peca) const;
    void desenharProximaPeca(const Peca& proximaPeca) const;
};

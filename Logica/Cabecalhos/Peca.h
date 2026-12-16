#pragma once
#include "Posicao.h"

// Logica: o quadrado (2x2 blocos) que cai dentro dos limites.
class Peca
{

public:
    static const int NUM_BLOCOS = 4;

    Peca();
    virtual ~Peca();

    Posicao obterPosicao() const;
    void obterBlocos(Posicao blocos[NUM_BLOCOS]) const;
    void deslocar(int dLinha, int dColuna);
    virtual void rodar();
    virtual void rodarContrario();
    virtual int obtercor() const = 0;


protected:
    void definirForma(const int novaForma[NUM_BLOCOS][2]);

private:
    Posicao posicao;
    Posicao forma[NUM_BLOCOS];
};
#include "Peca.h"

Peca::Peca()
{
    posicao.linha = 1;        // começa no topo
    posicao.coluna = 4;       // mais ou menos a meio (o tabuleiro tem 10 colunas)

    for (int i = 0; i < NUM_BLOCOS; i++)
    {
        forma[i].linha = 0;   // a forma real é posta pela filha (definirForma)
        forma[i].coluna = 0;
    }
}

Peca::~Peca()
{
}

Posicao Peca::obterPosicao() const
{
    return posicao;
}

void Peca::obterBlocos(Posicao blocos[NUM_BLOCOS]) const
{
    for (int i = 0; i < NUM_BLOCOS; i++)
    {
        blocos[i].linha = posicao.linha + forma[i].linha;
        blocos[i].coluna = posicao.coluna + forma[i].coluna;
    }
}

void Peca::deslocar(int dLinha, int dColuna)
{
    posicao.linha = posicao.linha + dLinha;
    posicao.coluna = posicao.coluna + dColuna;
}

void Peca::rodar() {
    for (int i = 0; i < NUM_BLOCOS; i++)
    {
        int antigaLinha = forma[i].linha;
        int antigaColuna = forma[i].coluna;

        forma[i].linha = antigaColuna;
        forma[i].coluna = -antigaLinha;
    }
}
void Peca::rodarContrario() {
    for (int i = 0; i < NUM_BLOCOS; i++)
    {
        int antigaLinha = forma[i].linha;
        int antigaColuna = forma[i].coluna;

        forma[i].linha = -antigaColuna;
        forma[i].coluna = antigaLinha;
    }
}

void Peca::definirForma(const int novaForma[NUM_BLOCOS][2])
{
    for (int i = 0; i < NUM_BLOCOS; i++)
    {
        forma[i].linha = novaForma[i][0];
        forma[i].coluna = novaForma[i][1];
    }
}

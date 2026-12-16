#include "Tabuleiro.h"

Tabuleiro::Tabuleiro() {
    for (int l = 0; l < linhas; l++)
    {
        for (int c = 0; c < colunas; c++)
        {
            celulas[l][c] = 0;
        }
    }
}

bool Tabuleiro::estaOcupada(int linha, int coluna) const {
    if (celulas[linha][coluna] != 0)
    {
        return true;
    }
    return false;
}
int Tabuleiro::corOcupada(int linha, int coluna) const {
    return celulas[linha][coluna];
}
bool Tabuleiro::cabe(const Peca& peca) const
{
    Posicao blocos[Peca::NUM_BLOCOS];
    peca.obterBlocos(blocos);

    for (int i = 0; i < Peca::NUM_BLOCOS; i++)
    {
        int l = blocos[i].linha;
        int c = blocos[i].coluna;

        if (c < 0 || c >= colunas || l < 0 || l >= linhas) //Verifica se a Peca está no tabuleiro
        {
            return false;
        }

        if (estaOcupada(l, c)) //Verifica se o local da Peca esta ocupado
        {
            return false;
        }
    }

    return true;
}

int Tabuleiro::distanciaQueda(const Peca& peca) const
{
    Posicao blocos[Peca::NUM_BLOCOS];
    peca.obterBlocos(blocos);

    int d = 0;
    while (true)
    {
        // consegue descer mais?
        for (int i = 0; i < Peca::NUM_BLOCOS; i++)
        {
            int l = blocos[i].linha + d + 1;
            int c = blocos[i].coluna;
            if (l >= linhas || estaOcupada(l, c))
                return d;      // este bloco ja bateu: a peca so desce d linhas
        }
        d++;                   // todos cabem: tenta mais uma linha
    }
}
void Tabuleiro::fixar(const Peca& peca)
{
    Posicao blocos[Peca::NUM_BLOCOS]; //pede a posição dos blocos
    peca.obterBlocos(blocos);

    for (int i = 0; i < Peca::NUM_BLOCOS; i++) // percorre os 4 blocos
    {
        // 3. escrever na matriz, na casa deste bloco, o valor de "ocupada"
        celulas[blocos[i].linha][blocos[i].coluna] = peca.obtercor();
    }
}
int Tabuleiro::eliminarLinhasCompletas()
{
    int apagadas = 0;
    int l = linhas - 1;                       // começa na linha de baixo (19)

    while (l >= 0)
    {
        // 1. a linha l está completa?
        bool completa = true;
        for (int c = 0; c < colunas; c++)
        {
            if (celulas[l][c] == 0)
            {
                completa = false;
            }
        }

        if (completa)
        {
            // 2. apagar a linha l: cada linha de cima desce uma posição
            for (int k = l; k > 0; k--)
            {
                for (int c = 0; c < colunas; c++)
                {
                    celulas[k][c] = celulas[k - 1][c];
                }
            }

            // 3. a linha do topo fica vazia
            for (int c = 0; c < colunas; c++)
            {
                celulas[0][c] = 0;
            }

            apagadas++;
            // não muda o l: a linha que desceu para aqui também pode estar completa
        }
        else
        {
            l--;                              // só sobe quando a linha não estava completa
        }
    }

    return apagadas;
}
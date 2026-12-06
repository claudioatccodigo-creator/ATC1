#include <cstdlib>
#include <ctime>
#include <curses.h>
#include "Ecra.h"
#include "Tabuleiro.h"
#include "Peca.h"
#include "PecaI.h"
#include "PecaO.h"
#include "PecaZ.h"
#include "PecaT.h"
#include "PecaS.h"
#include "PecaL.h"
#include "PecaJ.h"

// Cria uma Peca nova ao acaso (7 pecas)
Peca* criarPeca()
{
    int npeca = rand() % 7;
    switch (npeca) {
    case 0:
        return new PecaO();
    case 1:
        return new PecaI();
    case 2:
        return new PecaT();
    case 3:
        return new PecaL();
    case 4:
        return new PecaJ();
    case 5:
        return new PecaS();
    case 6:
        return new PecaZ();
    default:
        return new PecaO();

    }

}

// Move a Peca; se não couber, desfaz o movimento e devolve false
bool tentarMover(Peca& peca, const Tabuleiro& tabuleiro, int dLinha, int dColuna)
{
    peca.deslocar(dLinha, dColuna);
    if (!tabuleiro.cabe(peca))
    {
        peca.deslocar(-dLinha, -dColuna);
        return false;
    }
    return true;
}
bool tentarRodar(Peca& peca, const Tabuleiro& tabuleiro) {
    peca.rodar();
    if (!tabuleiro.cabe(peca))
    {
        peca.rodarContrario();
        return false;
    }
    return true;
}

int main()
{
    const int MS_POR_FRAME = 50;       // cada volta do ciclo dura 50 ms
    const int FRAMES_POR_QUEDA = 10;   // desce sozinha de 10 em 10 voltas

    srand((unsigned)time(nullptr));

    Ecra ecra;                         // liga o PDCurses
    Tabuleiro tabuleiro;               // matriz vazia
    Peca* peca = criarPeca(); //peça que é mostrada no jogo
    Peca* proximaPeca = criarPeca(); //proxima peca (esta gravada no ecra)
    int contadorFrames = 0;
    bool aJogar = true;

    while (aJogar)
    {
        // 1. teclas
        int tecla = ecra.lerTecla();
        if (tecla == KEY_LEFT)       tentarMover(*peca, tabuleiro, 0, -1);
        else if (tecla == KEY_RIGHT) tentarMover(*peca, tabuleiro, 0, 1);
        else if (tecla == KEY_DOWN)  tentarMover(*peca, tabuleiro, 1, 0);
        else if (tecla == KEY_UP) tentarRodar(*peca, tabuleiro);
        else if (tecla == 'q')       aJogar = false;

        // 2. a Peca desce sozinha
        contadorFrames++;
        if (contadorFrames >= FRAMES_POR_QUEDA)
        {
            contadorFrames = 0;

            // 3. não conseguiu descer: chegou ao fundo
            if (!tentarMover(*peca, tabuleiro, 1, 0))
            {
                tabuleiro.fixar(*peca);
                tabuleiro.eliminarLinhasCompletas();
                delete peca;
                peca = proximaPeca;
                proximaPeca = criarPeca();
                if (!tabuleiro.cabe(*peca))
                {
                    aJogar = false; // a Peca nova não cabe: fim do jogo
                }
            }
        }

        // 4. desenhar
        ecra.desenhar(tabuleiro, *peca, *proximaPeca);

        // 5. esperar
        napms(MS_POR_FRAME);
    }

    delete peca;
    delete proximaPeca;
    return 0;                          // aqui o ~Ecra() desliga o PDCurses
}
#include <cstdlib>
#include <ctime>
#include <curses.h>
#include "Ecra.h"
#include "Tabuleiro.h"
#include "Peca.h"
#include "PecaI.h"
#include "PecaO.h"

// Cria uma Peca nova ao acaso (quadrado ou barra)
Peca* criarPeca()
{
    if (rand() % 2 == 0)
    {
        return new PecaO();
    }
    return new PecaI();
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

int main()
{
    const int MS_POR_FRAME = 50;       // cada volta do ciclo dura 50 ms
    const int FRAMES_POR_QUEDA = 10;   // desce sozinha de 10 em 10 voltas

    srand((unsigned)time(nullptr));

    Ecra ecra;                         // liga o PDCurses
    Tabuleiro tabuleiro;               // matriz vazia
    Peca* peca = criarPeca();
    int contadorFrames = 0;
    bool aJogar = true;

    while (aJogar)
    {
        // 1. teclas
        int tecla = ecra.lerTecla();
        if (tecla == KEY_LEFT)       tentarMover(*peca, tabuleiro, 0, -1);
        else if (tecla == KEY_RIGHT) tentarMover(*peca, tabuleiro, 0, 1);
        else if (tecla == KEY_DOWN)  tentarMover(*peca, tabuleiro, 1, 0);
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
                peca = criarPeca();
                if (!tabuleiro.cabe(*peca))
                {
                    aJogar = false;    // a Peca nova não cabe: fim do jogo
                }
            }
        }

        // 4. desenhar
        ecra.desenhar(tabuleiro, *peca);

        // 5. esperar
        napms(MS_POR_FRAME);
    }

    delete peca;
    return 0;                          // aqui o ~Ecra() desliga o PDCurses
}

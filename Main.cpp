#include "Jogo.h"
#include <windows.h>
#pragma comment(lib, "winmm.lib")

int main()
{
    Jogo jogo;
    PlaySound(TEXT("Tetris.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
    jogo.correrJogo();        // arrancar o menu inicial
    return 0;
}
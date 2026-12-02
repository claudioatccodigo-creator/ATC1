#include "PecaI.h"
#include "PecaO.h"

PecaO::PecaO()
{
    const int formaO[Peca::NUM_BLOCOS][2] = { {0,0}, {0,1}, {1,0}, {1,1} };
    definirForma(formaO);
}
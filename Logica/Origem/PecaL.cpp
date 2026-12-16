#include "PecaL.h"

PecaL::PecaL()
{
    const int formaL[NUM_BLOCOS][2] = { {0,-1}, {0,0}, {0,1}, {-1,1} };
    definirForma(formaL);
}

int PecaL::obtercor() const {
    return 7;
}
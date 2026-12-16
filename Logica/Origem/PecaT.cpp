#include "PecaT.h"

PecaT::PecaT()
{
    const int formaT[NUM_BLOCOS][2] = { {0,-1}, {0,0}, {0,1}, {1,0} };
    definirForma(formaT);
}

int PecaT::obtercor() const {
    return 3;
}
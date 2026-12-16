#include "PecaS.h"

PecaS::PecaS()
{
    const int formaS[NUM_BLOCOS][2] = { {0,0}, {0,1}, {1,-1}, {1,0} };
    definirForma(formaS);
}

int PecaS::obtercor() const {
    return 4;
}
#include "PecaZ.h"

PecaZ::PecaZ()
{
    const int formaZ[NUM_BLOCOS][2] = { {0,-1}, {0,0}, {1,0}, {1,1} };
    definirForma(formaZ);
}

int PecaZ::obtercor() const {
    return 5;
}
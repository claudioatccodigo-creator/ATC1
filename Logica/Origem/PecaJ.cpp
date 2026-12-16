#include "PecaJ.h"

PecaJ::PecaJ()
{
    const int formaJ[NUM_BLOCOS][2] = { {-1,-1}, {0,-1}, {0,0}, {0,1} };
    definirForma(formaJ);
}

int PecaJ::obtercor() const {
    return 6;
}
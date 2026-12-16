#include "PecaI.h"

PecaI::PecaI()
{
    const int formaI[Peca::NUM_BLOCOS][2] = { {0,-1}, {0,0}, {0,1}, {0,2} };   // barra deitada (1x4)
    definirForma(formaI);
}

int PecaI::obtercor() const {
    return 1;
}

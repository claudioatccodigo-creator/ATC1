#include "PecaO.h"

PecaO::PecaO()
{
    const int formaO[NUM_BLOCOS][2] = { {0,0}, {0,1}, {1,0}, {1,1} };
    definirForma(formaO);
}
void PecaO::rodar() {

}
void PecaO::rodarContrario() {
        
}

int PecaO::obtercor() const {
    return 2;
}
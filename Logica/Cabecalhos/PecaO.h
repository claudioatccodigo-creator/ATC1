#pragma once
#include "Peca.h"

class PecaO : public Peca
{
public:
    PecaO();
    void rodar() override;
    void rodarContrario() override;
    int obtercor() const override;
};
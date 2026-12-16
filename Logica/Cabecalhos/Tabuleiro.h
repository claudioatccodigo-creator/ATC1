#pragma once

#include "Peca.h"

class Tabuleiro {
public:
	static int const linhas = 20;
	static int const colunas = 10;
	Tabuleiro();
	bool estaOcupada(int linha, int coluna) const;
	int corOcupada(int linha, int coluna) const;
	int distanciaQueda(const Peca& peca) const;
	bool cabe(const Peca& peca) const;
	void fixar(const Peca& peca);
	int eliminarLinhasCompletas();
	
private:
	int celulas[linhas][colunas];

};

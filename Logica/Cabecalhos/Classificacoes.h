#pragma once
#include "Registo.h"
#include <string>
#include <vector>


class Classificacoes {

	std::vector <Registo> lista;
	void ler();
	void ordenar();
	const std::string nomeFicheiro = "classificacoes.txt";
public:
	Classificacoes();
	void gravar()const;
	void atualizarLista(const std::string &Nome,int Pontos);
	std::vector <Registo> const &getLista() const ;
};
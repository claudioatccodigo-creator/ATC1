


#include "Classificacoes.h"
#include <fstream>
#include <stdexcept>
#include <utility>
using namespace std;

Classificacoes::Classificacoes() {
	ler();
}

void Classificacoes::ler() {
	string tNome;
	int tPontos = 0;
	Registo recebido;


	ifstream ficheiro(nomeFicheiro);
	if (!ficheiro.is_open()) {
		return;
	}

	while (getline(ficheiro, tNome, ';') && ficheiro >> tPontos) {
		ficheiro.ignore();
		recebido.Nome = tNome;
		recebido.Pontos = tPontos;
		lista.push_back(recebido);
	}
}

void Classificacoes::ordenar() { //organiza a lista com bubble sort
	int n = lista.size();
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - 1 - i;j++) {
			if (lista[j].Pontos < lista[j + 1].Pontos) {
				swap(lista[j], lista[j + 1]);
			}
		}
	}
}

void Classificacoes::gravar() const{
	ofstream ficheiro(nomeFicheiro);
	if (!ficheiro.is_open()) {
		throw std::runtime_error(nomeFicheiro);
	}
		for (int i = 0; i < lista.size();i++) {
			ficheiro << lista[i].Nome << ";" << lista[i].Pontos << "\n";
		}
}
void Classificacoes::atualizarLista(const std::string& Nome, int Pontos) {
	Registo recebido;
	recebido.Nome = Nome;
	recebido.Pontos = Pontos;

	lista.push_back(recebido);

	ordenar();
	gravar();
}
std::vector <Registo> const& Classificacoes::getLista() const {
	return lista;
}
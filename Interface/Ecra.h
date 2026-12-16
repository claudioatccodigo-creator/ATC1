    #pragma once
#include "Peca.h"
#include "Tabuleiro.h"
#include "Classificacoes.h"
#include <string>
#include <stdexcept>
#include <utility>
#include <vector>


// Interface: a unica classe que usa o PDCurses.
class Ecra
{
    int origemLinha = 0 ;
    int origemColuna= 0 ;
    void desenharTabuleiro(const Tabuleiro& tabuleiro) const;
    void desenharCaixa() const;
    void desenharPeca(const Peca& peca) const;
    void desenharProximaPeca(const Peca& proximaPeca) const;
    void desenharSombra(const Tabuleiro& tabuleiro, const Peca& peca) const;
public:
    Ecra();
    ~Ecra();

    int lerTecla() const;
    void esperarTecla() const;
    void desenhar(const Tabuleiro& tabuleiro, const Peca& peca, const Peca& proximaPeca, int Pontos) const;
    void desenharMenu() const;
    void desenharClassificacoes(std::vector <Registo> const& lista)const;
    void mensagemERRO(const std::string& ficheiro)const;
    void limpaTeclas()const;
    std::string getNome()const;
    void desenharGameOver()const;
};

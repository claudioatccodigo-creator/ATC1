    #pragma once
    #include <cstdlib>
    #include <ctime>
    #include <curses.h>
    #include <string>
    #include "Ecra.h"
    #include "Tabuleiro.h"
    #include "Peca.h"
    #include "PecaI.h"
    #include "PecaO.h"
    #include "PecaZ.h"
    #include "PecaT.h"
    #include "PecaS.h"
    #include "PecaL.h"
    #include "PecaJ.h"
    #include "Classificacoes.h"

// Logica do programa: o menu e as partidas
    class Jogo
    {
    public:
        Jogo();
        ~Jogo();                       

        void correrJogo();            

    private:
        static const int MS_POR_FRAME = 50;
        static const int FRAMES_POR_QUEDA = 10;  
        int Pontos;
        std::string Nome;

        int Pontuar(int linhas)const;

        Classificacoes classificacoes;
        Ecra ecra;                    
        Peca* peca;                   
        Peca* proximaPeca ;

        void jogarPartida();          

   
        Peca* criarPeca();
        bool tentarMover(Peca& p, const Tabuleiro& tabuleiro, int dLinha, int dColuna);
        bool tentarRodar(Peca& p, const Tabuleiro& tabuleiro);
        void tentarSaltar(Peca& p, const Tabuleiro& tabuleiro);
    };
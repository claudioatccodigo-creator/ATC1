#include "Ecra.h"
#include <curses.h>
#include "Tabuleiro.h"
#include "Peca.h"

// canto superior esquerdo da zona de jogo no ecra
const int ORIGEM_LINHA = 1;
const int ORIGEM_COLUNA = 2;

// caixa da proxima peca
const int CAIXA_LINHA = ORIGEM_LINHA + 1;                              // 2
const int CAIXA_COLUNA = ORIGEM_COLUNA + 2 * Tabuleiro::colunas + 4;    // 26
const int CAIXA_ALTURA = 7;    // conta com as 2 linhas da moldura
const int CAIXA_LARGURA = 12;   // conta com as 2 colunas da moldura

// onde fica o (0,0) da proxima peca, dentro da caixa
const int PROXIMA_LINHA = CAIXA_LINHA + 3;
const int PROXIMA_COLUNA = CAIXA_COLUNA + 6;

Ecra::Ecra()
{
    initscr(); //Inicia o modo ncurses e aloca as estruturas da janela principal
    cbreak(); //as teclas ficam disponíveis imediatamente sem esperar pelo Enter
    noecho(); //Impede que os caracteres lidos com getch() sejam escritos automaticamente no terminal
    keypad(stdscr, TRUE); //Permite que getch() reconheça teclas especiais e setas do teclado (como KEY_LEFT, KEY_RIGHT, KEY_DOWN, KEY_UP)
    nodelay(stdscr, TRUE);   // getch() nao fica a espera de uma tecla
    curs_set(0); //Esconde o cursor do terminal
}

Ecra::~Ecra() //destrutor
{
    endwin(); //Encerra o modo de interface do ncurses
}

int Ecra::lerTecla() const
{
    return getch();
}

void Ecra::desenhar(const Tabuleiro& tabuleiro, const Peca& peca, const Peca& proximaPeca) const
{
    erase();
    desenharTabuleiro(tabuleiro);
    desenharPeca(peca);
    desenharCaixa();
    desenharProximaPeca(proximaPeca);
    int colunaAjuda = ORIGEM_COLUNA + 2 * Tabuleiro::colunas + 4;
    mvprintw(CAIXA_LINHA + CAIXA_ALTURA, colunaAjuda, "^      rodar");
    mvprintw(CAIXA_LINHA + CAIXA_ALTURA + 1, colunaAjuda, "<- ->  mover"); //vai dar print das intruções ao lado do tabuleiro
    mvprintw(CAIXA_LINHA + CAIXA_ALTURA + 2, colunaAjuda, "v      descer");
    mvprintw(CAIXA_LINHA + CAIXA_ALTURA + 3 , colunaAjuda, "q      sair");
    refresh();
}

void Ecra::desenharTabuleiro(const Tabuleiro& tabuleiro) const
{//Percorre as 20 linhas: desenha | à esquerda e à direita e "[]" em cada casa ocupada. No fim desenha o fundo com -.
    for (int l = 0; l < Tabuleiro::linhas; l++)
    {
        mvaddch(ORIGEM_LINHA + l, ORIGEM_COLUNA - 1, '|'); //Escreve um carácter numa posição
        mvaddch(ORIGEM_LINHA + l, ORIGEM_COLUNA + 2 * Tabuleiro::colunas, '|');
        for (int c = 0; c < Tabuleiro::colunas; c++)
            if (tabuleiro.estaOcupada(l, c))
                mvprintw(ORIGEM_LINHA + l, ORIGEM_COLUNA + 2 * c, "[]"); //Escreve texto numa posição
    }
    for (int c = -1; c <= 2 * Tabuleiro::colunas; c++)
        mvaddch(ORIGEM_LINHA + Tabuleiro::linhas, ORIGEM_COLUNA + c, '-');
}

void Ecra::desenharCaixa() const
{ // moldura da caixa da proxima peca
    int ultimaLinha = CAIXA_LINHA + CAIXA_ALTURA - 1;
    int ultimaColuna = CAIXA_COLUNA + CAIXA_LARGURA - 1;

    // linhas de cima e de baixo
    for (int c = CAIXA_COLUNA; c <= ultimaColuna; c++)
    {
        mvaddch(CAIXA_LINHA, c, '-');
        mvaddch(ultimaLinha, c, '-');
    }

    // lados esquerdo e direito
    for (int l = CAIXA_LINHA; l <= ultimaLinha; l++)
    {
        mvaddch(l, CAIXA_COLUNA, '|');
        mvaddch(l, ultimaColuna, '|');
    }

    mvaddch(CAIXA_LINHA, CAIXA_COLUNA, '+');
    mvaddch(ultimaLinha , CAIXA_COLUNA, '+');
    mvaddch(CAIXA_LINHA, ultimaColuna, '+');
    mvaddch(ultimaLinha , ultimaColuna , '+');
    mvprintw(CAIXA_LINHA -1 , CAIXA_COLUNA, "Proxima");
}

void Ecra::desenharPeca(const Peca& peca) const
{ //Pede os 4 blocos à Peca e escreve "[]" em cada um
    Posicao blocos[Peca::NUM_BLOCOS];
    peca.obterBlocos(blocos);
    for (int i = 0; i < Peca::NUM_BLOCOS; i++)
        mvprintw(ORIGEM_LINHA + blocos[i].linha,ORIGEM_COLUNA + 2 * blocos[i].coluna, "[]");
}
    void Ecra::desenharProximaPeca(const Peca& proximaPeca)const {
        Posicao P = proximaPeca.obterPosicao();
        Posicao blocos[Peca::NUM_BLOCOS];
        proximaPeca.obterBlocos(blocos);
        for (int i = 0; i < Peca::NUM_BLOCOS; i++)
            mvprintw(PROXIMA_LINHA +  (blocos[i].linha - P.linha) ,PROXIMA_COLUNA + 2* (blocos[i].coluna - P.coluna) -1 , "[]");
    }
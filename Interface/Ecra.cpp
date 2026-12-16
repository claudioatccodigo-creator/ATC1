#include "Ecra.h"
#include <curses.h>
#include "Tabuleiro.h"
#include "Peca.h"



using namespace std;

// tamanho de tudo o que se desenha no jogo (para centrar)
const int LARGURA_JOGO = 37;
const int ALTURA_JOGO = 21;

// caixa da proxima peca (distancia a origem)
const int CAIXA_LINHA = 1;
const int CAIXA_COLUNA = 2 * Tabuleiro::colunas + 4;
const int CAIXA_ALTURA = 7;
const int CAIXA_LARGURA = 12;

// (0,0) da proxima peca (distancia a origem)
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
    origemLinha = (LINES - ALTURA_JOGO) / 2;
    origemColuna = (COLS - LARGURA_JOGO) / 2 + 1;
    if (has_colors()) {
        start_color();
        // init_pair(ID_DO_PAR, COR_TEXTO, COR_FUNDO);
        init_pair(1, COLOR_BLACK, COLOR_CYAN);    // Peça I
        init_pair(2, COLOR_BLACK, COLOR_YELLOW);  // Peça O
        init_pair(3, COLOR_BLACK, COLOR_MAGENTA); // Peça T
        init_pair(4, COLOR_BLACK, COLOR_GREEN);   // Peça S
        init_pair(5, COLOR_BLACK, COLOR_RED);     // Peça Z
        init_pair(6, COLOR_BLACK, COLOR_BLUE);    // Peça J
        init_pair(7, COLOR_BLACK, COLOR_WHITE);   // Peça L (ncurses não tem laranja nativo)
        // sombra: cor da peca na letra, fundo preto (par = cor + 7)
        init_pair(8, COLOR_CYAN, COLOR_BLACK);
        init_pair(9, COLOR_YELLOW, COLOR_BLACK);
        init_pair(10, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(11, COLOR_GREEN, COLOR_BLACK);
        init_pair(12, COLOR_RED, COLOR_BLACK);
        init_pair(13, COLOR_BLUE, COLOR_BLACK);
        init_pair(14, COLOR_WHITE, COLOR_BLACK);
    }
}



Ecra::~Ecra() //destrutor
{
    endwin(); //Encerra o modo de interface do ncurses
}

int Ecra::lerTecla() const
{
    return getch();
}
void Ecra::esperarTecla() const
{
    flushinp();                  // deita fora as teclas que ficaram na fila
    while (getch() == ERR)       // enquanto ninguem carregar em nada...
        napms(50);               // ...espera um bocadinho
}
string Ecra::getNome()const {
    erase();
    const int TAMANHO_NOME = 15;                 // maximo de letras do nome
    char texto[TAMANHO_NOME + 1];
    int linhaMeio = LINES / 2;
    int colunaTexto = (COLS - 21) / 2;           // "Digite a sua GamerTag" tem 21 letras
    int colunaNome = (COLS - TAMANHO_NOME) / 2;
    mvprintw(linhaMeio - 2, colunaTexto, "Digite a sua GamerTag");
    refresh();
    echo();
    nodelay(stdscr, FALSE);
    curs_set(1);
    mvgetnstr(linhaMeio, colunaNome, texto, TAMANHO_NOME);
    noecho();
    nodelay(stdscr, TRUE);
    curs_set(0);
    return string(texto);

}

void Ecra::desenhar(const Tabuleiro& tabuleiro, const Peca& peca, const Peca& proximaPeca, int Pontos) const
{
    erase();
    desenharTabuleiro(tabuleiro);
    desenharSombra(tabuleiro, peca);
    desenharPeca(peca);
    desenharCaixa();
    desenharProximaPeca(proximaPeca);
    int linhaAjuda = origemLinha + CAIXA_LINHA + CAIXA_ALTURA;
    int colunaAjuda = origemColuna + CAIXA_COLUNA;
    mvprintw(linhaAjuda, colunaAjuda, "^      rodar");
    mvprintw(linhaAjuda + 1, colunaAjuda, "<- ->  mover"); //vai dar print das intruções ao lado do tabuleiro
    mvprintw(linhaAjuda + 2, colunaAjuda, "v      descer");
    mvprintw(linhaAjuda + 3, colunaAjuda, "q      sair");
    mvprintw(linhaAjuda + 5, colunaAjuda, "Pontos: %d", Pontos);

    refresh();
}
void Ecra::desenharMenu() const
{
    erase();
    const int LARGURA_TITULO = 40;
    int colunaTitulo = (COLS - LARGURA_TITULO) / 2;
    // TETRIS em letras grandes (5 linhas, uma por mvprintw)
    mvprintw(2, colunaTitulo, "#####  #####  #####  #####    #    #####");
    mvprintw(3, colunaTitulo, "  #    ##       #    #   #    #    #    ");
    mvprintw(4, colunaTitulo, "  #    #####    #    #####    #    #####");
    mvprintw(5, colunaTitulo, "  #    ##       #    # ##     #        #");
    mvprintw(6, colunaTitulo, "  #    #####    #    #  ##    #    #####");

    const int LARGURA = 18;        // largura da opcao mais comprida
    int coluna = (COLS - LARGURA) / 2;
    int primeiraLinha = 10;
    // opcoes
    mvprintw(primeiraLinha, coluna, "1 - Jogar");
    mvprintw(primeiraLinha + 2, coluna, "2 - Classificacoes");
    mvprintw(primeiraLinha + 4, coluna, "3 - Sair");

    refresh();
}
void Ecra::desenharClassificacoes(std::vector <Registo> const& lista) const {
    erase();

    const int LARGURA_TITULO = 39;
    int colunaTitulo = (COLS - LARGURA_TITULO) / 2;
    mvprintw(1, colunaTitulo, "###    ##   #  #  #  #  ###  #  #   ###");
    mvprintw(2, colunaTitulo, "#  #  #  #  ## #  # #    #   ## #  #   ");
    mvprintw(3, colunaTitulo, "###   ####  # ##  ##     #   # ##  # ##");
    mvprintw(4, colunaTitulo, "# #   #  #  #  #  # #    #   #  #  #  #");
    mvprintw(5, colunaTitulo, "#  #  #  #  #  #  #  #  ###  #  #   ###");

    const int MAX_LINHAS = 10;     // Top 10
    const int LARGURA = 30;        // nome + pontinhos + pontos
    int coluna = (COLS - LARGURA) / 2;
    int primeiraLinha = 8;

    if (lista.empty())
    {
        mvprintw(primeiraLinha, coluna, "Ainda nao ha classificacoes");
    }

    for (int i = 0; i < (int)lista.size() && i < MAX_LINHAS; i++)
    {
        std::string pontos = std::to_string(lista[i].Pontos);
        int numPontinhos = LARGURA - 4 - (int)lista[i].Nome.size() - (int)pontos.size();
        if (numPontinhos < 1) numPontinhos = 1;
        std::string pontinhos(numPontinhos, '.');

        mvprintw(primeiraLinha + i, coluna, "%2d. %s%s%s",
            i + 1, lista[i].Nome.c_str(), pontinhos.c_str(), pontos.c_str());
    }

    mvprintw(primeiraLinha + MAX_LINHAS + 2, coluna, "Carrega numa tecla para voltar");
    refresh();
}

void Ecra::desenharTabuleiro(const Tabuleiro& tabuleiro) const
{
    for (int l = 0; l < Tabuleiro::linhas; l++)
    {
        mvaddch(origemLinha + l, origemColuna - 1, '|');
        mvaddch(origemLinha + l, origemColuna + 2 * Tabuleiro::colunas, '|');
        for (int c = 0; c < Tabuleiro::colunas; c++)
            if (tabuleiro.estaOcupada(l, c)) {
                int cor = tabuleiro.corOcupada(l, c);
                attron(COLOR_PAIR(cor));
                mvprintw(origemLinha + l, origemColuna + 2 * c, "  ");
                attroff(COLOR_PAIR(cor));
            }
    }
    for (int c = -1; c <= 2 * Tabuleiro::colunas; c++)
        mvaddch(origemLinha + Tabuleiro::linhas, origemColuna + c, '-');
}


void Ecra::desenharCaixa() const
{ // moldura da caixa da proxima peca
    int topo = origemLinha + CAIXA_LINHA;
    int esquerda = origemColuna + CAIXA_COLUNA;
    int ultimaLinha = topo + CAIXA_ALTURA - 1;
    int ultimaColuna = esquerda + CAIXA_LARGURA - 1;

    // linhas de cima e de baixo
    for (int c = esquerda; c <= ultimaColuna; c++)
    {
        mvaddch(topo, c, '-');
        mvaddch(ultimaLinha, c, '-');
    }

    // lados esquerdo e direito
    for (int l = topo; l <= ultimaLinha; l++)
    {
        mvaddch(l, esquerda, '|');
        mvaddch(l, ultimaColuna, '|');
    }

    mvaddch(topo, esquerda, '+');
    mvaddch(ultimaLinha, esquerda, '+');
    mvaddch(topo, ultimaColuna, '+');
    mvaddch(ultimaLinha, ultimaColuna, '+');
    mvprintw(topo - 1, esquerda, "Proxima");
}
void Ecra::desenharSombra(const Tabuleiro& tabuleiro, const Peca& peca) const
{
    int d = tabuleiro.distanciaQueda(peca);
    Posicao blocos[Peca::NUM_BLOCOS];
    peca.obterBlocos(blocos);

    int par = peca.obtercor() + 7;
    attron(COLOR_PAIR(par));
    for (int i = 0; i < Peca::NUM_BLOCOS; i++)
        mvprintw(origemLinha + blocos[i].linha + d, origemColuna + 2 * blocos[i].coluna, "[]");
    attroff(COLOR_PAIR(par));
}

void Ecra::desenharPeca(const Peca& peca) const
{
    Posicao blocos[Peca::NUM_BLOCOS];
    peca.obterBlocos(blocos);
    attron(COLOR_PAIR(peca.obtercor()));   // novo
    for (int i = 0; i < Peca::NUM_BLOCOS; i++)
        mvprintw(origemLinha + blocos[i].linha, origemColuna + 2 * blocos[i].coluna, "  ");
    attroff(COLOR_PAIR(peca.obtercor()));  // novo
}

void Ecra::desenharProximaPeca(const Peca& proximaPeca) const
{
    Posicao P = proximaPeca.obterPosicao();
    Posicao blocos[Peca::NUM_BLOCOS];
    proximaPeca.obterBlocos(blocos);
    attron(COLOR_PAIR(proximaPeca.obtercor()));   // novo
    for (int i = 0; i < Peca::NUM_BLOCOS; i++)
        mvprintw(origemLinha + PROXIMA_LINHA + (blocos[i].linha - P.linha), origemColuna + PROXIMA_COLUNA + 2 * (blocos[i].coluna - P.coluna) - 1, "  ");
    attroff(COLOR_PAIR(proximaPeca.obtercor()));  // novo
}

void Ecra::mensagemERRO(const std::string& ficheiro)const {
    const int LARGURA_TITULO = 26;
    int colunaTitulo = (COLS - LARGURA_TITULO) / 2;
    std::string aviso = "Verifique a integridade do ficheiro " + ficheiro;
    erase();
    mvprintw(2, colunaTitulo, "#####  #####  #####  #####");
    mvprintw(3, colunaTitulo, "##     #   #  #   #  #   #");
    mvprintw(4, colunaTitulo, "#####  #####  #####  #   #");
    mvprintw(5, colunaTitulo, "##     # ##   # ##   #   #");
    mvprintw(6, colunaTitulo, "#####  #  ##  #  ##  #####");
    mvprintw(16, (COLS - 63) / 2, "Ocorreu um erro de juntas. O ficheiro pedido nao foi encontrado");
    mvprintw(17, (COLS - (int)aviso.size()) / 2, "%s", aviso.c_str());
    mvprintw(19, (COLS - 30) / 2, "Carrega numa tecla para voltar");
    refresh();
}

void Ecra::limpaTeclas()const {
    flushinp();
}

void Ecra::desenharGameOver()const {
    const int LARGURA_TITULO = 57;
    int colunaTitulo = (COLS - LARGURA_TITULO) / 2;
    erase();
    mvprintw(2, colunaTitulo, "#####  #####  #   #  #####     #####  #   #  #####  #####");
    mvprintw(3, colunaTitulo, "#      #   #  ## ##  #         #   #  #   #  #      #   #");
    mvprintw(4, colunaTitulo, "# ###  #####  # # #  ####      #   #  #   #  ####   #####");
    mvprintw(5, colunaTitulo, "#   #  #   #  #   #  #         #   #   # #   #      # #  ");
    mvprintw(6, colunaTitulo, "#####  #   #  #   #  #####     #####    #    #####  #  ##");
    mvprintw(18, (COLS-30)/2, "Carrega numa tecla para voltar");
    refresh();
}
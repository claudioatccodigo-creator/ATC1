#include "Jogo.h"
#include <stdexcept>

Jogo::Jogo() {
	srand((unsigned)time(nullptr));
	peca = nullptr ;
	proximaPeca = nullptr ;
    Pontos = 0;
    Nome = "";
}
Jogo::~Jogo() {
	delete peca;
	delete proximaPeca;
}
Peca* Jogo::criarPeca()
{
    int npeca = rand() % 7;
    switch (npeca) {
    case 0:
        return new PecaO();
    case 1:
        return new PecaI();
    case 2:
        return new PecaT();
    case 3:
        return new PecaL();
    case 4:
        return new PecaJ();
    case 5:
        return new PecaS();
    case 6:
        return new PecaZ();
    default:
        return new PecaO();

    }

}
bool Jogo::tentarMover(Peca& p, const Tabuleiro& tabuleiro, int dLinha, int dColuna)
{
    p.deslocar(dLinha, dColuna);
    if (!tabuleiro.cabe(p))
    {
        p.deslocar(-dLinha, -dColuna);
        return false;
    }
    return true;
}
bool Jogo::tentarRodar(Peca& p, const Tabuleiro& tabuleiro) {
    p.rodar();
    if (!tabuleiro.cabe(p))
    {
        p.rodarContrario();
        return false;
    }
    return true;
}
void Jogo::tentarSaltar(Peca& p, const Tabuleiro& tabuleiro) {
    while (tentarMover(p, tabuleiro, 1, 0)){}
        return;
}
void Jogo::jogarPartida() {
    // tudo o que tem de comecar do zero em cada partida
    Tabuleiro tabuleiro;
    int contadorFrames = 0;
    bool aJogar = true;

    peca = criarPeca();
    proximaPeca = criarPeca();
    Pontos = 0;

    while (aJogar)
    {
        // 1. teclas
        int tecla = ecra.lerTecla();
        switch (tecla)
        {
        case KEY_LEFT:
            tentarMover(*peca, tabuleiro, 0, -1);
            break;
        case KEY_RIGHT:
            tentarMover(*peca, tabuleiro, 0, 1);
            break;
        case KEY_DOWN:
            tentarMover(*peca, tabuleiro, 1, 0);
            break;
        case KEY_UP:
            tentarRodar(*peca, tabuleiro);
            break;
        case ' ':
            tentarSaltar(*peca, tabuleiro);
            contadorFrames = FRAMES_POR_QUEDA;   // fixa ja neste frame
            break;
        case 'q':
            aJogar = false;
            break;
        }

        // 2. a Peca desce sozinha
        contadorFrames++;
        if (contadorFrames >= FRAMES_POR_QUEDA)
        {
            contadorFrames = 0;

            // 3. não conseguiu descer: chegou ao fundo
            if (!tentarMover(*peca, tabuleiro, 1, 0))
            {
                tabuleiro.fixar(*peca);
                ecra.limpaTeclas();
                Pontos += Pontuar(tabuleiro.eliminarLinhasCompletas());
                delete peca;
                peca = proximaPeca;
                proximaPeca = criarPeca();
                if (!tabuleiro.cabe(*peca))
                {
                    aJogar = false; // a Peca nova não cabe: fim do jogo
                }
            }
        }

        // 4. desenhar
        ecra.desenhar(tabuleiro, *peca, *proximaPeca,Pontos);

        // 5. esperar
        napms(MS_POR_FRAME);
    }

    // fim da partida: apagar as pecas
    delete peca;
    delete proximaPeca;
    peca = nullptr ;    // porque e que isto e importante? (pensa no destrutor)
    proximaPeca = nullptr ;
}
int Jogo::Pontuar(int linhas) const{
    switch (linhas) {
    case 1:
        return 40;
    case 2:
        return 100;
    case 3:
        return 300;
    case 4:
        return 1200;
    default:
        return 0;
    }
}
void Jogo::correrJogo() {
    bool aCorrer = true;
    while (aCorrer) {
        ecra.desenharMenu();          // vamos criar este metodo no Ecra
        int tecla = ecra.lerTecla();

        switch (tecla)
        {
        case '1':
            try {
                Nome = ecra.getNome();
                jogarPartida();
                ecra.desenharGameOver();
                ecra.esperarTecla();
                classificacoes.atualizarLista(Nome,Pontos);
            }
            catch (const std::runtime_error& e) {
                ecra.mensagemERRO(e.what());
                ecra.esperarTecla();
            }
               break;           
        case '2':
            ecra.desenharClassificacoes(classificacoes.getLista());
            ecra.esperarTecla();
            break;
        case '3':
            aCorrer = false;                    // sair
                break;
        }

        napms(MS_POR_FRAME);                   // porque e que isto aqui e preciso?
    }
}




# PROJECTATCCC - Tetris (ATC 1)

Tetris em modo de texto, feito em C++ com PDCurses (Visual Studio).

## Como abrir e jogar

1. Abre `PROJECTATCCC.sln` no Visual Studio.
2. O projeto procura o PDCurses em `C:\Users\david\PDCurses-3.9-x64\PDCurses-3.9`.
   Noutro computador, muda esse caminho em *Propriedades do projeto → C/C++ → Diretórios de inclusão adicionais*
   e em *Vinculador → Diretórios de bibliotecas adicionais*.
3. Carrega em F5 para compilar e jogar.

### Teclas

| Tecla | Ação |
|---|---|
| ← → | mover |
| ↓ | descer |
| ↑ | rodar |
| q | sair |

## Estrutura

- `Peca` (classe base) e as 7 peças `PecaO`, `PecaI`, `PecaT`, `PecaL`, `PecaJ`, `PecaS`, `PecaZ`
- `Tabuleiro`: matriz do jogo, colisões e linhas completas
- `Ecra`: único sítio que usa o PDCurses (desenho e teclado)
- `Diagrama/`: diagrama de classes (PNG e PlantUML)

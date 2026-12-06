# PROJECTATCCC - Tetris (ATC 1)

Tetris em modo de texto, feito em C++ com PDCurses (Visual Studio).

## Jogar já (pronto a executar)

1. Descarrega o ficheiro [`Executavel/PROJECTATCCC.exe`](Executavel/PROJECTATCCC.exe).
2. Faz duplo clique para abrir.

Funciona em Windows 10/11 de 64 bits. Se aparecer o erro *"VCRUNTIME140.dll não foi encontrado"*,
instala o Microsoft Visual C++ Redistributable (x64):
https://aka.ms/vs/17/release/vc_redist.x64.exe

### Teclas

| Tecla | Ação |
|---|---|
| ← → | mover |
| ↓ | descer |
| ↑ | rodar |
| q | sair |

## Compilar o código

1. Abre `PROJECTATCCC.sln` no Visual Studio.
2. O projeto procura o PDCurses em `C:\Users\david\PDCurses-3.9-x64\PDCurses-3.9`.
   Noutro computador, muda esse caminho em *Propriedades do projeto → C/C++ → Diretórios de inclusão adicionais*
   e em *Vinculador → Diretórios de bibliotecas adicionais*.
3. Compila em `Release | x64` e corre (F5).

## Estrutura

- `Peca` (classe base) e as 7 peças `PecaO`, `PecaI`, `PecaT`, `PecaL`, `PecaJ`, `PecaS`, `PecaZ`
- `Tabuleiro`: matriz do jogo, colisões e linhas completas
- `Ecra`: único sítio que usa o PDCurses (desenho e teclado)
- `Diagrama/`: diagrama de classes (PNG e PlantUML)

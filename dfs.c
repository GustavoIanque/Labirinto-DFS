#include "dfs.h"

static int visitado[li][co];

void limparCaminhoDFS()
{
    for (int i = 0; i < li; i++)
    {
        for (int j = 0; j < co; j++)
        {
            visitado[i][j] = 0;
            if (labirinto[i][j] == CAMINHO_DFS)
            {
                labirinto[i][j] = CAMINHO;
            }
        }
    }
}

int buscarCaminho(int x, int y)
{
    if (x < 0 || x >= li || y < 0 || y >= co)
    {
        return 0;
    }

    if (labirinto[x][y] == SAIDA)
    {
        return 1;
    }

    if (labirinto[x][y] == PAREDE || visitado[x][y] == 1)
    {
        return 0;
    }

    visitado[x][y] = 1;
    if (labirinto[x][y] != JOGADOR)
    {
        labirinto[x][y] = CAMINHO_DFS;
    }

    if (buscarCaminho(x - 1, y)) return 1;
    if (buscarCaminho(x + 1, y)) return 1;
    if (buscarCaminho(x, y - 1)) return 1;
    if (buscarCaminho(x, y + 1)) return 1;

    if (labirinto[x][y] != JOGADOR)
    {
        labirinto[x][y] = CAMINHO;
    }

    return 0;
}
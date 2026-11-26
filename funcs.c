#include "funcs.h"
#include "dfs.h"

int labirinto[li][co] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1},
    {1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

void g_mapa(int passos)
{
    printf("=== LABIRINTO - DFS RECURSIVO ===\n");
    printf("👤 = Voce | ░ = Saida | █ = Parede | · = Caminho | * = Solucao DFS\n");
    printf("Movimentos: W=↑, S=↓, D=→, A=←, R=Resolver, N=Novo, Q=Sair\n");
    printf("Passos: %d\n\n", passos);

    for (int i = 0; i < li; i++)
    {
        for (int j = 0; j < co; j++)
        {
            switch (labirinto[i][j])
            {
            case JOGADOR:
                printf("👤 ");
                break;

            case PAREDE:
                printf("███");
                break;

            case CAMINHO:
                printf(" · ");
                break;

            case SAIDA:
                printf("░░░");
                break;

            case CAMINHO_DFS:
                printf(" * ");
                break;

            default:
                break;
            }
        }
        printf("\n");
    }
}

int movimento(int *li_atual, int *co_atual, char tecla, int *passos)
{
    int nova_li = *li_atual;
    int nova_co = *co_atual;

    switch (tecla)
    {
    case 'w':
        nova_li--;
        break;
    case 's':
        nova_li++;
        break;
    case 'd':
        nova_co++;
        break;
    case 'a':
        nova_co--;
        break;
    default:
        return 0;
    }

    int destino = labirinto[nova_li][nova_co];

    if (destino == PAREDE)
    {
        return 0;
    }

    if (destino == CAMINHO || destino == CAMINHO_DFS)
    {
        labirinto[*li_atual][*co_atual] = CAMINHO;
        labirinto[nova_li][nova_co] = JOGADOR;

        *li_atual = nova_li;
        *co_atual = nova_co;
        *passos = *passos + 1;
        return 0;
    }

    if (destino == SAIDA)
    {
        labirinto[*li_atual][*co_atual] = CAMINHO;
        labirinto[nova_li][nova_co] = JOGADOR;

        *li_atual = nova_li;
        *co_atual = nova_co;
        *passos = *passos + 1;
        return 1;
    }

    return 0;
}

void jogar()
{
    int li_jogador = 1;
    int co_jogador = 1;
    int venceu = 0;
    int passos = 0;

    labirinto[li_jogador][co_jogador] = JOGADOR;

    while (venceu == 0)
    {
        system("cls");
        g_mapa(passos);
        char tecla = tolower(getch());

        if (tecla == 'q')
        {
            printf("\nFim de jogo.\n");
            break;
        }

        if (tecla == 'n')
        {
            limparCaminhoDFS();
            labirinto[li_jogador][co_jogador] = CAMINHO;
            li_jogador = 1;
            co_jogador = 1;
            labirinto[li_jogador][co_jogador] = JOGADOR;
            passos = 0;
            continue;
        }

        if (tecla == 'r')
        {
            limparCaminhoDFS();
            if (buscarCaminho(li_jogador, co_jogador))
            {
                system("cls");
                g_mapa(passos);
                printf("\nCaminho encontrado! Pressione qualquer tecla para continuar...\n");
            }
            else
            {
                printf("\nNenhum caminho encontrado! Pressione qualquer tecla...\n");
            }
            getch();
            continue;
        }

        venceu = movimento(&li_jogador, &co_jogador, tecla, &passos);
    }

    if (venceu == 1)
    {
        system("cls");
        g_mapa(passos);
        printf("\nVoce Ganhou!!!\n");
        printf("Total de passos: %d\n", passos);
    }
}
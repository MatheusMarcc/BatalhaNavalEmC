#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void mostraTabuleiro(char tabuleiro[10][10], int eixoY)
{
    printf("  0 1 2 3 4 5 6 7 8 9 ");
    for(int i = 0; i < 10; i++)
    {
        printf("\n");
        printf("%c", eixoY); // casting
        for(int j = 0; j < 10; j++)
        {
            printf(" %c", tabuleiro[i][j]);
        }
        eixoY = eixoY + 1;
    }
}

void criaNaviosETabuleiro(char matriz[10][10])
{

    for(int i = 0; i < 10; i++)
    {
        for(int j = 0; j < 10; j++)
        {
            matriz[i][j] = '~';
        }
    }
}


void verificaAcerto(char tabuleiro[10][10], char navios[10][10], int abscissa, int ordenada)
{

    printf("\nInsira as coordenadas cartesianas: ");
    scanf(" %c %d", &ordenada, &abscissa);

    while(ordenada > 74 || abscissa > 9 || abscissa < 0)
    {
        printf("\nInsira coordenadas VALIDAS: ");
        scanf(" %c%d", &ordenada, &abscissa);
    }
        ordenada = ordenada - 'A'; //casting

    if(navios[ordenada][abscissa] == 'W')
    {
        tabuleiro[ordenada][abscissa] = 'x';
        printf("Parabens! \nVoce acertou nas coordenadas y: %d e x: %d", ordenada, abscissa);
    }else{
        tabuleiro[ordenada][abscissa] = 'o';
        printf("Tente na proxima tentativa. A coordenada esta vazia...");
    }
}

void sorteia(char navios[10][10],int tamanho)
{
    int x, y, posicaoValida;
    int H;
   do
    {
        x = rand() % 10;
        y = rand() % 10;
        H = rand() % 2;
        posicaoValida = 1;

        if(H == 1)
        {
            if(x + tamanho <= 10)
            {
                for(int i = 0; i < tamanho; i++)
                {
                    if(navios[y][x + i] != '~')
                    {
                        posicaoValida = 0;
                        break;
                    }
                }
                if(posicaoValida == 1)
                {
                    for(int i = 0; i < tamanho; i++)
                    {
                        navios[y][x + i] = 'W';
                    }
                }
            }
            else
            {
                posicaoValida = 0;
            }
        }
        else
        {
            if(y + tamanho <= 10)
            {
                for(int i = 0; i < tamanho; i++)
                {
                    if(navios[y + i][x] != '~')
                    {
                        posicaoValida = 0;
                        break;
                    }
                }
                if(posicaoValida == 1)
                {
                    for(int i = 0; i < tamanho; i++)
                    {
                        navios[y + i][x] = 'W';
                    }
                }
            }
            else
            {
                posicaoValida = 0;
            }
        }

    } while(posicaoValida == 0);
}

int verificaVitoria(char tabuleiro[10][10], int tiros)
{
    int acertos = 0;
    for(int i = 0; i < 10; i++)
    {
        for(int j = 0; j < 10; j++)
        {
            if(tabuleiro[i][j] == 'x')
            {
                acertos++;
            }
        }
    }

    if(acertos == 17)
    {
        printf("\nVoce ganhou!\n");
    }

    if(tiros == 25)
    {
        printf("\nTiros esgotados. Fim de jogo.");
    }
    printf("\nTiros restantes: %d \n\n", 25 - tiros);
}


int main()
{
    srand(time(NULL));
    char tabuleiro[10][10] ={{0}};
    char navios[10][10] = {{0}};
    int tamanhoNavio[9]= {4, 3, 3, 2, 1, 1, 1, 1, 1};
     int ordenada = 0;
    int abscissa = 0;
    int tiro, eixoY;
    tiro = 0;
    eixoY = 65;

    criaNaviosETabuleiro(tabuleiro);
    criaNaviosETabuleiro(navios);

    for(int i = 0;  i < 9; i++)
    {
        sorteia(navios, tamanhoNavio[i]);
    }

    printf("\t\t BATALHA NAVAL!\n\n");
    do
    {
       tiro = tiro + 1;

       mostraTabuleiro(tabuleiro, eixoY);

       verificaAcerto(tabuleiro, navios, abscissa, ordenada);

       verificaVitoria(tabuleiro, tiro);

    }while(tiro < 25);

    eixoY = 'A';
    mostraTabuleiro(navios, eixoY);
    return 0;
}

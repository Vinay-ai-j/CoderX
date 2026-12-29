#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int main()
{
    int x = 16;
    int y = 10;

    //New snake things !!
    int snakeX = 10;
    int snakeY = 4;

    //New Food things !!
    int foodX = 5;
    int foodY = 8;

    //New: Score and tail array
    int score = 0;
    int tailX[100],tailY[100];
    int taillen = 0;
    while (true)
    {
        system("cls");
        printf("===============   \n");
        printf("|  Score = %d |\n", score);
        printf("===============   \n");
        for (int i = 0; i < y; i++)
        {
            if (snakeX != 0 && snakeX != x - 1 && snakeY != 0 && snakeY != y - 1)
            {
            for (int j = 0; j < x; j++)
            {
                if (i == 0 || j == 0 || i == y-1 || j == x-1)
                {
                    printf("#");
                }
                else if (i == snakeY && j == snakeX)
                {
                    printf("O");
                }
                else if (i == foodY && j == foodX)
                {
                    printf("@");
                }
                else
                {
                    bool printedTail = false;
                    for (int k = 0; k < taillen; k++)
                    {
                        if (tailX[k] == j && tailY[k] == i)
                        {
                            printf("o");
                            printedTail = true;
                            break;
                        }
                    }
                    if (!printedTail)
                    {
                        printf(" ");
                    }
                }
            }
            printf("\n");
        }
        else 
        {
            printf("**** GAME OVER ****");
            break;
        }
        }

        char dir = '\0';
        printf("Enter the direction: w / a / d / s /q \n");
        scanf(" %c", &dir);

        for(int k = taillen-1;k>0;k--)
        {
            tailX[k]=tailX[k-1];
            tailY[k]=tailY[k-1];
        }
        if (taillen > 0)
        {
            tailX[0] = snakeX;
            tailY[0] = snakeY;
        }

        if (dir == 'w')
            snakeY--;
        else if (dir == 's')
            snakeY++;
        else if (dir == 'a')
            snakeX--;
        else if (dir == 'd')
            snakeX++;
        else
            break;

                // Score And more Food 
        if (snakeX == foodX && snakeY == foodY)
        {
            score += 10;
            taillen++; // FIX: Actually grow the tail!
            foodX = (rand() % (x - 2)) + 1;
            foodY = (rand() % (y - 2)) + 1;
        }

        // NEW: Check if the head hit any tail piece
        bool hitSelf = false;
        for (int k = 0; k < taillen; k++)
        {
            if (snakeX == tailX[k] && snakeY == tailY[k])
            {
                hitSelf = true;
                break;
            }
        }
        if (hitSelf)
        {
            system("cls");
            printf("**** GAME OVER (Hit your own tail!) ****\n");
            printf("Final Score: %d\n", score);
            break;
        }
    }

    return 0;
}
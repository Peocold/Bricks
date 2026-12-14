#include <stdio.h>
#include <stdlib.h>
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include <timers.h>
#include "print.h"

char Print_Content[GAME_WIDTH][GAME_HEIGHT];
GameInfo_t GameInfo =
{
    .score = 0,
    .state = START,
};
Plane_t Plane =
{
    .x = 16,
    .y = 16,
};

void Print_Init(void)
{
    for(int i = 0; i < 17; i++)
    {
        for(int j = 0; j < 36; j++)
        {
            Print_Content[i][j] = ' ';
        }
        Print_Content[i][36] = '\0';
    }
    Print_Content[Plane.y][Plane.x] = '=';
    Print_Content[Plane.y][Plane.x+1] = '=';
    printf("\033[8;18;18t");
    printf("\033[2J\033[H");
    fflush(stdout);
}

void vPrintScreenTask(TimerHandle_t xTimer)
{
    if(GameInfo.state == START)
    {
        for(int i = 0; i < 17; i++)
        {
            if(i == 16)
            {
                printf("%s",Print_Content[i]);
            }
            else
            {
                printf("%s\n",Print_Content[i]);
            }
        }
        fflush(stdout);
    }
}

void vBrickRefreshTask(TimerHandle_t xTimer)
{
    if(GameInfo.state == START)
    {
        for(int i = GAME_WIDTH - 2; i >= 0; i--)
        {
            for(int j = 0; j < GAME_HEIGHT - 1; j++)
            {
                if(Print_Content[i][j] == '_')
                {
                    if(i == GAME_WIDTH - 2)
                    {
                        GameInfo.state = OVER;
                        break;
                    }
                    Print_Content[i][j] = ' ';
                    Print_Content[i+1][j] = '_';
                }
            }
        }
        for(int i = 0; i < 5; i++)
        {
            Print_Content[0][rand() % 36] = '_';
        }
    }
}

void vBulletRefreshTask(TimerHandle_t xTimer)
{
    for(int i = 0; i < GAME_WIDTH; i++)
    {
        for(int j = 0; j < GAME_HEIGHT; j++)
        {
            if(Print_Content[i][j] == '|')
            {
                Print_Content[i][j] = ' ';
                if(i > 0 && Print_Content[i-1][j] != '_')
                {
                    Print_Content[i-1][j] = '|';
                }
                if(Print_Content[i-1][j] == '_')
                {
                    Print_Content[i-1][j] = ' ';
                    Print_Content[i][j] = ' ';
                    GameInfo.score++;
                }
            }
        }
    }
}
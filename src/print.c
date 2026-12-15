#include <stdio.h>
#include <stdlib.h>
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include <timers.h>
#include "print.h"

char Print_Content[GAME_HEIGHT][GAME_WIDTH];

GameInfo_t GameInfo;

Plane_t Plane =
{
    .x = 16,
    .y = 17,
};

void Game_Init(void)
{
    GameInfo.Runtime.sec = 0;
    GameInfo.Runtime.min = 0;
    GameInfo.Runtime.hour = 0;

    GameInfo.state = START;
    GameInfo.score = 0;

    for(int i = 0; i < GAME_HEIGHT; i++)
    {
        for(int j = 0; j < GAME_WIDTH - 1; j++)
        {
            Print_Content[i][j] = ' ';
        }
        Print_Content[i][GAME_WIDTH - 1] = '\0';
    }
    Print_Content[Plane.y][Plane.x] = '=';
    Print_Content[Plane.y][Plane.x+1] = '=';
    printf("\033[8;18;18t");
    printf("\033[2J\033[H");
    fflush(stdout);
}

void vPrintScreenTask(TimerHandle_t xTimer)
{
    printf("\033[3J\033[H");
    fflush(stdout);

    if(GameInfo.state == OVER)
    {
        printf("Score:%07d       GAME OVER!\033[K\n", GameInfo.score);
    }
    if(GameInfo.state == START)
    {
        GameInfo.Runtime.min = GameInfo.Runtime.sec / 60;
        GameInfo.Runtime.hour = GameInfo.Runtime.sec / 3600;
        printf("Score:%07d       Runtime:%01dh%02dm%02ds\033[K\n",GameInfo.score,
               GameInfo.Runtime.hour, GameInfo.Runtime.min,GameInfo.Runtime.sec % 60);
        
        for(int i = 0; i < GAME_HEIGHT; i++)
        {
            if(i == GAME_HEIGHT - 1)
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
    GameInfo.Runtime.sec++;
    if(GameInfo.state == START)
    {
        for(int i = GAME_HEIGHT - 2; i >= 0; i--)
        {
            for(int j = 0; j < GAME_WIDTH - 1; j++)
            {
                if(Print_Content[i][j] == '_')
                {
                    if(i == GAME_HEIGHT - 2)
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
            Print_Content[0][rand() % (GAME_WIDTH - 1)] = '_';
        }
    }
}

void vBulletRefreshTask(TimerHandle_t xTimer)
{
    if(GameInfo.state == START)
    {
        for(int i = 0; i < GAME_HEIGHT; i++)
        {
            for(int j = 0; j < GAME_WIDTH; j++)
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
}
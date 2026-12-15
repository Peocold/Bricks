#ifndef __PRINT_H
#define __PRINT_H

#include <timers.h>

#define GAME_HEIGHT 17
#define GAME_WIDTH 37

typedef struct Runtime_struct_t
{
    uint32_t sec;
    uint8_t min;
    uint8_t hour;
} Runtime_t;

typedef enum
{
    START,
    PAUSE,
    OVER,
    EXIT,
} State_t;

typedef struct GameInfo_struct_t
{
    Runtime_t Runtime;
    State_t state;
    int score;
} GameInfo_t;

typedef struct Plane_struct_t
{
    uint8_t x;
    uint8_t y;
} Plane_t;

void Print_Init(void);
void vPrintScreenTask(TimerHandle_t xTimer);
void vBrickRefreshTask(TimerHandle_t xTimer);
void vBulletRefreshTask(TimerHandle_t xTimer);

extern char Print_Content[GAME_HEIGHT][GAME_WIDTH];
extern GameInfo_t GameInfo;
extern Plane_t Plane;

#endif
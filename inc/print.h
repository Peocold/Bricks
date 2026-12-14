#ifndef __PRINT_H
#define __PRINT_H

#include <timers.h>

#define GAME_WIDTH 17
#define GAME_HEIGHT 37

typedef enum
{
    START,
    PAUSE,
    OVER,
    EXIT,
} State_t;

typedef struct GameInfo_struct_t
{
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

extern char Print_Content[17][37];
extern GameInfo_t GameInfo;
extern Plane_t Plane;

#endif
#include <stdio.h>
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include "print.h"
#include "ctrl.h"

void vPlaneMoveTask(void *pvParameter)
{
    const TickType_t xDelay20ms = pdMS_TO_TICKS(20);
    BaseType_t RxState = pdFALSE;
    uint8_t CtrlKey = 0;
    
    for(;;)
    {
        xQueueReceive(xMoveQueue, (void*)(&CtrlKey), xDelay20ms);
        if(RxState > 0)
        {
            Print_Content[Plane.y][Plane.x] = ' ';
            Print_Content[Plane.y][Plane.x+1] = ' ';
            switch(CtrlKey)
            {
                case 'w': case 'W':
                    if(Plane.y > 0)
                    {
                        Plane.y--;
                    }
                    break;
                case 's': case 'S':
                    if(Plane.y < GAME_WIDTH - 1)
                    {
                        Plane.y++;
                    }
                    break;
                case 'a': case 'A':
                    if(Plane.x > 0)
                    {
                        Plane.x--;
                    }
                    break;
                case 'd': case 'D':
                    if(Plane.x < GAME_HEIGHT - 3)
                    {
                        Plane.x++;
                    }
                    break;
                default:
                    break;
            }
            Print_Content[Plane.y][Plane.x] = '=';
            Print_Content[Plane.y][Plane.x+1] = '=';
        }
    }
}

void vShootTask(void *pvParameter)
{
    const TickType_t xDelay20ms = pdMS_TO_TICKS(20);
    
    for(;;)
    {
        uint32_t ulRxState = ulTaskNotifyTake(pdTRUE, xDelay20ms);
        if(ulRxState > 0)
        {
            Print_Content[Plane.y-1][Plane.x] = '|';
            Print_Content[Plane.y-1][Plane.x+1] = '|';
        }
    }
}
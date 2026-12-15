#include <stdio.h>
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include "print.h"
#include "ctrl.h"

void vPlaneMoveTask(void *pvParameter)
{
    const TickType_t xDelay10ms = pdMS_TO_TICKS(10);
    BaseType_t RxState = pdFALSE;
    uint8_t CtrlKey = 0;
    
    for(;;)
    {
        if(GameInfo.state == START)
        {
            RxState = xQueueReceive(xMoveQueue, &CtrlKey, xDelay10ms);
            if(RxState > 0)
            {
                /* 清空飞机旧位置 */
                Print_Content[Plane.y][Plane.x] = ' ';
                Print_Content[Plane.y][Plane.x+1] = ' ';

                /* 映射新位置 */
                switch(CtrlKey)
                {
                    case 'w': case 'W':
                        if(Plane.y > 0)
                        {
                            Plane.y--;
                        }
                        break;
                    case 's': case 'S':
                        if(Plane.y < GAME_HEIGHT - 1)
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
                        if(Plane.x < GAME_WIDTH - 3)
                        {
                            Plane.x++;
                        }
                        break;
                    default:
                        break;
                }

                /* 将新位置填入界面 */
                Print_Content[Plane.y][Plane.x] = '=';
                Print_Content[Plane.y][Plane.x+1] = '=';
            }
        }
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void vShootTask(void *pvParameter)
{
    const TickType_t xDelay10ms = pdMS_TO_TICKS(10);
    
    for(;;)
    {
        if(GameInfo.state == START)
        {
            uint32_t ulRxState = ulTaskNotifyTake(pdTRUE, xDelay10ms);

            /* 接到通知即发弹 */
            if(ulRxState > 0)
            {
                Print_Content[Plane.y-1][Plane.x] = '|';
                Print_Content[Plane.y-1][Plane.x+1] = '|';
            }
        }
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}
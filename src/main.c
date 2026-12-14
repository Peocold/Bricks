#include <stdio.h>
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include <timers.h>
#include <list.h>
#include "print.h"
#include "input.h"
#include "ctrl.h"

QueueHandle_t xMoveQueue = NULL;
TaskHandle_t xReadKeyTaskHandle = NULL;
TaskHandle_t xPlaneMoveTaskHandle = NULL;
TaskHandle_t xShootTaskHandle = NULL;

int main(const char *argv[], int argc)
{
    Term_Init();
    Print_Init();
    
    xMoveQueue = xQueueCreate(5, sizeof(uint8_t));

    xTaskCreate(vReadKeyTask,
                "Read Key",
                configMINIMAL_STACK_SIZE,
                NULL,
                3,
                &xReadKeyTaskHandle);

    xTaskCreate(vPlaneMoveTask, 
                "Plane Move",
                configMINIMAL_STACK_SIZE,
                NULL,
                2,
                &xPlaneMoveTaskHandle);

    xTaskCreate(vShootTask, 
                "Plane Move",
                configMINIMAL_STACK_SIZE,
                NULL,
                2,
                &xShootTaskHandle);

    TimerHandle_t xBrickRefreshTimer =
                 xTimerCreate("Brick Refresh",
                              pdMS_TO_TICKS(1000),
                              pdTRUE,
                              NULL,
                              vBrickRefreshTask);

    TimerHandle_t xBulletRefreshTimer =
                xTimerCreate("Bullet Refresh",
                             pdMS_TO_TICKS(100),
                             pdTRUE,
                             NULL,
                             vBulletRefreshTask);

    TimerHandle_t xPrintScreenTimer =
                xTimerCreate("Bullet Refresh",
                             pdMS_TO_TICKS(20),
                             pdTRUE,
                             NULL,
                             vPrintScreenTask);

    if(xBrickRefreshTimer != NULL && 
       xBulletRefreshTimer != NULL &&
       xPrintScreenTimer != NULL)
    {
        xTimerStart(xBrickRefreshTimer, 0);
        xTimerStart(xBulletRefreshTimer, 0);
        xTimerStart(xPrintScreenTimer, 0);
    }
    vTaskStartScheduler();
    while(1);
}
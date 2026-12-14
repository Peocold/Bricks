#ifndef __INPUT_H
#define __INPUT_H

#define KEY_EXIT 27

void vReadKeyTask(void *pvParameter);

extern QueueHandle_t xMoveQueue;
extern TaskHandle_t xShootTaskHandle;

#endif
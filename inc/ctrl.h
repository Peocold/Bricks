#ifndef __CTRL_H
#define __CTRL_H

void vPlaneMoveTask(void *pvParameter);
void vShootTask(void *pvParameter);

extern QueueHandle_t xMoveQueue;

#endif
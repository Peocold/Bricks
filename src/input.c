#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include <FreeRTOS.h>
#include <queue.h>
#include <task.h>
#include "print.h"
#include "input.h"

static struct termios g_old;
static int g_term_saved = 0;

void Term_Init(void)
{
    if(tcgetattr(STDIN_FILENO, &g_old) == -1)
    {
        return;
    }
    g_term_saved = 1;
    struct termios t = g_old;
    t.c_lflag &= ~(ICANON | ECHO);
    // 非阻塞
    t.c_cc[VMIN]  = 0;      
    t.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
}

void vReadKeyTask(void *pvParameter)
{
    uint8_t first_byte = 0;
    uint8_t input = 0;

    const TickType_t xDelay20ms = pdMS_TO_TICKS(20);
    
    for(;;)
    {
        // 没读取到或读取错误
        if(read(STDIN_FILENO, &first_byte, 1) <= 0)
        {
            continue;
        }

        input = first_byte;
        switch (input)
        {
            case 'p': case 'P':
                if(GameInfo.state == START)
                {
                    GameInfo.state = PAUSE;
                }
                break;
            case ' ':
                if(GameInfo.state == OVER)
                {
                    Game_Init();
                    break;
                }
                else
                {
                    GameInfo.state = START;
                    break;
                }
            default:
                switch(input)
                {
                    case 'w': case 'W':
                    case 's': case 'S':
                    case 'a': case 'A':
                    case 'd': case 'D':
                        xQueueSendToBack(xMoveQueue, &input, xDelay20ms);
                        break;
                    case 'j': case 'J':
                        xTaskNotifyGive(xShootTaskHandle);
                        break;
                    default:
                        break;
                }
                break;
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
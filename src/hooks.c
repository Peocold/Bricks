#include <stdio.h>
#include <stdlib.h>
#include <FreeRTOS.h>
#include <task.h>

void vAssertCalled(const char * const pcFileName, unsigned long ulLine)
{
    fprintf(stderr, "[FreeRTOS ASSERT] %s:%lu\n", pcFileName, ulLine);
    abort();
}

void vApplicationMallocFailedHook(void)
{
    fprintf(stderr, "[FreeRTOS] pvPortMalloc failed\n");
}

void vApplicationTickHook(void)
{
}

void vApplicationIdleHook(void)
{
}

void vApplicationDaemonTaskStartupHook(void)
{
}

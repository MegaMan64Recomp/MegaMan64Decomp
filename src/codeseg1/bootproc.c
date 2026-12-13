#include "common.h"
#include "nusys.h"

// data
s8 SystemCheckId = 0;

// nusys
OSThread IdleThread;
OSThread MainThread;

u64 IdleStack[NU_IDLE_STACK_SIZE / sizeof(u64)] __attribute__((aligned(16)));   /* Idle thread stack */
u64 nuMainStack[NU_MAIN_STACK_SIZE / sizeof(u64)] __attribute__((aligned(16))); /* boot/main thread stack */

void (*nuIdleFunc)(void);
static void idle(void* arg);

// externs
extern void mainproc(void* arg);

void bootproc(void* arg) {
    __osInitialize_common();
    osCreateThread(&IdleThread, NU_IDLE_THREAD_ID, idle, 0, (IdleStack + NU_IDLE_STACK_SIZE / 8), 10);
    osStartThread(&IdleThread);
}

void idle(void* arg) {
    u8 videoMode;

    nuIdleFunc = 0;
    nuPiInit();

    SystemCheckId = 0;
    if (osTvType == OS_VI_NTSC_LPN1) {
        SystemCheckId = 1;
    }

    switch (osTvType) {
        case OS_TV_NTSC:
        default:
            nuScCreateScheduler(OS_VI_NTSC_LAN1, 2);
            break;
        case OS_TV_MPAL:
            nuScCreateScheduler(OS_VI_MPAL_LAN1, 2);
            break;
    }

    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON | OS_VI_GAMMA_OFF | OS_VI_GAMMA_DITHER_OFF | OS_VI_DIVOT_ON);
    osCreateThread(&MainThread, NU_MAIN_THREAD_ID, mainproc, (void*)NULL,
                   (nuMainStack + NU_MAIN_STACK_SIZE / sizeof(u64)), NU_MAIN_THREAD_PRI);
    osStartThread(&MainThread);
    osSetThreadPri(&IdleThread, NU_IDLE_THREAD_PRI);
    while (1) {
        if (nuIdleFunc != NULL) {
            (*nuIdleFunc)();
        }
    }
}

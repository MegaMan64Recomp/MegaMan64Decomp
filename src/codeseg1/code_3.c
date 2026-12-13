#include "common.h"
#include "viint.h"

// Data
extern s32 DrawnFramesUnused;
extern s32 DrawnFrames;
extern u8 D_800A6C98;
extern s16 ScissorX;
extern s16 ScissorY;
extern s32 HiResEnabledBool;
extern s32 D_800A6CA4;
extern s32 taskNum;
u8 D_800A6DB0 = 0;

// Rodata

// Externs
extern void process_rumble(); // process_rumble
extern void func_8002609C();  // stub
extern u8 SystemCheckId;
extern u16 D_800A8850;
extern s32 D_800A6CA4;

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_3", mainproc);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_3", func_80026A30);
void gfx_retrace_callback(u32 gfxTaskNum) {
    process_rumble();
    DrawnFramesUnused++;

    if (D_800A6DB0 != 0) {
        return;
    } else {
        D_800A6DB0 = 1;
    }

    DrawnFrames++;
    func_80028C14(); // analogDeadzone
    if (D_800A6C98 == 0) {
        func_8002609C();
        func_800281BC(gfxTaskNum); // set_task_num

        if (SystemCheckId != 0) {
            if (SystemCheckId == 1) {
                func_80028470(0);
                func_8002891C(0);
                set_hires_enabled(0);
                SystemCheckId++;
            }
            debug_text(16, 24, 0, "This game is not designed for use");
            debug_text(16, 32, 0, "on this system.");
            D_800A8850 = -1;
        } else {
            func_800261C4();
            D_800A8850 = -1;
        }

        func_800276EC(gfxTaskNum); //process_display_list
    }

    switch (D_800A6CA4) {
        case 0:
            func_80028B28();
            D_800A6CA4 = -1;
            break;
        case 1:
            func_80028A58();
            D_800A6CA4 = -1;
            break;
    }

    D_800A6DB0 = 0;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_3", func_80026B9C);
void func_80026B9C(){
    rumble_status();
    osViSetYScale(1.0);
    osViBlack(1);
}
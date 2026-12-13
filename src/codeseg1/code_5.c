#include "common.h"
#include "nusys.h"

// BSS
NUContData gContData[4]; // D_801BC380;
u8 gContPattern;

void func_80028CB0();
extern void func_80032920();
extern void func_80028CFC();
extern void func_80026500(void*, s32, s32, s32, s32);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_5", func_80028BF0);
void func_80028BF0() {
    gContPattern = nuContInit();
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_5", func_80028C14);
void func_80028C14() {
    s32 i;
    u8 x, y;

    nuContDataGetExAll(gContData);

    // Apply stick deadzone
    for (i = 0; i < NU_CONT_MAXCONTROLLERS; i++) {
        x = gContData[i].stick_x + 4;
        if (x < 9) {
            gContData[i].stick_x = 0;
        }

        y = gContData[i].stick_y + 4;
        if (y < 9) {
            gContData[i].stick_y = 0;
        }
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_5", func_80028C90);
void func_80028C90() {
    func_80026810(func_80028CB0);
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_5", func_80028CB0);
void func_80028CB0() {
    s16 sVar1 = func_80026914();
    if (sVar1 == 0) {
        func_80026500(func_80032920, 0, 0, 0, 0);
        func_80026810(func_80028CFC);
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_5", func_80028CFC);
void func_80028CFC() {
    s16 sVar1 = func_80026914();
    if (sVar1 == 0) {
        func_80026838();
    }
}

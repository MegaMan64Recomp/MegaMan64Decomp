#include "common.h"
#include "nusys.h"
#include "dash_controller.h"

// typedef enum {
//     PS_NONE     = 0,
//     PS_SELECT   = (1 << 0),
//     PS_L3       = (1 << 1),
//     PS_R3       = (1 << 2),
//     PS_START    = (1 << 3),
//     PS_UP       = (1 << 4),
//     PS_RIGHT    = (1 << 5),
//     PS_DOWN     = (1 << 6),
//     PS_LEFT     = (1 << 7),
//     PS_L2       = (1 << 8),
//     PS_R2       = (1 << 9),
//     PS_L1       = (1 << 10),
//     PS_R1       = (1 << 11),
//     PS_TRIANGLE = (1 << 12),
//     PS_CIRCLE   = (1 << 13),
//     PS_CROSS    = (1 << 14),
//     PS_SQUARE   = (1 << 15),
// } PS_INPUT;

// typedef struct {
//     u8 unk0;
//     u8 unk1;
//     u16 buttonHeld;
//     u16 buttonHeldPrev;
//     u16 buttonPressed;
//     u16 buttonReleased;
//     u8 unksA_unused[8];
//     u8 unk12;
// } Controller;

extern void D_80215910;

//Data
// void* D_800A8D70[2] = {
//     &D_80215910,
//     &D_80215910
// };

// s16 sContConversionTable[16] = {
//    /*R_CBUTTONS*/   PS_L2,
//    /*L_CBUTTONS*/   PS_TRIANGLE,
//    /*D_CBUTTONS*/   PS_CIRCLE,
//    /*U_CBUTTONS*/   PS_SELECT,
//    /*R_TRIG*/       PS_R1,
//    /*L_TRIG*/       PS_L1,
//    /**/             PS_NONE,
//    /**/             PS_NONE,
//    /*R_JPAD*/       PS_RIGHT,
//    /*L_JPAD*/       PS_LEFT,
//    /*D_JPAD*/       PS_DOWN,
//    /*U_JPAD*/       PS_UP,
//    /*START_BUTTON*/ PS_START,
//    /*Z_TRIG*/       PS_L1,
//    /*B_BUTTON*/     PS_SQUARE,
//    /*A_BUTTON*/     PS_CROSS
// };

extern NUContData gContData[4];
extern Controller D_801D87C0;


INCLUDE_ASM("asm/nonmatchings/codeseg1/code_18", func_80032920);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_18", func_80032958);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_18", func_80032A90);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_18", func_80032BB0);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_18", func_80032BE4);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_18", cont_analog_to_dpad);
void cont_analog_to_dpad(NUContData* nInput, Controller* controller) {
    s8 xStick, yStick;
    s16 x, y;
    s32 x2, y2;
    s8 tempX, tempY;

    //X Axis
    xStick = abs(nInput->stick_x);
    
    if (xStick > 8) {
        xStick -= 8;
    } else {
        xStick = 0;
    }
    
    if (xStick < 15) {
        x = 0;
    } else {
        x = xStick;
    }
    
    //Y Axis
    yStick = abs(nInput->stick_y);
    
    if (yStick > 8) {
        yStick -= 8;
    } else {
        yStick = 0;
    }
    
    if (yStick < 15) {
        y = 0;
    } else {
        y = yStick;
    }

    xStick = x;
    yStick = y;
    if (xStick < 34 || yStick < 34) {
        if (yStick < xStick) {
            y = 0;
        } else {
            x = 0;
        }
    }

    //Assign X axis
    if (x << 0x18 != 0) {
        if (nInput->stick_x < 0) {
            controller->buttonHeld |= PS_LEFT;
        } else {
            controller->buttonHeld |= PS_RIGHT;
        }
    }
    
    //Assign Y axis
    if (y << 0x18 != 0) {
        if (nInput->stick_y  < 0) {
            controller->buttonHeld |= PS_DOWN;
        } else {
            controller->buttonHeld |= PS_UP;
        }
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_18", func_80032D70);
void cont_n64_to_psx(Controller* controller){
    s32 i;
    s32 tmp;

    controller->unk0 = 0;
    controller->buttonHeldPrev = controller->buttonHeld;
    controller->buttonHeld = 0;
    
    for(i = 0; i < ARRLEN(sContConversionTable); i++){
        if(gContData[0].button >> i & 1){
            controller->buttonHeld |= sContConversionTable[i];
        }
    }

    cont_analog_to_dpad(&gContData[0], controller);

    if((controller->buttonHeld & (PS_R1|PS_L1)) == (PS_R1|PS_L1)){
        controller->buttonHeld &= ~(PS_R1|PS_L1);
        controller->buttonHeld |= PS_R2;
    }

    controller->buttonPressed  = controller->buttonHeld &  ~controller->buttonHeldPrev;
    controller->buttonReleased = controller->buttonHeldPrev & ~controller->buttonHeld;

    func_80032EA8(controller);

    if((controller->unk1 & 3) == 1){
        controller->unk12 = 1;
    }

    if((controller->unk1 & 3) == 2){
        controller->unk12 = 0;
    }

    tmp = (controller->unk1 & 1) * 2;
    controller->unk1 = (controller->unk1 & 0xfd) | tmp;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_18", func_80032E88);
void func_80032E88(){
    cont_n64_to_psx(&D_801D87C0);
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_18", func_80032EA8);
void func_80032EA8(Controller* controller) {
    func_80032F24(controller, PS_UP, 0);
    func_80032F24(controller, PS_DOWN, 1);
    func_80032F24(controller, PS_LEFT, 2);
    func_80032F24(controller, PS_RIGHT, 3);
    func_80032F24(controller, PS_L1, 4);
    func_80032F24(controller, PS_R1, 5);
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_18", func_80032F24);

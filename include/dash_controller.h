#ifndef DASH_CONTROLLER_H
#define DASH_CONTROLLER_H

typedef enum {
    PS_NONE     = 0,
    PS_SELECT   = (1 << 0),
    PS_L3       = (1 << 1),
    PS_R3       = (1 << 2),
    PS_START    = (1 << 3),
    PS_UP       = (1 << 4),
    PS_RIGHT    = (1 << 5),
    PS_DOWN     = (1 << 6),
    PS_LEFT     = (1 << 7),
    PS_L2       = (1 << 8),
    PS_R2       = (1 << 9),
    PS_L1       = (1 << 10),
    PS_R1       = (1 << 11),
    PS_TRIANGLE = (1 << 12),
    PS_CIRCLE   = (1 << 13),
    PS_CROSS    = (1 << 14),
    PS_SQUARE   = (1 << 15),
} PS_INPUT;

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 buttonHeld;
    u16 buttonHeldPrev;
    u16 buttonPressed;
    u16 buttonReleased;
    u8 unksA_unused[8];
    u8 unk12;
} Controller;

extern void D_80215910;

void* D_800A8D70[2] = {
    &D_80215910,
    &D_80215910
};

s16 sContConversionTable[16] = {
   /*R_CBUTTONS*/   PS_L2,
   /*L_CBUTTONS*/   PS_TRIANGLE,
   /*D_CBUTTONS*/   PS_CIRCLE,
   /*U_CBUTTONS*/   PS_SELECT,
   /*R_TRIG*/       PS_R1,
   /*L_TRIG*/       PS_L1,
   /**/             PS_NONE,
   /**/             PS_NONE,
   /*R_JPAD*/       PS_RIGHT,
   /*L_JPAD*/       PS_LEFT,
   /*D_JPAD*/       PS_DOWN,
   /*U_JPAD*/       PS_UP,
   /*START_BUTTON*/ PS_START,
   /*Z_TRIG*/       PS_L1,
   /*B_BUTTON*/     PS_SQUARE,
   /*A_BUTTON*/     PS_CROSS
};

#endif
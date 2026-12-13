#include "common.h"

//Data
s32 D_800A6F30 = -1;
s32 D_800A6F34 = 0;
void* D_800A6F38 = 0;

u8 D_80139050[2048]; //texture data
u8 D_80139850[2048]; //texture data

//externs
extern void decompress_to_dest(s32, s32, void*);
INCLUDE_ASM("asm/nonmatchings/codeseg1/code_9", func_800294F0);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_9", func_80029554);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_9", func_80029884);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_9", func_80029C04);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_9", debug_text);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_9", func_80029CF4);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_9", func_80029D9C);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_9", func_80029E48);
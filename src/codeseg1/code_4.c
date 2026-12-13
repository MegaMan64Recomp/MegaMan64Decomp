#include "common.h"
#include "nusys.h"
#include "PR/ucode.h"

#undef nuGfxInit // Modified impl of nuGfxInit

#define NU_GFX_FRAMEBUFFER_ADDR_HD (0x80400000 - 640 * 480 * 2 * 3)
#define NU_GFX_FRAMEBUFFER0_ADDR_HD (NU_GFX_FRAMEBUFFER_ADDR_HD)
#define NU_GFX_FRAMEBUFFER1_ADDR_HD (NU_GFX_FRAMEBUFFER0_ADDR_HD + 640 * 480 * 2)
#define NU_GFX_FRAMEBUFFER2_ADDR_HD (NU_GFX_FRAMEBUFFER1_ADDR_HD + 640 * 480 * 2)

#define DL_SIZE 0x3C00U
#define DL_MAX_SIZE 0x1D800U

typedef struct GfxTaskNode {
    void* next; // GfxTaskNode
    void* prev; // GfxTaskNode
    void (*callbackFunc)(void*);
    void* callbackArg;
    s8 poolIndex;
    s8 unk11_pad;
    s16 unk12;
    s32 unk14;
} GfxTaskNode;

typedef struct GfxContext {
    /* 0x00 */ void* gfxPools[16];
    /* 0x40 */ void* gfxPoolsHead[16];
    /* 0x80 */ s16 unk_80;
    /* 0x82 */ s16 unk_82;
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ s16 unk_8A;
    /* 0x8C */ s16 ulx;
    /* 0x8E */ s16 uly;
    /* 0x90 */ s16 lrx;
    /* 0x92 */ s16 lry;
    /* 0x94 */ s16 fogStart;
    /* 0x96 */ s16 fogEnd;
    /* 0x98 */ RGBA32 fogRgba;
    /* 0x9C */ RGBA32 rgba;
    /* 0xA0 */ s8 primAlpha2;
    /* 0xA1 */ u8 fadeoutTimer;
    /* 0xA2 */ s8 unk_A2;
    /* 0xA3 */ s8 unk_A3;
    /* 0xA4 */ RGBA32 bgRGBA;
    /* 0xA8 */ s8 unk_A8;
    /* 0xA9 */ s8 hiResEnabled;
    /* 0xAA */ s8 bufferEnabled;
    /* 0xAB */ s8 bufferNum;
    /* 0xAC */ s8 unk_AC;
    /* 0xAD */ s8 unk_AD;
    /* 0xAE */ s8 unk_AE;
    /* 0xAF */ s8 unk_AF;
    /* 0xB0 */ Vp viewport;
    /* 0xC0 */ Mtx identMtx;
    /* 0x100 */ Mtx projMtx;
    /* 0x140 */ u16 perspNorm;
    /* 0x142 */ s16 unk_142;
    /* 0x144 */ s32 unk_144[16];
} GfxContext; // size = 0x188;

// Data
extern s32 gTaskNum;
s32 D_800A6DD0[2] = { NU_GFX_FRAMEBUFFER1_ADDR_HD, NU_GFX_FRAMEBUFFER2_ADDR_HD };

// BSS
void* sTaskPoolPtr[2];
void* sTaskPoolHead;
void* sTaskPoolEnd;

Gfx* sDispayLists[2];
Gfx* sDisplayListEnd;
s32 sDisplayListSize;

Gfx sDisplayList1[DL_SIZE];
Gfx sDisplayList2[DL_SIZE];

u8 sGfxPool1[0x11000];
u8 sGfxPool2[0x11000];

extern void* sRetraceFunc;

// BSS Common
extern GfxContext gGfxContext[1];
extern GfxContext* D_8019A6A4;
extern void* D_801A53D8;
extern s32 D_801BC17C; // DrawCalls
extern s32 D_80193C30;
extern u8 gDisplayListNum;
extern Gfx* gDisplayListHead;

// Externs
extern Gfx D_80224E80_ovl1;
extern Gfx D_80224F68_ovl1;
extern void* D_A4770;
extern void* D_D1450;
extern void* D_A5B00;
extern void* D_D1870;
extern u16 ScissorX;
extern u16 ScissorY;
extern u16* nuGfxZBuffer;
extern s32 HiResEnabledBool;
extern u16* nuGfxCfb_ptr;
extern Mtx D_801AF370;
extern s32 D_800A6CA4;
extern Mtx gIdentMtx;

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80027550);
// init_graphics
void func_80027550(void* func) {
    s32 i, j, k;
    s32 frameBufferNum;
    s32 dlSize;
    s32 poolSize;
    GfxContext* gfxContext;

    dlSize = ARRLEN(sDisplayList1);
    poolSize = ARRLEN(sGfxPool1);

    ScissorX = NU_GFX_INIT_SCREEN_WD;
    ScissorY = NU_GFX_INIT_SCREEN_HT;
    D_800A6CA4 = -1;
    D_8019A6A4 = 0;
    gDisplayListNum = 0;
    HiResEnabledBool = 0;
    gTaskNum = 0;

    sTaskPoolPtr[0] = sGfxPool1;
    sTaskPoolPtr[1] = sGfxPool2;
    sTaskPoolHead = sGfxPool1;
    sTaskPoolEnd = sGfxPool1 + poolSize;

    sDispayLists[0] = sDisplayList1;
    sDispayLists[1] = sDisplayList2;
    gDisplayListHead = sDisplayList1;
    sDisplayListEnd = sDisplayList1 + dlSize;

    sRetraceFunc = func;
    guMtxIdent(&gIdentMtx);

    for (i = 0; i < ARRLEN(gGfxContext); i++) {
        bzero(&gGfxContext[i], sizeof(GfxContext));
        gGfxContext[i].bufferNum = i;
    }

    bzero(NU_GFX_FRAMEBUFFER1_ADDR, NU_GFX_FRAMEBUFFER2_ADDR - NU_GFX_FRAMEBUFFER_ADDR);
    nuGfxInit();
    nuGfxFuncSet(sRetraceFunc);
    nuGfxDisplayOn();

    for (j = 0; j < ARRLEN(gGfxContext); j++) {
        gfxContext = &gGfxContext[j];
        for (k = 0; k < ARRLEN(gfxContext->gfxPools); k++) {
            gfxContext->gfxPools[k] = NULL;
            gfxContext->gfxPoolsHead[k] = NULL;
        }
    };
}

// process_gfx_callbacks or process_display_list
// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_800276EC);
void func_800276EC(s32 arg0) {
    s32 sp14;
    s32 ulx, uly, lrx, lry;
    Gfx* gfx;
    GfxContext* gfxContext;
    Vp* viewport;
    Mtx* identMtx;
    Mtx* projMtx;
    s32 width;
    u16* zbuffer;
    s32 unkVar;
    s32 i, j, k;
    s32 gfxContextIndex;
    s32 dither;
    GfxTaskNode* node;

    sp14 = -1;
    D_801A53D8 = 0;
    if (arg0 < 2) {
        D_801BC17C += 1;
        func_8002CAD0();

        gfx = sDispayLists[gDisplayListNum];
        sDisplayListEnd = gfx + DL_SIZE;
        gDisplayListHead = gfx;
        D_80193C30 = -1;
        gDisplayListHead++;
        gSPDisplayList(gfx++, &D_80224E80_ovl1);

        for (gfxContextIndex = 0; gfxContextIndex < ARRLEN(gGfxContext); gfxContextIndex++) {
            gfxContext = &gGfxContext[gfxContextIndex];
            if (gfxContext->fadeoutTimer > 0) {
                gfxContext->rgba.c.a += ((u8)gfxContext->primAlpha2 - gfxContext->rgba.c.a) / gfxContext->fadeoutTimer;
                gfxContext->fadeoutTimer--;
                if (!(gfxContext->fadeoutTimer & 0xFF) && (gfxContext->rgba.c.a > 0xF0) &&
                    !(gfxContext->rgba.rgba32 & ~0xFF)) {
                    rumble_status();
                }
            }
        }

        for (gfxContextIndex = 0; gfxContextIndex < ARRLEN(gGfxContext); gfxContextIndex++) {
            D_8019A6A4 = gfxContext = &gGfxContext[gfxContextIndex];

            if (gfxContext->bufferEnabled) {
                ulx = gfxContext->ulx;
                uly = gfxContext->uly;
                lrx = gfxContext->lrx + 1;
                lry = gfxContext->lry + 1;
                if (gfxContextIndex == 0) {
                    ulx = 0;
                    uly = 0;
                    lrx = ScissorX;
                    lry = ScissorY;
                }
                gDPSetScissor(gDisplayListHead++, G_SC_NON_INTERLACE, ulx, uly, lrx, lry);
                if ((gfxContext->hiResEnabled != 0) && (HiResEnabledBool == 0)) {
                    zbuffer = nuGfxZBuffer;
                    width = ScissorX - 1;

                    gDPSetDepthImage(gDisplayListHead++, OS_K0_TO_PHYSICAL(zbuffer));
                    gDPSetCycleType(gDisplayListHead++, G_CYC_FILL);
                    gDPSetColorImage(gDisplayListHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, width + 1,
                                     OS_K0_TO_PHYSICAL(zbuffer));
                    gDPSetFillColor(gDisplayListHead++, 0xFFFCFFFC);
                    gDPFillRectangle(gDisplayListHead++, 0, 0, width, ScissorY - 1);
                    gDPPipeSync(gDisplayListHead++);
                }
                if (gfxContext->unk_A8 != 0) {
                    gDPSetColorImage(gDisplayListHead++, G_IM_FMT_RGBA, G_IM_SIZ_16b, ScissorX,
                                     osVirtualToPhysical(nuGfxCfb_ptr));
                    gDPSetFillColor(gDisplayListHead++, PACK_FILL_COLOR(gfxContext->bgRGBA.c.r, gfxContext->bgRGBA.c.g,
                                                                        gfxContext->bgRGBA.c.b, 1));
                    gDPFillRectangle(gDisplayListHead++, 0, 0, ScissorX - 1, ScissorY - 1);
                    gDPPipeSync(gDisplayListHead++);
                }

                viewport = gfx_task_pool_alloc(sizeof(Vp));
                projMtx = gfx_task_pool_alloc(sizeof(Mtx));
                identMtx = gfx_task_pool_alloc(sizeof(Mtx));

                if (((viewport != NULL) & (projMtx != NULL)) && (identMtx != NULL)) {
                    memcpy(viewport, &gfxContext->viewport, sizeof(Vp));
                    memcpy(projMtx, &gfxContext->projMtx, sizeof(Mtx));
                    memcpy(identMtx, &gfxContext->identMtx, sizeof(Mtx));
                    memcpy(&D_801AF370, &gfxContext->projMtx, sizeof(Mtx));

                    gSPViewport(gDisplayListHead++, viewport);
                    gSPPerspNormalize(gDisplayListHead++, gfxContext->perspNorm);
                    gSPMatrix(gDisplayListHead++, projMtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPMatrix(gDisplayListHead++, identMtx, G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);

                    gSPFogPosition(gDisplayListHead++, gfxContext->fogStart, gfxContext->fogEnd);
                    gDPSetFogColor(gDisplayListHead++, gfxContext->fogRgba.c.r, gfxContext->fogRgba.c.g,
                                   gfxContext->fogRgba.c.b, gfxContext->fogRgba.c.a);

                    for (i = 0; i < ARRLEN(gfxContext->gfxPools); i++) {
                        node = gfxContext->gfxPools[i];
                        unkVar = gfxContext->unk_144[i];
                        if (unkVar != D_801A53D8) {
                            if (node != NULL) {
                                D_801A53D8 = unkVar;
                                switch (unkVar) {
                                    case 0:
                                        gSPLoadUcode(gDisplayListHead++, &D_A4770, &D_D1450);
                                        break;
                                    case 1:
                                        gSPLoadUcode(gDisplayListHead++, &D_A5B00, &D_D1870);
                                        break;
                                }
                                gSPMatrix(gDisplayListHead++, projMtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
                                gSPMatrix(gDisplayListHead++, identMtx, G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
                            }
                        }

                        while (node != NULL) {
                            sDisplayListSize = (u32)gDisplayListHead - (u32)sDispayLists[gDisplayListNum];
                            if (DL_MAX_SIZE < sDisplayListSize) {
                                break;
                            }
                            if ((sp14 == 4) && (D_80193C30 != sp14)) {
                                gDPSetColorDither(gDisplayListHead++, G_CD_BAYER);
                            }
                            sp14 = D_80193C30;
                            node->callbackFunc(node->callbackArg);
                            node = node->next;
                        }
                    }

                    if (gfxContext->rgba.c.a != 0) {
                        gSPDisplayList(gDisplayListHead++, &D_80224F68_ovl1);
                        gDPSetPrimColor(gDisplayListHead++, 0, 0, gfxContext->rgba.c.r, gfxContext->rgba.c.g,
                                        gfxContext->rgba.c.b, gfxContext->rgba.c.a);
                        gSPTextureRectangle(gDisplayListHead++, ulx * 4, uly * 4, lrx * 4, lry * 4, 0, 0, 0, 1024,
                                            1024);
                        gDPPipeSync(gDisplayListHead++);
                        gDPSetColorDither(gDisplayListHead++, G_CD_BAYER);
                    }
                }
            }
        }

        D_8019A6A4 = 0;
        gDPFullSync(gDisplayListHead++);
        gSPEndDisplayList(gDisplayListHead++);
        sDisplayListSize = (u32)gDisplayListHead - (u32)sDispayLists[gDisplayListNum];
        nuGfxTaskStart(sDispayLists[gDisplayListNum], sDisplayListSize, NU_GFX_UCODE_F3DEX2,
                       NU_SC_TASK_LOADABLE | NU_SC_SWAPBUFFER);
        gDisplayListNum = 1 - gDisplayListNum;
    }

    for (k = 0; k < ARRLEN(gGfxContext); k++) {
        gfxContext = &gGfxContext[k];
        for (j = 0; j < ARRLEN(gfxContext->gfxPools); j++) {
            gfxContext->gfxPools[j] = NULL;
            gfxContext->gfxPoolsHead[j] = NULL;
        }
    };

    sTaskPoolHead = sTaskPoolPtr[gDisplayListNum];
    sTaskPoolEnd = sTaskPoolHead + sizeof(sGfxPool1);
}

// set_task_num
// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_800281BC);
void func_800281BC(s32 taskNum) {
    gTaskNum = taskNum;
}

// gfx_pool_alloc
INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", gfx_task_pool_alloc);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028220);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", gfx_pool_enqueue_callback);
// void gfx_pool_enqueue_callback(s8 bufferIndex, s8 arenaIndex, void* func, void* funcArg) {
//     GfxTaskNode* taskNode;
//     GfxTaskNode* head;
//     GfxTaskNode* arenaBody;
//     GfxContext* gfxContext;
//     GfxContext* temp_t1;

//     temp_t1 = &gGfxContext[bufferIndex];

//     if (temp_t1->bufferEnabled != 0) {
//         taskNode = NULL;
//         // Check if Additional Scanlines < 2
//         if (gTaskNum < 2) {
//             head = D_800D6FA8;
//             taskNode = (GfxTaskNode*)((char*)head + 0x18);
//             if ((u32)D_800D6FAC < (u32)taskNode) {
//                 taskNode = NULL;
//             } else {
//                 D_800D6FA8 = taskNode;
//                 taskNode = head;
//             }
//         }
//         if (taskNode != NULL) {
//             gfxContext = (GfxContext*)((arenaIndex << 2) + (char*)temp_t1);
//             arenaBody = (GfxTaskNode*)&taskNode->body;
//             taskNode->next = NULL;
//             taskNode->prev = NULL;
//             arenaBody->func = func;
//             arenaBody->arenaIndex = arenaIndex;
//             arenaBody->arg = funcArg;
//             arenaBody->unk12 = 0;
//             if (gfxContext->arenaNext[0] != NULL) {
//                 taskNode->prev = gfxContext->arenaNext[0];
//                 gfxContext->arenaNext[0]->next = taskNode;
//             } else {
//                 gfxContext->arenaStart[0] = taskNode;
//             }
//             gfxContext->arenaNext[0] = taskNode;
//         }
//     }
// }

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028470);

// gfx_context_set_proj_mtx
// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028600);
void gfx_context_set_proj_mtx(s8 index, Mtx* m, s16 perspNorm) {
    GfxContext* context = &gGfxContext[index];

    memcpy(&context->projMtx, m, sizeof(Mtx));
    context->perspNorm = perspNorm;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028660);
// toggle_zbuff
s32 func_80028660(s8 index) {
    GfxContext* context = &gGfxContext[index];
    s32 ret;

    if (context->bufferEnabled) {
        context->bufferEnabled = false;
        ret = true;
    } else {
        ret = false;
    }
    return ret;
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_800286A8);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028794);
void func_80028794(s8 index, s8 r, s8 g, s8 b) {
    GfxContext* context = &gGfxContext[index];
    context->rgba.c.r = r;
    context->rgba.c.g = g;
    context->rgba.c.b = b;
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_800287CC);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028850);
// set_background_rgb
void set_background_rgb(s8 index, s8 r, s8 g, s8 b) {
    GfxContext* context = &gGfxContext[index];
    context->bgRGBA.c.r = r;
    context->bgRGBA.c.g = g;
    context->bgRGBA.c.b = b;
    return;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028888);
// set_fog
void set_fog(s8 index, s16 fogStart, s16 fogEnd, s8 r, s8 g, s8 b) {
    GfxContext* context = &gGfxContext[index];

    context->fogStart = fogStart;
    context->fogEnd = fogEnd;
    context->fogRgba.c.r = r;
    context->fogRgba.c.g = g;
    context->fogRgba.c.b = b;
    context->fogRgba.c.a = -1;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_800288D8);
void set_indent_mtx(s8 index, Mtx* m) {
    memcpy(&gGfxContext[index].identMtx, m, sizeof(Mtx));
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_8002891C);
void func_8002891C(s8 index) {
    GfxContext* context = &gGfxContext[index];
    context->unk_A8 = 1;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_8002894C);
void func_8002894C(s8 index) {
    gGfxContext[index].unk_A8 = 0;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028978);
void set_hires_enabled(s8 index) {
    gGfxContext[index].hiResEnabled = 1;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_800289A8);
void set_hires_disabled(s8 index) {
    gGfxContext[index].hiResEnabled = 0;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_800289D4);
u8 get_fadeout_timer(s8 index) {
    return gGfxContext[index].fadeoutTimer;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028A00);
void func_80028A00(s8 index, s8 i, s32 val) {
    GfxContext* context = &gGfxContext[index];
    context->unk_144[i] = val;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028A3C);
void func_80028A3C() {
    D_800A6CA4 = 1;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028A4C);
void func_80028A4C() {
    D_800A6CA4 = 0;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028A58);
void func_80028A58() {
    nuGfxTaskAllEndWait();
    osViSetYScale(1.0);

    switch (osTvType) {
        case OS_TV_NTSC:
        default:
            osViSetMode(&osViModeTable[OS_VI_NTSC_HAN1]);
            break;
        case OS_TV_MPAL:
            osViSetMode(&osViModeTable[OS_VI_MPAL_HAN1]);
            break;
    }

    nuGfxDisplayOff();
    bzero(NU_GFX_FRAMEBUFFER1_ADDR_HD, NU_GFX_FRAMEBUFFER2_ADDR_HD - NU_GFX_FRAMEBUFFER_ADDR_HD);
    nuGfxSetCfb(&D_800A6DD0, 2);
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON | OS_VI_DIVOT_ON | OS_VI_GAMMA_OFF | OS_VI_GAMMA_DITHER_OFF);
    nuGfxFuncSet(sRetraceFunc);
    nuGfxDisplayOn();

    HiResEnabledBool = TRUE;
    ScissorX = NU_GFX_INIT_SCREEN_WD * 2;
    ScissorY = NU_GFX_INIT_SCREEN_HT * 2;

    return;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_4", func_80028B28);
void func_80028B28() {
    nuGfxTaskAllEndWait();
    osViSetYScale(1.0);

    switch (osTvType) {
        case OS_TV_NTSC:
        default:
            osViSetMode(&osViModeTable[OS_VI_NTSC_LAN1]);
            break;
        case OS_TV_MPAL:
            osViSetMode(&osViModeTable[OS_VI_MPAL_LAN1]);
            break;
    }

    nuGfxDisplayOff();
    bzero(NU_GFX_FRAMEBUFFER1_ADDR, NU_GFX_FRAMEBUFFER2_ADDR - NU_GFX_FRAMEBUFFER_ADDR);
    nuGfxInit_no_thread();
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON | OS_VI_DIVOT_ON | OS_VI_GAMMA_OFF | OS_VI_GAMMA_DITHER_OFF);
    nuGfxFuncSet(sRetraceFunc);
    nuGfxDisplayOn();

    HiResEnabledBool = FALSE;
    ScissorX = NU_GFX_INIT_SCREEN_WD;
    ScissorY = NU_GFX_INIT_SCREEN_HT;

    return;
}
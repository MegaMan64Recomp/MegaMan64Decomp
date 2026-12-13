#include "common.h"

typedef struct {
    Mtx m;
    RGBA32 rgba;
} DebugTextBufObj;

// extern Vtx D_800A6DE0; // Not really extern
Vtx D_800A6DE0[9] = {
    {-35, 50, 35, 10, 0, 10, -1, -1, -1, -1},
    {-35, 50, -35, 10, 0, 10, 128, 128, 128, -1},
    {0, 0, 0, 10, 0, 10, 64, 64, 64, -1},
    {35, 50, 35, 10, 0, 10, -1, -1, -1, -1},
    {35, 50, -35, 10, 0, 10, 128, 128, 128, -1},
    {15, 50, 15, 10 , 0, 10, -1, -1, -1, -1},
    {15, 50, -15, 10, 0, 10, 128, 128, 128, -1},
    {15, 100, -15, 10, 0, 10, 128, 128, 128, -1},
    {15, 100, 15, 10, 0, 10, -1, -1, -1, -1},
    {-15, 100, -15, 10, 0, 10, 128, 128, 128, -1},
    {-15, 100, 15, 10, 0, 10, -1, -1, -1, -1},
    {-15, 50, -15, 10, 0, 10, 128, 128, 128, -1},
    {-15, 50, 15, 10, 0, 10, -1, -1, -1, -1}
};

Vtx D_800A6E70[4] = {
    {-15, 100, -15, 10, 0, 10, 128, 128, 128, -1},
    {-15, 100, 15, 10, 0, 10, -1, -1, -1, -1},
    {-15, 50, -15, 10, 0, 10, 128, 128, 128, -1},
    {-15, 50, 15, 10, 0, 10, -1, -1, -1, -1}
};

// Data
Gfx D_800A6EB0[] = {
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_FOG | G_SHADING_SMOOTH),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_OPA_SURF2),
    gsDPSetCombineLERP(PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0),
    gsSPVertex(&D_800A6DE0, 13, 0),
    gsSP2Triangles(0, 1, 2, 0, 3, 0, 2, 0),
    gsSP2Triangles(1, 4, 2, 0, 4, 3, 2, 0),
    gsSP2Triangles(3, 4, 1, 0, 1, 0, 3, 0),
    gsSP2Triangles(5, 6, 7, 0, 7, 8, 5, 0),
    gsSP2Triangles(9, 10, 8, 0, 8, 7, 9, 0),
    gsSP2Triangles(11, 12, 10, 0, 10, 9, 11, 0),
    gsSP2Triangles(6, 11, 9, 0, 9, 7, 6, 0),
    gsSP2Triangles(12, 5, 8, 0, 8, 10, 12, 0),
    gsSPEndDisplayList(),
};

//BSS
extern s32 D_80193C30;
extern Gfx* gDisplayListHead;

// extern Gfx D_800A6EB0;
// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_8", func_80029400);

//draws an arrow pointing up
void func_80029400(DebugTextBufObj* text) {
    Mtx* mtx;

    mtx = gfx_task_pool_alloc(sizeof(Mtx));
    if (mtx != NULL) {
        D_80193C30 = 0;
        memcpy(mtx, &text->m, sizeof(Mtx));
        gSPMatrix(gDisplayListHead++, mtx, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gDPPipeSync(gDisplayListHead++);
        gDPSetPrimColor(gDisplayListHead++, 0, 0, text->rgba.c.r, text->rgba.c.g, text->rgba.c.b, 0xFF);
        gSPDisplayList(gDisplayListHead++, &D_800A6EB0);
    }
}

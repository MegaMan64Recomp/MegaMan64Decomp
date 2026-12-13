#ifndef _COMMON_H_
#define _COMMON_H_

#include "ultra64.h"
#include "types.h"
#include "include_asm.h"
#include "ld_addrs.h"
#include "macros.h"

#define true 1
#define false 0
#define bool s32

void memcpy(void*, void*, s32); // TODO this shouldn't need to be declared here

// TODO migrate struct defs

#define FIXED(a) ((a) >> 12)

#define PACK_FILL_COLOR(r, g, b, a) (GPACK_RGBA5551(r, g, b, a) << 0x10) | GPACK_RGBA5551(r, g, b, a)

// UI
typedef union {
    struct {
        u8 r, g, b, a;
    } c;
    u32 rgba32;
} RGBA32;

typedef union {
    struct {
        u8 a, b, g, r;
    };
    u32 rgba32;
} RGBA32_LE;

typedef union {
    struct {
        u16 r : 5;
        u16 g : 5;
        u16 b : 5;
        u16 a : 1;
    };
    u16 rgba;
} Color_RGBA16;

typedef struct {
    s16 x, y;
} Vec2s;

typedef struct {
    RGBA32 rgba;
    Vec2s v;
} ColoredVert;

typedef struct {
    void* ptr;
    ColoredVert verts[4];
} UIElemQuad;

typedef union {
    struct {
        u32 prev : 24;
        u32 flag : 8;
    } bitfield;
    u32 header;
} UIStackHeader;

typedef struct {
    UIStackHeader header;
    RGBA32 rgba;
    void* data;
} UiElementGeneric;

typedef struct {
    s16 x, y;
    s16 z, pad;
} Vec3s;

typedef struct {
    s32 x;
    s32 y;
} Vec2;

#define ALIGN2(val) (((val) + 1) & ~1)
#define ALIGN8(val) (((val) + 7) & ~7)
#define ALIGN16(val) (((val) + 0xF) & ~0xF)
#define ALIGN32(val) (((val) + 0x1F) & ~0x1F)
#define ALIGN64(val) (((val) + 0x3F) & ~0x3F)
#define ALIGN256(val) (((val) + 0xFF) & ~0xFF)

#endif

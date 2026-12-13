#include "common.h"
#include "dash_actor.h"
#include "dash_libgte.h"

// Structs
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 rotation;
    s16 size;
    s16 opacity;
    s8 xOffset;
    s8 yOffset;
    s8 zOffset;
} ShadowUnkStruct;

typedef struct {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
} UnkArg_func_8003AA3C;

typedef struct {
    s32 unks[8];
} UnkStruct_D_801BC3BC;

typedef struct {
    MATRIX m;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
} BufferObj;

// externs
extern void func_8002C654(MATRIX*);
extern s32 func_80038CF8(s16, s16);
extern BufferObj* func_80084CF0(void*, MATRIX*);
extern MATRIX gViewMatrix;
extern u8 D_80210B61;
extern s32 func_8003E934(void*);
extern s32 D_801A9064;
extern ShadowUnkStruct shadowArray[64];
extern void* D_801FF364; // gCurrentActorPtr;

extern PlayerActor playerActor[2];
extern ProjectileActor playerProjectileActorArray[16];
extern Actor actorArray[18];
extern BossActor bossActorArray[4];
extern ProjectileActor enemyProjectileActorArray[32];
extern EffectActor effectActorArray[64];
extern StaticActor staticActorArray[32];
extern UnkActor unkActorArray[16];

extern void func_80084870(s8, s8, u16, MATRIX*, s32);
extern void func_8008498C(s8, s8, s8, s8, MATRIX*);
extern void func_8008128C;
extern MATRIX gViewMatrix;
extern MATRIX gModelViewMatrix;
extern VECTOR gTransMatrix;
extern u8 D_80210B62;
extern u16 D_802049AC;
extern u8 D_8021D9A2;
extern UnkStruct_D_801BC3BC D_801BC3A0;

// Forwards Declarations
void func_8003AA3C(UnkArg_func_8003AA3C*, s32);
void func_8003AB60(StaticActorSubstruct*, s32);
void func_8003AFB0(void*, s32);
void func_8003B27C(void*, s32);
void func_8003B298(void*, s32);

void func_8003A2EC(Actor*);
void func_8003A888();
void func_8003A94C();
void func_8003A9C4();
s32 func_8003B7D8();
void func_8003B994();

// Data

// Actor Functions
void (*D_800AC980[])(void*, s32) = {
    func_8003AA3C, func_8003AB60, func_8003AA3C, func_8003AB60, func_8003AFB0, func_8003B27C, func_8003B298,
};

s16 D_800AC99C[16] = { 64, 64, 64, 64, 64, 64, 64, 64, 48, 32, 16, 0, 0, 0, -8, -16 };

u8 D_800AC9BC[3][5] = { { 6, 1, 3, 3, 2 }, { 6, 1, 3, 3, 2 }, { 6, 1, 3, 3, 2 } };

u8 D_800AC9CC[15] = { 0, 8, 9, 10, 12, 13, 1, 2, 3, 4, 5, 6, 7, 11, 14 };

// End Data

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_80039FE0);
// draw_megaman
void func_80039FE0(PlayerActor* player, s32 arg1) {
    VECTOR vecUnused;
    VECTOR vec;
    s32 arrSize;
    s32 type;
    s32 iter;
    s32 i, j;
    s32 total;

    if (player->combatState == 0) {
        type = 0;
    } else if (player->drawnSpecialWeapon == 0) {
        type = 2;
    } else {
        type = 1;
    }

    gfx_pool_enqueue_callback(0, 6, &func_8008128C, 0);

    arrSize = ARRLEN(D_800AC9BC[type]);

    for (i = total = 0; i < arrSize; i++) {
        iter = D_800AC9BC[type][i];
        for (j = 0; j < iter; total++, j++) {
            MulMatrix(&gViewMatrix, &player->modelMatrixArray[D_800AC9CC[total]], &gModelViewMatrix);
            ApplyMatrix(&gViewMatrix, &player->modelSVectorArray[D_800AC9CC[total]], &vec);
            gModelViewMatrix.t[0] = gViewMatrix.t[0] + vec.vx;
            gModelViewMatrix.t[1] = gViewMatrix.t[1] + vec.vy;
            gModelViewMatrix.t[2] = gViewMatrix.t[2] + vec.vz;
            func_80084870(0, 6, D_800AC9CC[total], &gModelViewMatrix, D_80210B62);
        }
    }

    for (i = 0; i < 1; i++) {
        MulMatrix(&gViewMatrix, &player->modelMatrixArray[1], &gModelViewMatrix);
        ApplyMatrix(&gViewMatrix, &player->modelSVectorArray[1], &vec);

        gModelViewMatrix.t[0] = gViewMatrix.t[0] + vec.vx;
        gModelViewMatrix.t[1] = gViewMatrix.t[1] + vec.vy;
        gModelViewMatrix.t[2] = gViewMatrix.t[2] + vec.vz;

        func_80084870(0, 6, i + 0xF, &gModelViewMatrix, (s32)D_80210B62);
    };

    func_8008498C(0, 6, player->unk168, player->unk169, &gModelViewMatrix);
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003A248);
// process_all_actor_arrays
void func_8003A248() {
    volatile s32 pad;

    if (D_802049AC == 0) {

        if ((playerActor[0].state & playerActor[0].unk6 & 2)) {
            func_80039FE0(&playerActor[0], 0); // render_megaman
        }

        if ((playerActor[1].state & playerActor[1].unk6 & 2)) {
            func_80039FE0(&playerActor[1], 0); // render_megaman
        }

        func_8003A888(); // process_projectile_actors
        func_8003A94C(); // process_effects_actors
        func_8003A9C4(); // process_static_actors
        func_8003B7D8(); // call_process_shadows
        func_8003B994(); // process_sprites
    }
    return;
}

extern VECTOR D_801BC0A8;
extern u16 D_801D87F0;
extern s8 D_801D8D14;
extern SVECTOR D_801ADC94; // check type
extern SVECTOR D_801D886C; // check type
extern VECTOR D_80206B58;
extern SVECTOR D_8021D95C;
extern Vec2s D_80206B34;

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003A2EC);
// draw_actors
void func_8003A2EC(Actor* actor) {
    s32 cull;
    MATRIX* viewMatrix;
    u8* actorDataPtr;
    s16 command;
    u16 rgb;
    u16 alpha;
    s32 lod;
    Color_RGBA16 rgba16;
    u16 index;
    SVECTOR svec;
    VECTOR pos;
    s32 z;
    s32 i;
    s32 mtxIter;
    MATRIX* mtxArray;
    void* actorPtr;
    BossActor* bossActor;

    viewMatrix = &gViewMatrix;

    cull = func_80038CF8(actor->svecPosition.vx, actor->svecPosition.vz);
    if (cull) {
        return;
    }

    SetRotMatrix(&gViewMatrix);
    memcpy(&gTransMatrix, &D_80206B58, sizeof(VECTOR));
    memcpy(&D_8021D95C, &actor->svecPosition, sizeof(SVECTOR));
    func_80031F0C(&D_8021D95C, &D_80206B34, &D_801ADC94, &D_801D886C);
    memcpy(&svec, &D_80206B34, 4);

    z = D_801BC0A8.vz / 4;

    // rework?
    actor->unk6 &= 0x7F;
    if ((actor->state & 64) == 0 || D_801D87F0 <= z) {
        if (D_801D87F0 < z) {
            return;
        }
        if (z < 30 >> D_801D8D14) {
            return;
        }
        if (svec.vx + 0x160 >= 0x400) {
            return;
        }
        if (svec.vy + 0x88 >= 0x400) {
            return;
        }
    }

    actor->unk6 &= 0x7F;
    actorDataPtr = actor->unk88;
    // LoD?
    if (z <= 1800) {
        actorDataPtr[15] = 0;
    } else if (z <= 700) {
        actorDataPtr[15] = 1;
    } else if (D_8021D9A2 & 8 != 0) {
        actorDataPtr[15] = 2;
    }

    D_801FF364 = actorDataPtr;

    gfx_pool_enqueue_callback(0, actor->animIndex, &func_8008128C, NULL);

    for (i = 0; i < actor->segmentCount; i++) {

        if ((s8)actor->unkFB < 0) {
            continue;
        }

        mtxArray = &actor->segmentMatrixArray[i];
        // Change start of matrix array ptr based on actor type
        if (actor->id == 0x40) {
            bossActor = (BossActor*)actor;
            // mtxArray = bossActor->segmentMatrixArray[i];
            MulMatrix(&gViewMatrix, &bossActor->segmentMatrixArray[i], &gModelViewMatrix);
        } else {
            MulMatrix(&gViewMatrix, &actor->segmentMatrixArray[i], &gModelViewMatrix);
        }

        MulMatrix(&gViewMatrix, &mtxArray, &gModelViewMatrix);
        ApplyMatrix(&gViewMatrix, &actor->segmentVecArray[i], &pos);
        gModelViewMatrix.t[0] = gViewMatrix.t[0] + pos.vx;
        gModelViewMatrix.t[1] = gViewMatrix.t[1] + pos.vy;
        gModelViewMatrix.t[2] = gViewMatrix.t[2] + pos.vz;

        SetRotMatrix(&gModelViewMatrix);
        SetTransMatrix(&gModelViewMatrix);

        // Buncha BS
        if (actor->rgba16 == 0) {
            command = actor->segmentVecArray[i].pad;
            if (command & 0x7FFF != 0x7FFF) {
                if (D_801BC3A0.unks[6] != 0) {
                    alpha = command & 0x8000; // get alpha bit
                }
            }
        } else {
            if (rgb & 0x7FFF == 0x7FFF) {
                actor->segmentVecArray[i].pad = 0x7FFF;
            } else {
                alpha = rgb & 0x8000;
                if (actor->segmentVecArray[i].pad != 0x7FFF) {
                    actor->segmentVecArray[i].pad = 0;
                    rgb = 0x7FFF;
                }
            }
        }

        if (alpha == 0) {
            // actorDataPtr + 0xe = 0;
            index = actor->animIndexPrev;
        } else {
            rgba16.rgba = 0xC210;
            index = 8;
        }

        func_800817BC(0, index, i, &gModelViewMatrix, D_801FF364, rgb, -1, -1);
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003A7CC);
// process_actor_arrays
void func_8003A7CC(void) {
    BossActor* bossActor;
    Actor* actor;
    s32 arraySize;
    u32 i;

    if (D_802049AC == 0) {

        arraySize = ARRLEN(bossActorArray);
        i = arraySize;
        bossActor = &bossActorArray[arraySize];
        while (i > 0) {
            bossActor--;
            i--;
            if (bossActor->state & bossActor->unk6 & 2) {
                func_8003A2EC(bossActor);
            }
        }

        arraySize = ARRLEN(actorArray);
        i = arraySize;
        actor = &actorArray[arraySize];
        while (i > 0) {
            actor--;
            i--;
            if (actor->state & actor->unk6 & 2) {
                func_8003A2EC(actor);
            }
        }

        if (D_801BC3A0.unks[7] != 0) {
            bzero(&D_801BC3A0, 0x20);
        }
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003A888);
// process_projectile_actor_arrays
void func_8003A888(void) {
    ProjectileActor* playerProjectile;
    ProjectileActor* enemyProjectile;
    s32 funcIndex;
    u32 i;

    for (i = 0; i < ARRLEN(playerProjectileActorArray); i++) {
        playerProjectile = &playerProjectileActorArray[i];
        funcIndex = playerProjectile->funcIndex;
        if (funcIndex & playerProjectile->unkFlag & 2) {
            D_800AC980[(funcIndex & 0x1C) >> 2](&playerProjectile->unkPtr, funcIndex);
        }
    }

    for (i = 0; i < ARRLEN(enemyProjectileActorArray); i++) {
        enemyProjectile = &enemyProjectileActorArray[i];
        funcIndex = enemyProjectile->funcIndex;
        if (funcIndex & enemyProjectile->unkFlag & 2) {
            D_800AC980[(funcIndex & 0x1C) >> 2](&enemyProjectile->unkPtr, funcIndex);
        }
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003A94C);
// process_effect_actor_array
void func_8003A94C(void) {
    EffectActor* actor;
    s32 funcIndex;
    u32 i;

    for (i = 0; i < ARRLEN(effectActorArray); i++) {
        actor = &effectActorArray[i];
        funcIndex = actor->funcIndex;
        if (funcIndex & actor->unkFlag & 2) {
            D_800AC980[((funcIndex & 0x1C) >> 2)](&actor->unkPtr, funcIndex);
        }
    };
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003A9C4);
// Process Static Actor Array
void func_8003A9C4(void) {
    StaticActor* actor;
    s32 index;
    u32 i;

    for (i = 0; i < ARRLEN(staticActorArray); i++) {
        actor = &staticActorArray[i];
        index = actor->funcIndex;
        if ((index & actor->actorState & 2) != 0) {
            D_800AC980[(index & 0x1c) >> 2](&actor->substruct, index);
        }
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003AA3C);
void func_8003AA3C(UnkArg_func_8003AA3C* arg0, s32 arg1) {
    MATRIX matrix;
    SVECTOR svec;
    VECTOR vec;
    SVECTOR svec2;
    s32 var_v1;

    if (func_80038CF8(arg0->unk8, arg0->unkC) == 0) {
        func_8002C654(&matrix);
        if (arg1 & 32) {
            RotMatrixZ(arg0->unk12 * 64, &matrix);
        }
        if (D_80210B61 != 0) {
            var_v1 = arg0->unk10 << D_80210B61;
        } else {
            var_v1 = arg0->unk10;
        }
        if (var_v1 != 32) {
            vec.vx = vec.vy = vec.vz = var_v1 * 128;
            ScaleMatrix(&matrix, &vec);
        }
        if (D_80210B61 != 0) {
            svec.vx = arg0->unk8 << D_80210B61;
            svec.vy = arg0->unkA << D_80210B61;
            svec.vz = arg0->unkC << D_80210B61;
        } else {
            svec.vx = (u16)arg0->unk8;
            svec.vy = (u16)arg0->unkA;
            svec.vz = (u16)arg0->unkC;
        }
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gViewMatrix);
        func_80032068(&svec, &matrix.t, &svec2);
        func_80084CF0(arg0, &matrix);
    }
}

//  INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003AB60);

static void func_8003AB60_inline(StaticActorSubstruct* actor) {
    SetRotMatrix(&gViewMatrix);
    memcpy(&gTransMatrix, &D_80206B58, sizeof(VECTOR));
    memcpy(&D_8021D95C, &actor->position, sizeof(SVECTOR));
    func_80031F0C(&D_8021D95C, &D_80206B34, &D_801ADC94, &D_801D886C);
}

#define RGBA888_TO_RGBA555(rgba) \
    (rgba & 0xFF) >> 3 | ((rgba >> 6) & 0x3E0) | ((rgba >> 9) & 0x7C00)

typedef struct {
    s32 d;
    s32 unk4;
} ActorDistance;

extern s32 func_80081778(Actor*);
extern void func_800817BC(s8, u16, u16, MATRIX*, Actor*, s32, u8, u8);
extern s16 D_800AC99C[16]; // RGBA related
// draw_static_actors
void func_8003AB60(StaticActorSubstruct* actor, s32 arg1) {
    s32 cull;
    VECTOR vec2;
    SVECTOR svec;     // sp30
    MATRIX modelView; // sp38
    Vec2s vec;      // sp58
    u8* actorDataPtr;
    ActorDistance distance; // sp60
    s32 rgba16;
    s32 tmp;
    RGBA32 rgba32;
    u8 r, g, b;

    if ((actor->unk2C & 0xffffffU) == 0) {
        return;
    }

    cull = func_80038CF8(actor->position.vx, actor->position.vz);

    if (cull) {
        return;
    }

    // SetRotMatrix(&gViewMatrix);
    // memcpy(&gTransMatrix, &D_80206B58, sizeof(VECTOR));
    // memcpy(&D_8021D95C, &actor->position, sizeof(SVECTOR));
    // func_80031F0C(&D_8021D95C, &D_80206B34, &D_801ADC94, &D_801D886C);
    func_8003AB60_inline(actor);
    memcpy(&vec, &D_80206B34, 4);

    distance.d = D_801BC0A8.vz / 4;

    if ((arg1 & 64) == 0 || D_801D87F0 <= distance.d) {
        if (D_801D87F0 < distance.d) {
            return;
        }

        if (distance.d < 0x30 >> D_80210B61) {
            return;
        }

        if (((u16)vec.x + 0x160 & 0xFFFF) > 1024U) {
            return;
        }

        if (((u16)vec.y + 0x88 & 0xFFFF) > 1024U) {
            return;
        }
    }

    memcpy(&svec, &actor->position, sizeof(SVECTOR));
    memcpy(&modelView, &actor->matrix, sizeof(MATRIX));

    if (D_80210B61 != 0) {
        tmp = D_80210B61;
        svec.vx <<= tmp;
        svec.vy <<= tmp;
        svec.vz <<= tmp;
        
        modelView.m[0][0] <<= tmp;
        modelView.m[0][1] <<= tmp;
        modelView.m[0][2] <<= tmp;
        modelView.m[1][0] <<= tmp;
        modelView.m[1][1] <<= tmp;
        modelView.m[1][2] <<= tmp;
        modelView.m[2][0] <<= tmp;
        modelView.m[2][1] <<= tmp;
        modelView.m[2][2] <<= tmp;
    }

    //LoD
    if (distance.d > 1800) {
        tmp = 2;
    } else if (distance.d > 700) {
        if ((D_8021D9A2 & 8)) {
            tmp = 2;
        } else {
            tmp = 1;
        }
    } else {
        tmp = 0;
    }

    actorDataPtr = D_801FF364 = actor->actorModelPtr;
    actorDataPtr[15] = tmp;

    if ((actor->unk2C & 0x2000000) != 0) {
        actorDataPtr[14] = 1;
        distance.d = 8;
    } else {
        actorDataPtr[14] = 0;
        if (func_80081778(D_801FF364) != 0) {
            distance.d = 8;
        } else {
            distance.d = 6;
        }
    }

    rgba16 = 0x4210;
    if (actorDataPtr[14] != 0) {
        rgba32.rgba32 = actor->unk2C;

        // tmp = COLOR_RGB_AVG(rgba32.c.r,rgba32.c.g,rgba32.c.b);

        r = rgba32.rgba32 & 0xFF;
        g = rgba32.rgba32 >> 8 & 0xFF;
        b = rgba32.rgba32 >> 16 & 0xFF;
        tmp = (r + g + b) / 3;
        
        tmp += D_800AC99C[tmp / 16];

        if (tmp > 0xFF) {
            tmp = 0xF8;
        }

        actorDataPtr[13] = tmp;
    } else {
        if ((actor->unk2C & 0x00FFFFFF) != 0x00808080) {
            rgba16 = RGBA888_TO_RGBA555(actor->unk2C);
            actor->unk36 = rgba16;
        } else {
            if (actor->unk36 != 0) {
                rgba16 = actor->unk36;
                actor->unk36 = 0;
            }
        }
    }

    MulMatrix(&gViewMatrix, &modelView, &gModelViewMatrix);
    ApplyMatrix(&gViewMatrix, &svec, &vec2);
    gModelViewMatrix.t[0] = gViewMatrix.t[0] + vec2.vx;
    gModelViewMatrix.t[1] = gViewMatrix.t[1] + vec2.vy;
    gModelViewMatrix.t[2] = gViewMatrix.t[2] + vec2.vz;
    SetRotMatrix(&gModelViewMatrix);
    SetTransMatrix(&gModelViewMatrix);
    gfx_pool_enqueue_callback(0, (s8)distance.d, &func_8008128C, 0);
    func_800817BC(0, distance.d, actor->position.pad, &gModelViewMatrix, D_801FF364, rgba16, actor->unk34,
                  actor->unk35);
}

// draw_drop_actors (consider renaming)
INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003AFB0);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B27C);
void func_8003B27C(void* actor, s32 arg1) {
    func_8003AFB0(actor, arg1);
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B298);
void func_8003B298(void* actor, s32 arg1) {
    func_8003AFB0(actor, arg1);
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B2B4);
// push_player_shadow
void func_8003B2B4(PlayerActor* player, s32 arg1, s32 arg2, s32 arg3) {
    u32 i;
    s32 y;

    i = D_801A9064;
    if (i < 64) {
        shadowArray[i].x = player->svecPosition.vx;

        if (player->unk76 != 0) {
            y = player->svecPosition.vy;
            shadowArray[i].y = y;
        } else {
            y = func_8003E934(player);
            shadowArray[i].y = y;
        }

        shadowArray[i].z = player->svecPosition.vz;
        shadowArray[i].rotation = ((player->rotVec.vy - player->unk116) & 0xFFF) | ((arg2 >> 6) << 0xC);
        shadowArray[i].size = arg1 | (arg3 << 0xE);
        shadowArray[i].opacity = y - player->svecPosition.vy;
        shadowArray[i].xOffset = 0;
        shadowArray[i].yOffset = -3;
        shadowArray[i].zOffset = 0;

        D_801A9064++;
    }
}

// push_cutscene_shadows?
INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B3F8);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B564);
// push_actor_shadow
void func_8003B564(Actor* actor, s32 arg1, s32 arg2, s32 arg3) {
    ShadowUnkStruct* shadow;
    s32 y;
    s32 yOffset;
    u32 i;

    i = D_801A9064;
    yOffset = -3;

    if (i < 64U) {
        shadowArray[i].x = actor->svecPosition.vx;

        if (actor->unk76 != 0) {
            y = actor->svecPosition.vy;
            shadowArray[i].y = y;
        } else {
            y = func_8003E934(actor);
            if (y < actor->svecPosition.vy) {
                y = actor->svecPosition.vy;
            }
            shadowArray[i].y = y;
        }

        shadowArray[i].z = actor->svecPosition.vz;
        shadowArray[i].rotation = (actor->rotVec.vy & 0xFFF) | ((arg2 >> 6) << 0xC);
        shadowArray[i].size = arg1 | (arg3 << 0xE);
        shadowArray[i].opacity = y - actor->svecPosition.vy;
        shadowArray[i].xOffset = 0;
        shadowArray[i].yOffset = yOffset;
        shadowArray[i].zOffset = 0;

        D_801A9064++;
    }
}

extern s16 func_8003E964(SVECTOR*, s8, s8, s16);
// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B6B8);
// Likely just the vector for the actor is being passed, not the actor pointer itself
// BossActor?
void func_8003B6B8(SVECTOR* actorVec, s32 arg1, s32 arg2, s32 arg3) {
    s16 y;
    u32 i;

    i = D_801A9064;
    if (i < 64) {
        shadowArray[i].x = actorVec->vx;
        y = func_8003E964(actorVec, 0, 0, 0xFFFF);
        shadowArray[i].y = y;
        shadowArray[i].z = actorVec->vz;
        shadowArray[i].rotation = (arg3 & 0xFFF) | ((arg2 >> 6) << 0xC);
        shadowArray[i].size = arg1 | (actorVec->pad << 0xE);
        shadowArray[i].opacity = y - actorVec->vy;
        shadowArray[i].xOffset = 0;
        shadowArray[i].yOffset = -3;
        shadowArray[i].zOffset = 0;

        D_801A9064++;
    }
}

extern s32 func_800893E4();
// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B7D8);
s32 func_8003B7D8() {
    return func_800893E4(); // process_shadows
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B7F4);
extern s8 D_80203FFC;
extern s16 D_801ADC80;
void func_8003B7F4() {
    D_801A9064 = 0;
    D_80203FFC = 0;
    D_801ADC80 = 0;
}

void func_8003B810(void) {
}

void func_8003B818(void) {
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B820);
s32 func_8003B820(s32 arg0) {
    return arg0;
}

void func_8003B828(void) {
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B830);
s32 func_8003B830(s32 arg0) {
    return arg0;
}

void func_8003B838(void) {
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B840);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B85C);

// alloc_sprite
INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B878);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B8FC);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003B994);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003BA58);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003BB80);

INCLUDE_ASM("asm/nonmatchings/codeseg1/code_26", func_8003BC68);

#ifndef ACTOR_H
#define ACTOR_H

#include "ultra64.h"
#include "dash_libgte.h"

#define ACTOR_STATE_DISABLED 0
#define ACTOR_STATE_CULLED 1
#define ACTOR_STATE_PAUSE 2
#define ACTOR_STATE_NORMAL 3

#define ACTOR_TYPE_PLAYER 0
#define ACTOR_TYPE_PLAYER_PROJECTILE 0x10
#define ACTOR_TYPE_NPC 0x20
#define ACTOR_TYPE_BOSS 0x40
#define ACTOR_TYPE_ENEMY_PROJECTILE 0x60
#define ACTOR_TYPE_EFFECT 0x80
#define ACTOR_TYPE_UNK 0xC0
#define ACTOR_TYPE_STATIC 0xE0

typedef struct ActorTypeId {
    s8 type : 2;
    s8 id : 6;
} ActorTypeId;

typedef struct Actor {
    /*0x000*/ s8 state;
    /*0x001*/ u8 id;
    /*0x001*/ // ActorTypeId actorId;
    /*0x002*/ u8 unk2;
    /*0x003*/ u8 unk3_pad;
    /*0x004*/ u8 unk4;
    /*0x005*/ u8 unk5;
    /*0x006*/ u8 unk6;
    /*0x007*/ u8 unk7;
    /*0x008*/ u8 unk8;
    /*0x009*/ u8 unk9;
    /*0x00A*/ s8 bufferIndex;
    /*0x00B*/ s8 unkB;
    /*0x00C*/ s8 dialogIndex;
    /*0x00D*/ s8 unkD;
    /*0x00E*/ s8 unkE;
    /*0x00F*/ s8 unkF;
    /*0x010*/ void* unk10_dataPtr;
    /*0x014*/ SVECTOR svecPosition;
    VECTOR vecPosition;
    SVECTOR svecPositionPrev;
    VECTOR vecPositionPrev;
    s16 moveSpeed;
    s16 fallSpeed;
    s16 jumpStrafeSpeed;
    s16 unk4A;
    s32 unk4C;
    s32 unk50;
    SVECTOR rotVec;
    SVECTOR rotVecPrev;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    s16 unk74;
    s8 unk76;
    s8 unk77;
    s32 unk78;
    s32 unk7C;
    s32 distance;
    s32 unk84;
    void* unk88;
    MATRIX* unk8C;
    void* unk90;
    void* unk94;
    void* unk98;
    void* unk9C;
    void* unkA0;
    u8 animFrame;
    u8 animFrameLength;
    /*0xA6*/ u8 unkA6; // likely padding
    /*0xA7*/ u8 animComplete;
    /*0xA8*/ s32 animIndex;
    /*0xAC*/ s32 animIndexPrev;
    s32 unkB0;
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
    s32 unkC0;
    s32 unkC4;
    s32 unkC8;
    s32 unkCC;
    s32 unkD0;
    s32 unkD4;
    s32 unkD8;
    s32 unkDC;
    s32 unkE0;
    s32 unkE4;
    s32 unkE8;
    s32 unkEC;
    s32 unkF0;
    s32 unkF4;
    u8 segmentIndexStart;
    u8 segmentCount;
    u8 unkFA;
    u8 unkFB;
    s32 unkFC;
    s32 unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10C;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s32 unk12C;
    s32 unk130;
    s32 unk134;
    s32 unk138;
    s32 unk13C;
    s32 unk140;
    s32 unk144;
    s32 unk148;
    s32 unk14C;
    s32 unk150;
    s32 unk154;
    s16 xScale;
    s16 yScale;
    s16 zScale;
    u16 rgba16;
    s32 unk160;
    s32 unk164;
    s32 unk168;
    s32 unk16C;
    s32 unk170;
    s32 unk174;
    s32 unk178;
    s32 unk17C;
    SVECTOR segmentVecArray[13];
    MATRIX segmentMatrixArray[11];
    u16 talkingState;
    u16 unk34A;
    s32 unk34C;
    s32 unk350;
    s32 unk354;
    s32 unk358;
    s32 unk35C;
    s32 unk360;
    s32 unk364;
    s32 unk368;
    s32 unk36C;
    s32 unk370;
    s32 unk374;
    s32 unk378;
    s32 unk37C;
    s32 unk380;
    s32 unk384;
    s32 unk388;
    s32 unk38C;
    s32 unk390;
    s32 unk394;
    s32 unk398;
    s32 unk39C;
    s32 unk3A0;
    s32 unk3A4;
    s32 unk3A8;
    s32 unk3AC;
    s32 unk3B0;
    s32 unk3B4;
    s32 unk3B8;
    s32 unk3BC;
    s32 unk3C0;
    s32 unk3C4;
} Actor; // size = 0x3C8;

typedef struct BossActor {
    /*0x0*/ s8 state;
    /*0x1*/ u8 id;
    /*0x2*/ u16 unk2;
    /*0x4*/ u16 unk4;
    /*0x6*/ u8 unk6; // Something strange with this, possible struct
    /*0x8*/ u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    s8 bufferIndex;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s16 unk54;
    s16 unk56;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    s16 unk74;
    s8 unk76;
    s8 unk77;
    s32 unk78;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
    s32 unk88;
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    s32 unkA0;
    s32 unkA4;
    s32 unkA8;
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
    s32 unkC0;
    s32 unkC4;
    s32 unkC8;
    s32 unkCC;
    s32 unkD0;
    s32 unkD4;
    s32 unkD8;
    s32 unkDC;
    s32 unkE0;
    s32 unkE4;
    s32 unkE8;
    s32 unkEC;
    s32 unkF0;
    s32 unkF4;
    s32 unkF8;
    s32 unkFC;
    s32 unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10C;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s32 unk12C;
    s32 unk130;
    s32 unk134;
    s32 unk138;
    s32 unk13C;
    s32 unk140;
    s32 unk144;
    s32 unk148;
    s32 unk14C;
    s32 unk150;
    s32 unk154;
    s32 unk158;
    s32 unk15C;
    s32 unk160;
    s32 unk164;
    s32 unk168;
    s32 unk16C;
    s32 unk170;
    s32 unk174;
    s32 unk178;
    s32 unk17C;
    /*0x180*/ SVECTOR segmentVecArray[24];
    /*0x240*/ MATRIX segmentMatrixArray[16];
    /*0x440*/ SVECTOR unk440;
    /*0x448*/ s32 unks448[89];
    // s32 unks540[27];
} BossActor; // size=0x5AC

typedef struct PlayerActor {
    s8 state;
    u8 id;
    u8 unk2;
    u8 unk3_pad;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    s8 bufferIndex;
    s8 unkB;
    s8 dialogIndex;
    s8 unkD;
    s8 unkE;
    s8 unkF;
    void* unk10_dataPtr;
    SVECTOR svecPosition;
    VECTOR vecPosition;
    SVECTOR svecPositionPrev;
    VECTOR vecPositionPrev;
    s16 moveSpeed;
    s16 fallSpeed;
    s16 jumpStrafeSpeed;
    s16 unk4A;
    s32 unk4C;
    s32 unk50;
    SVECTOR rotVec;
    SVECTOR rotVecPrev;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    s16 unk74;
    s8 unk76;
    s8 unk77;
    s32 unk78;
    s32 unk7C;
    s32 distance;
    s32 unk84;
    void* unk88;
    MATRIX* unk8C;
    void* unk90;
    void* unk94;
    void* unk98;
    void* unk9C;
    void* unkA0;
    u8 animFrame;
    u8 animFrameLength;
    u8 unkA6; // likely padding
    u8 animComplete;
    s32 animIndex;
    s32 animIndexPrev;
    s32 unkB0;
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
    s32 unkC0;
    s32 unkC4;
    s32 unkC8;
    s32 unkCC;
    s32 unkD0;
    s32 unkD4;
    s32 unkD8;
    s32 unkDC;
    s32 unkE0;
    s32 unkE4;
    s32 unkE8;
    s32 unkEC;
    s32 unkF0;
    s32 unkF4;
    s32 unkF8;
    s32 unkFC;
    s32 unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10C;
    s32 unk110;
    s16 unk114;
    s16 unk116;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s32 unk12C;
    s32 unk130;
    s32 unk134;
    s32 unk138;
    s32 unk13C;
    s32 unk140;
    s32 unk144;
    s32 unk148;
    s32 unk14C;
    s32 unk150;
    s32 unk154;
    s16 xScale;
    s16 yScale;
    s16 zScale;
    u16 rgba16;
    s32 unk160;
    s32 unk164;
    u8 unk168;
    u8 unk169;
    u8 unk16A;
    u8 unk16B;
    s32 unk16C;
    s8 drawnSpecialWeapon;      // current active special weapon
    /* 0x170 */ s8 combatState; // Determines if the player can use their buster and special, or kick instead
    u8 equipedSpecialWeapon;    // selected special weapon to equip
    u8 unk173;
    s32 unk174;
    s32 unk178;
    s32 unk17C;
    s32 unk180;
    /* 0x184 */ Actor* targetActor; // Actor being interacted with; talking
    /* 0x188 */ s32 unk188;
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ s32 unk190;
    /* 0x194 */ s32 unk194;
    /* 0x198 */ s32 unk198;
    /* 0x19C */ s32 unk19C;
    /* 0x1A0 */ s32 unk1A0;
    /* 0x1A4 */ s32 unk1A4;
    /* 0x1A8 */ MATRIX matrix;
    /* 0x1C8 */ MATRIX modelMatrixArray[15];
    /* 0x3C8 */ SVECTOR modelSVectorArray[16];
    /* 0x448 */ s8 tempFiller10[32];
    /* 0x450 */ u16 equipedBusterParts;
    /* 0x452 */ s8 tempFiller11[257];
    /* 0x553 */ s16 energy;
    /* 0x555 */ s8 tempFiller12[166];
} PlayerActor;

typedef struct {
    s8 funcIndex;
    s8 id;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unkFlag;
    u8 unk8;
    s32 unks1[32];
    s32 unkPtr;
    s8 unk[140];
} ProjectileActor; // size = 0x118;

typedef struct {
    s8 funcIndex;
    s8 id;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unkFlag;
    u8 unk8;
    s32 unks1[3];
    s32 unkPtr;
    u8 unks2[64];
} EffectActor; // size = 0x58;

typedef struct StaticActorSubstruct {
    /* 0x14 */ u8* actorModelPtr;
    /* 0x18 */ MATRIX matrix;
    /* 0x24 */ SVECTOR position;
    /* 0x2C */ u32 unk2C;
    /* 0x30 */ s8 unk30;
    /* 0x31 */ s8 unk31;
    /* 0x32 */ s8 unk32;
    /* 0x33 */ s8 unk33;
    /* 0x34 */ s8 unk34;
    /* 0x35 */ s8 unk35;
    /* 0x36 */ u16 unk36;
    /* 0x38 */ SVECTOR rotation;
    /* 0x40 */ s32 rgba; // TODO struct type
    /* 0x44 */ s8 unk44;
    /* 0x45 */ s8 unk45;
    /* 0x46 */ s8 unk46;
    /* 0x47 */ s8 unk47;
    // /* 0x48 */ s8 unk48;
    // /* 0x49 */ s8 unk49;
    // /* 0x4A */ s8 unks4A;
    // /* 0x54 */ void* unk54;
    // /* 0x58 */ s8 unk58; // initialized?
} StaticActorSubstruct;

typedef struct StaticActor {
    /* 0x00 */ s8 funcIndex;
    /* 0x01 */ s8 id;
    /* 0x02 */ s8 actorType;
    /* 0x03 */ s8 unk3;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u8 actorState;
    /* 0x07 */ s8 unk7;
    /* 0x08 */ s8 unk8;
    /* 0x09 */ s8 unk9;
    /* 0x0A */ s8 unkA;
    /* 0x0B */ s8 unkB;
    /* 0x0C */ s8 unkC;
    /* 0x0D */ s8 unkD;
    /* 0x0E */ s8 unkE;
    /* 0x0F */ s8 unkF;
    /* 0x10 */ s32 unk10;
    /* 0x14 */struct StaticActorSubstruct substruct;

} StaticActor; // size = 0x5C;

typedef struct UnkActor {
    s8 funcIndex;
    u8 id;
    u8 unks[34];
} UnkActor; // size = 0x24;

#endif
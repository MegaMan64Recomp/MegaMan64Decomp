#include "common.h"
#include "dash_libgte.h"

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80238140_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80238170_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80238244_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80238274_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80238374_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80238390_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80238558_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80238658_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80238758_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80238988_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80238BF8_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80238DD4_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80239168_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_802392D4_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80239600_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_802397AC_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_802399C4_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_802399F0_ovl25);

// INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80239A20_ovl25);

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    u8 unk8;
} Arg_80239A20_ovl25;

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk_801BC55C;

typedef struct { /* 0xC */
    SVECTOR v;
    s16* data;
} LevelTile;

extern LevelTile D_801B5080[1710];
extern Unk_801BC55C D_801BC55C;

static inline int inline_func_80239A20(void *arg0)
{
  return arg0 != 0;
}

//gesellschaft_move_clouds
void func_80239A20_ovl25(Arg_80239A20_ovl25* arg0) {
    LevelTile* tile;
    s32 i;

    if (arg0->unk8 == 0) {
        if (D_801BC55C.unk2 == 0) {
            D_801BC55C.unk2 = -512;
            
            for(i = 1; inline_func_80239A20(D_801B5080[i].data); i++){
                D_801B5080[i].v.vz -= 512;
            }
        }
        
        arg0->unk8++;
        return;
    }

    D_801BC55C.unk2 += 64;

    for(i = 1; inline_func_80239A20(D_801B5080[i].data); i++){
        D_801BC55C.unk2 == 512 ? (D_801B5080[i].v.vz -= 960) : (D_801B5080[i].v.vz += 64);
    }

    
    if (D_801BC55C.unk2 == 512) {
        D_801BC55C.unk2 = -512;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80239B10_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80239B70_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80239BA0_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80239E18_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_80239EA0_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A0B8_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A128_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A2A8_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A2FC_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A328_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A394_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A3DC_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A42C_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A488_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A590_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A610_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A660_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A6E8_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A788_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A7BC_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A868_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A8B0_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A91C_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A980_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023A9E0_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023AA40_ovl25);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl25/code_35", func_8023AB14_ovl25);

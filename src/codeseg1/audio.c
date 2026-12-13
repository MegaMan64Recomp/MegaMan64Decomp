#include "common.h"
#include "dash_libgte.h"
#include "nusys.h"
#include "nualstl.h"
#include "dash_actor.h"

// TODO cleanup
// determine if file needs split
// cleanup data/bss defs
// create audio header file

// Forward declaration, consider removing if split
s32 func_8002B274(); // is_music_playing
s32 func_8002BF14(); // stop_music
s32 func_8002BF38();

#define AUDIO_OUTPUT_RATE 22050
#define AUDIO_HEAP_SIZE 0x25800

typedef struct AudioTask {
    s8 flag;
    s16 bank;
    union {
        Vec3s vec3s;
        Vec2 vec2;
    } v;
    s32 unkC;
    s32 unk10;
} AudioTask;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 masterVol;
    s16 dialogVol;
    s16 effectVol;
    s16 musicVol;
    s16 masterVol2;
    s16 dialogVol2;
    s16 effectVol2;
    s16 musicVol2;
} VolumeSettings;

// Data
s32 D_800A6F40[2];

// BSS

u8 D_8013A050[0x63B0]; // sAudioPtrBank2
u8 sAudioFxBank[10800];
u8 sAudioPtrBank[26640];
musHandle sEffectHandles[23]; // musHandles, FX Handles?
musHandle sMusicHandle;       // song handle
musHandle D_801622D4;         // song handle
u8 D_801622D8;                // startMusic
u16 sMusicTrackNum;           // trackNum
musHandle D_801622DC;         // returned from MusStartEffect
musHandle D_801622E0;         // returned from MusStartEffect
musHandle D_801622E4;         // returned from MusStartEffect
musHandle D_801622E8;         // returned from MusStartSong
musHandle D_801622EC;         // returned from MusStartSong
s8 D_801622F0;
s8 D_801622F1;
s16 D_801622F2;
s32 D_801622F4;
s32 D_801622F8;
s32 D_801622FC;

// BSS Common (double check)
AudioTask sAudioTasks[0x16]; // BSS
AudioTask* sAudioTasksTail;  // BSS
VolumeSettings sVolumeSettings;
s32* D_801BC094;
s32 D_801D8D28;
s32 D_801D87EC;
s32* D_801BC098;
u8 D_801D8C78;
s32* D_802056FC;
u8 D_80206B38;
PlayerActor* D_80210290;

// Externs
extern u8 D_717B70[];
extern u8 D_718B30[];
extern u8 D_879480[];

extern u8 D_717B70_ROM_START[]; // compressed sAudioFxBank, size: 0xFC0
extern u8 D_717B70_ROM_END[];
extern u8 D_718B30_ROM_START[]; // sAudioPtrBank, size: 0xD6A0
extern u8 D_718B30_ROM_END[];
extern u8 D_7261D0[];           // wavetable
extern u8 D_880D20[];           // wavetable
extern u8 D_879480_ROM_START[]; // sAudioPtrBank2 size :0x78A0
extern u8 D_879480_ROM_END[];

extern PlayerActor playerActor;

extern void decompress_to_dest(s32, s32, void*);
extern void* func_8006033C(s32, void*);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_80029F00);
void* func_80029F00(s32 arg0, void* arg1) {
    return func_8006033C(arg0, arg1);
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_80029F1C);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A02C);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A110);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A1C4);

void func_8002A1C4() {
    sAudioTasksTail = sAudioTasks;
    D_801D8C78 = 0;
    D_801D87EC = 0;

    sVolumeSettings.masterVol = 127;
    sVolumeSettings.dialogVol = 127;
    sVolumeSettings.effectVol = 64;
    sVolumeSettings.musicVol = 100;
    
    sVolumeSettings.musicVol2 = 127;
    sVolumeSettings.effectVol2 = 127;
    sVolumeSettings.dialogVol2 = 127;
    sVolumeSettings.masterVol2 = 127;

    D_80206B38 = 4;
    D_801BC098 = NULL;
    D_801BC094 = &D_800A6F40;
    D_80210290 = &playerActor;

    func_8002A7AC();

    D_801D87EC |= 1;
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A290);
void func_8002A290(s32 i) {
    D_801BC094 = &D_800A6F40[i];
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A2AC);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A2F8);
// insert_audio_task_into_heap
void func_8002A2F8(s16 bank, s32 x, s32 y) {
    if (sAudioTasksTail != &sAudioTasks[0x16]) {
        sAudioTasksTail->flag = 0;
        sAudioTasksTail->bank = bank;
        sAudioTasksTail->v.vec2.x = x;
        sAudioTasksTail->v.vec2.y = y;
        sAudioTasksTail++;
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A33C);
void func_8002A33C(s16 bank, Vec3s* v) {
    if (sAudioTasksTail != &sAudioTasks[0x16]) {
        sAudioTasksTail->flag = 1;
        sAudioTasksTail->bank = bank;
        sAudioTasksTail->v.vec3s.x = v->x;
        sAudioTasksTail->v.vec3s.y = v->y;
        sAudioTasksTail->v.vec3s.z = v->z;
        sAudioTasksTail->v.vec3s.pad = v->pad;
        sAudioTasksTail++;
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A398);
s32 func_8002A398() {
    return func_8002B274();
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A3B4);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A3F0);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A46C);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A488);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A4A4);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A4C0);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A514);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A584);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A5A8);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A5F8);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A634);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A670);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A6A0);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A6D8);

// Split?

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", init_audio);
void init_audio() {
    musConfig config;

    config.control_flag = 0;
    config.channels = NU_AU_CHANNELS;
    config.sched = 0;
    config.thread_priority = NU_AU_MGR_THREAD_PRI;
    config.heap = func_80025E1C(AUDIO_HEAP_SIZE);
    config.heap_length = AUDIO_HEAP_SIZE;

    config.ptr = NULL;
    config.wbk = NULL;
    config.default_fxbank = NULL;

    config.fifo_length = NU_AU_FIFO_LENGTH;

    config.syn_updates = NU_AU_SYN_UPDATE_MAX;
    config.syn_output_rate = AUDIO_OUTPUT_RATE;
    config.syn_rsp_cmds = NU_AU_CLIST_LEN;
    config.syn_retraceCount = 2;
    config.syn_num_dma_bufs = NU_AU_DMA_BUFFER_NUM;
    config.syn_dma_buf_size = NU_AU_DMA_BUFFER_SIZE;

    nuAuStlMgrInit(&config);
    nuAuPreNMIFuncSet(nuAuPreNMIProc);
    return;
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A7AC);
// void func_8002A7AC() {
//     s32 i;

//     func_8002B29C(); // inits some common BSS fields
//     func_8002BB34(&sVolumeSettings);

//     decompress_to_dest(D_717B70, D_717B70_ROM_END, sAudioFxBank); // virt to physical?
//     MusFxBankInitialize(&sAudioFxBank);

//     decompress_to_dest(D_718B30, D_718B30_ROM_END, sAudioPtrBank);
//     MusPtrBankInitialize(sAudioPtrBank, &D_7261D0); // wavebank
//     MusFxBankSetPtrBank(sAudioFxBank, sAudioPtrBank);

//     decompress_to_dest(D_879480, D_879480_ROM_END, &D_8013A050);
//     MusPtrBankInitialize(&D_8013A050, &D_880D20);
//     MusPtrBankSetCurrent(&D_8013A050);

//     for (i = ARRLEN(sEffectHandles); i >= 0; i--) {
//         sEffectHandles[i] = 0;
//     }

//     sMusicHandle = 0;
//     D_801622D4 = 0;
//     D_801622E4 = 0;
//     D_801622E0 = 0;
//     D_801622DC = 0;
//     D_801622E8 = 0;
//     D_801622EC = 0;
//     D_801622D8 = 0;
//     D_801622F1 = 0;
// }

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A8E0);
// process_audio_heap
void func_8002A8E0() {
    AudioTask* task;
    s32 flag;

    if (D_801622D8) {
        func_8002B138(); // play_song
    }

    for (task = sAudioTasks; task != sAudioTasksTail; task++) {
        if (task->bank < 128)
            func_8002B038(task); // play_music
        else
            func_8002A994(task); // play_effect
    }

    flag = *D_802056FC;
    sAudioTasksTail = sAudioTasks;

    if (flag == 4) {
        func_8002B3C4(); // play_dialog
    }
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002A994);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002AB8C);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002AC34);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002AD74);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002B038);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002B138);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002B1D4);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002B274);
// is_music_playing
s32 func_8002B274() {
    s32 channels = MusHandleAsk(sMusicHandle);
    return channels != 0;
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002B29C);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002B2C8);

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002B3C4);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002B9F8);

void func_8002B9F8(s32 arg0) {
    if (arg0 == 1) {
        func_8002BF38();
    }
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002BA1C);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002BB34);
void func_8002BB34(VolumeSettings* settings) {
    s16 volume;

    volume = settings->masterVol * 258 * settings->masterVol2 / 127;

    if (volume > 0) {
        MusSetMasterVolume(MUSFLAG_EFFECTS | MUSFLAG_SONGS, volume);
    } else {
        func_8002BEC4();
        func_8002BF38();
        func_8002BF14();
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002BBBC);
void func_8002BBBC(VolumeSettings* settings) {
    s16 volume;

    if (MusHandleAsk(sMusicHandle)) {
        volume = ((settings->musicVol - 14) * settings->musicVol2) / 127;
        if (volume > 0) {
            MusHandleSetVolume(sMusicHandle, volume);
        } else {
            func_8002BF14(); // stop_music
        }
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002BC54);
// set_dialog_volume
void func_8002BC54(VolumeSettings* settings) {
    musHandle* handle;
    s16 volume;

    handle = &D_801622DC;
    if (MusHandleAsk(*handle)) {
        volume = (settings->dialogVol + 33) * settings->dialogVol2 / 127;

        if (volume > 0) {
            MusHandleSetVolume(*handle, volume);
            MusHandleSetVolume(D_801622E0, volume);
            MusHandleSetVolume(D_801622E4, volume);
        } else {
            func_8002BF38();
        }
    }

    if (MusHandleAsk(D_801622E8)) {
        volume = (settings->dialogVol - 17) * settings->dialogVol2 / 127;
        if (volume > 0) {
            MusHandleSetVolume(D_801622E8, volume);
        } else {
            func_8002BF38();
        }
    }

    if (MusHandleAsk(D_801622EC)) {
        volume = (settings->dialogVol - 17) * settings->dialogVol2 / 127;
        if (volume > 0) {
            MusHandleSetVolume(D_801622EC, volume);
        } else {
            func_8002BF38();
        }
    }

    if (MusHandleAsk(D_801622D4)) {
        volume = (settings->dialogVol + 33) * settings->dialogVol2 / 127;
        if (volume > 0) {
            MusHandleSetVolume(D_801622D4, volume);
        } else {
            func_8002BF38();
        }
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002BE78);
void func_8002BE78(u8 arg0) {
    if (D_801D8C78 == 0) {
        D_801D8C78 = arg0;
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002BE98);
// stop_effect
s32 func_8002BE98(s32 i) {
    return MusHandleStop(sEffectHandles[i], 1);
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002BEC4);
// stop_effects
void func_8002BEC4() {
    s32 i;

    for (i = 15; i <= ARRLEN(sEffectHandles); i++) {
        MusHandleStop(sEffectHandles[i], 1);
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002BF14);
// stop_music
s32 func_8002BF14() {
    return MusHandleStop(sMusicHandle, 1);
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002BF38);
// stop_dialog
s32 func_8002BF38() {
    musHandle handle;

    MusHandleStop(D_801622DC, 1);
    MusHandleStop(D_801622E0, 1);
    MusHandleStop(D_801622E4, 1);

    handle = D_801622E8;
    D_801D8D28 = 0;
    *D_802056FC = NULL;

    if (MusHandleAsk(handle)) {
        MusHandleStop(D_801622E8, 1);
    }

    if (MusHandleAsk(D_801622EC)) {
        MusHandleStop(D_801622EC, 1);
    }

    if (MusHandleAsk(D_801622D4)) {
        MusHandleStop(D_801622D4, 1);
    }
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/audio", func_8002BFFC);
void nuAuPreNMIProc(NUScMsg mesg_type, u32 frameCounter) {
    switch (mesg_type) {
        case NU_SC_PRENMI_MSG:
            nuAuStlSeqPlayerStop(8);
            nuAuStlSndPlayerStop(8);
            break;
        case NU_SC_RETRACE_MSG:
            if (frameCounter == 10) {
                nuAuTaskStop = NU_AU_TASK_STOP;
                nuScRemoveClient(&nuAuClient);
            }
            break;
    }
}
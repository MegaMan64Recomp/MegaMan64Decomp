#include "common.h"

typedef struct DataMsg {
    void* romStart;
    void* romEnd;
    bool isCompressed;
    s32 size;
    void* dest;
} DataMsg;

//Data
s32 D_800A6DC0 = 0;

// BSS
OSThread sDmaThread;      // sDmaThread
OSMesgQueue sDmaMsgQueue; // sDmaMsgQueue
OSMesg sDmaMsgBuf[64];    // sDmaMsgBuf
OSMesgQueue D_800D39F8;
OSMesg D_800D3A10[1];
OSMesg D_800D3A30[1];
OSMesgQueue D_800D3A18;

u8 sDmaBuffer[0x1000]; //0x800D3F70
u8 D_800D4F70[0x1000];
u8 D_800D5F70[0xFEE];

s8 D_800D6F5E;
s8 D_800D6F5F;
s8 D_800D6F60[32];
s8 D_800D6F80[16];
s8 D_800D6F90[16];

s32 D_800D3A34;
s32 D_800D3F68;

//extern
extern s32 D_800A6DC0;

// forward declaration
void dma_mgr_thread_entry(); // dma_mgr_thread_entry

// inline function
static inline void dma_mgr_init_queues() {
    osCreateMesgQueue(&D_800D39F8, D_800D3A10, 1);
    osCreateMesgQueue(&D_800D3A18, D_800D3A30, 1);
    osCreateMesgQueue(&sDmaMsgQueue, sDmaMsgBuf, ARRLEN(sDmaMsgBuf));
}

// INCLUDE_ASM("asm/nonmatchings/codeseg1/dma", init_dma_mgr);
void dma_mgr_init() {
    D_800D3A34 = 0;
    D_800D3F68 = 0;

    dma_mgr_init_queues();
    // osCreateMesgQueue(&D_800D39F8, D_800D3A10, 1);
    // osCreateMesgQueue(&D_800D3A18, D_800D3A30, 1);
    // osCreateMesgQueue(&sDmaMsgQueue, sDmaMsgBuf, ARRLEN(sDmaMsgBuf));

    osCreateThread(&sDmaThread, 7, dma_mgr_thread_entry, NULL, &sDmaMsgQueue, 100);
    osStartThread(&sDmaThread);
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/dma", LZSS_decompress);

INCLUDE_ASM("asm/nonmatchings/codeseg1/dma", dma_mgr_thread_entry);
// void dma_mgr_thread_entry() {
//     DataMsg* msg;
//     OSMesg osMsg;
//     OSIoMesg IoMsg;

//     // TODO rename vars
//     s32 bytes;
//     s32 nBytes;

//     void* dest;
//     s32 size;
//     void* start;

//     while (1) {
//         osRecvMesg(&sDmaMsgQueue, &msg, OS_MESG_BLOCK);

//         if (msg->isCompressed == TRUE){
//             LZSS_decompress(msg, sDmaBuffer, &D_800D39F8);
//         }
//         else {
//             dest = msg->dest;
//             size = msg->size;
//             start = msg->romStart;

//             osInvalDCache(dest, size);

//             for (bytes = 0; size != 0; size - nBytes) {
//                 if (size > 0x1000) {
//                     bytes = 0x1000;
//                 } else {
//                     bytes = size;
//                 }

//                 if ((u32)start & K0BASE != 0) {
//                     osInvalDCache(dest, bytes);
//                     osPiStartDma(&IoMsg, OS_MESG_PRI_NORMAL, OS_READ, start, dest, bytes, &D_800D39F8);
//                     osRecvMesg(&D_800D39F8, &osMsg, OS_MESG_BLOCK);
//                 } else {
//                     memcpy(dest, start, bytes);
//                 }

//                 start += bytes;
//                 dest += bytes;
//             }
//         } 

//         if (msg->isCompressed < 2){
//             D_800A6DC0 -= 1;
//         }
//     }
// }

INCLUDE_ASM("asm/nonmatchings/codeseg1/dma", func_8002724C);



// INCLUDE_ASM("asm/nonmatchings/codeseg1/dma", func_80027334);
void decompress_to_dest(s32 romStart,s32 romEnd,void *dest) {
  DataMsg data;
  
  data.isCompressed = 1;
  data.romStart = romStart;
  data.romEnd = romEnd;
  data.size = ALIGN2(romEnd - romStart);
  data.dest = dest;
  LZSS_decompress(&data, &D_800D4F70, &D_800D3A18);
  return;
}

INCLUDE_ASM("asm/nonmatchings/codeseg1/dma", overlay_load);

INCLUDE_ASM("asm/nonmatchings/codeseg1/dma", func_80027490);

// INCLUDE_ASM("asm/nonmatchings/codeseg1/dma", func_8002753C);

OSThread* func_8002753C(){
    return D_800A6DC0;
}

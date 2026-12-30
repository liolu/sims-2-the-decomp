/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020DE448Ent Func020DE448Ent;
struct Func020DE448Ent {
    s32 (*fn0)(Func020DE448Ent *);
    s32 (*fn4)(Func020DE448Ent *, u8 **, u32 *);
    void (*fn8)(Func020DE448Ent *, u32);
    u8 unk_0C[0x2C - 0x0C];
    u8 *start;
    u8 *end;
    u8 unk_34[4];
    u8 *wp;
    u8 unk_3C[4];
    u32 remain;
    s32 flag;
    s32 x48;
    u8 unk_4C[0x54 - 0x4C];
    u32 thresh;
    s32 mask;
    u8 unk_5C[0x17C - 0x5C];
};

typedef struct Func020DE448Obj {
    u8 unk_00[0xC];
    s32 cur;
    u8 unk_10[0x2E8 - 0x10];
    u32 count;
    u8 unk_2EC[4];
    Func020DE448Ent *ents;
} Func020DE448Obj;

u8 *BinkSound_ConvertTo8Bit(u8 *, u8 *, u32);
void *__copy_mem(void *, const void *, u32);

/* Sends the already decoded sound of each track to the output while there is room, converting to 8 bits if needed. */
void Bink_ServiceSound(Func020DE448Obj *bink) {
    u32 i;
    u32 roomLeft;
    u8 *pcm;
    u32 byteCount;
    Func020DE448Ent *track;

    if (*(void **) ((u8 *) bink->ents + (bink->count - 1) * sizeof(Func020DE448Ent)) == 0) {
        return;
    }
    for (i = 0; i < bink->count; i++) {
        while (bink->ents[i].fn0(&bink->ents[i]) != 0 &&
               (bink->ents[i].remain > bink->ents[i].thresh || (bink->cur > bink->ents[i].x48 && bink->ents[i].remain != 0))) {
            if (bink->ents[i].fn4(&bink->ents[i], &pcm, &byteCount) == 0) {
                break;
            }
            if (bink->ents[i].flag != 0) {
                byteCount <<= 1;
            }
            if (byteCount > bink->ents[i].remain) {
                byteCount = bink->ents[i].remain;
            }
            if (bink->cur <= bink->ents[i].x48) {
                byteCount &= bink->ents[i].mask << bink->ents[i].flag;
            }
            bink->ents[i].remain -= byteCount;
            roomLeft = bink->ents[i].end - bink->ents[i].wp;
            if (roomLeft < byteCount) {
                if (roomLeft != 0) {
                    if (bink->ents[i].flag != 0) {
                        pcm = BinkSound_ConvertTo8Bit(pcm, bink->ents[i].wp, roomLeft);
                    } else {
                        __copy_mem(pcm, bink->ents[i].wp, roomLeft);
                        pcm += roomLeft;
                    }
                }
                if (bink->ents[i].flag != 0) {
                    BinkSound_ConvertTo8Bit(pcm, bink->ents[i].start, byteCount - roomLeft);
                } else {
                    __copy_mem(pcm, bink->ents[i].start, byteCount - roomLeft);
                }
                bink->ents[i].wp = bink->ents[i].start + (byteCount - roomLeft);
            } else {
                if (bink->ents[i].flag != 0) {
                    BinkSound_ConvertTo8Bit(pcm, bink->ents[i].wp, byteCount);
                } else {
                    __copy_mem(pcm, bink->ents[i].wp, byteCount);
                }
                bink->ents[i].wp += byteCount;
            }
            if (bink->ents[i].flag != 0) {
                byteCount >>= 1;
            }
            track = &bink->ents[i];
            track->fn8(track, byteCount);
        }
    }
}

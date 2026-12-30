/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FSFile {
    u8 unk_00[0x48];
} FSFile;

typedef struct Voice {
    void *data;
    u8 b4;
    u8 flags;
    u8 b6;
    u8 b7;
    u16 id;
    u8 ch;
    u8 hw : 1;
    u8 state : 6;
    u8 ext : 1;
    u32 size;
    u32 loopStart;
    u32 loopEnd;
    u32 x18;
    u8 pad[0x44 - 0x1c];
} Voice;

typedef struct SampleHdr {
    u16 id;
    u16 pad;
    u8 b4;
    u8 flags;
    u8 b6;
    u8 b7;
    u32 size;
    u32 loopStart;
    u32 loopEnd;
    u32 x18;
    u8 rest[0xc];
} SampleHdr;

typedef struct BankHdr {
    u32 x0;
    u32 x4;
    u32 tbl1;
    u32 xc;
    u32 tbl2;
    u8 rest[0x14];
} BankHdr;

typedef struct Param {
    u8 type;
    s32 a;
    s32 b;
} Param;

typedef struct Filter {
    u8 type;
    s32 a;
    s32 b;
    u8 coef[0x20];
} Filter;

typedef struct Stream {
    void *data;
    u32 pos;
    u32 size;
    u8 hist[0x20];
    u8 is16;
} Stream;

typedef struct G {
    u8 pad[0x54];
    u16 mask;
} G;

extern FSFile data_02142024;
extern G gSoundDeclick;
extern u8 data_0214299c[];
extern s32 data_021392cc;
extern s32 data_027e0004;
extern u8 data_021366ac[];

s32 FS_SeekFile(FSFile *, u32, s32);
u32 FS_ReadFile(FSFile *, void *, u32);
u8 SoundMixer_AllocVoice(void);
void *Mem_AllocRaw(u32, s32, s32);
void Mem_Free(void *);
void MIi_LockCard(void);
s32 CARDi_ReadRomID(void);
void MIi_UnlockCard(void);
void Card_ShowRemovedScreen(void);
void Sound_DecodeImaAdpcm(void *, void *, u32, u8);
void Mem_Set(void *, s32, u32);
void *Mem_Copy(void *, const void *, u32);
void SoundFilter_ComputeCoefs(Filter *);
void SoundFilter_ProcessRing(Filter *, Stream *, u32);

static inline void Check(void) {
    s32 t;
    if (data_027e0004 & 0x40000000) {
        MIi_LockCard();
        t = CARDi_ReadRomID();
        MIi_UnlockCard();
        if (t != data_021392cc) {
            Card_ShowRemovedScreen();
            for (;;) {
            }
        }
    }
}

static inline u8 FindFree(u16 mask) {
    s32 i;
    for (i = 15; i >= 0; i--) {
        if (mask & (1 << i)) {
            return i;
        }
    }
    return 0xff;
}

/* Loads sample sampleId of SoundData.rom into voice voice: takes a hardware channel or a software voice, decodes
 * ADPCM if needed and applies filter filterParams. Returns 1 on success. */
s32 SoundVoice_LoadSample(s32 sampleId, Voice *voice, s32 allowHardware, Param filterParams) {
    u32 fileOffset;
    SampleHdr hdr;
    BankHdr bank;
    volatile Param s;
    Filter filter;
    Stream stream;
    s32 useHardware;
    s32 alignMask;
    u32 allocSize;
    void *buf;
    s32 needDecode;
    u32 pcmBytes;

    FS_SeekFile(&data_02142024, 0, 0);
    FS_ReadFile(&data_02142024, &bank, 0x14);
    FS_SeekFile(&data_02142024, bank.tbl1 + sampleId * 4, 0);
    FS_ReadFile(&data_02142024, &fileOffset, 4);
    FS_SeekFile(&data_02142024, fileOffset, 0);
    FS_ReadFile(&data_02142024, &hdr, 0x24);
    voice->id        = sampleId;
    voice->state     = 0;
    voice->b4        = hdr.b4;
    voice->flags     = hdr.flags;
    voice->b6        = hdr.b6;
    voice->b7        = hdr.b7;
    voice->size      = hdr.size;
    voice->loopStart = hdr.loopStart;
    voice->loopEnd   = hdr.loopEnd;
    voice->x18       = hdr.x18;
    if (voice->b7 & 0x80) {
        voice->b7 &= ~0x80;
    } else {
        voice->b7 = 0x20;
    }
    useHardware = 1;
    if (allowHardware == 0 || gSoundDeclick.mask == 0) {
        useHardware = 0;
    } else if (voice->flags & 0x10) {
        if (voice->flags & 8) {
            alignMask = 7;
        } else if (voice->flags & 2) {
            alignMask = 1;
        } else {
            alignMask = 3;
        }
        if ((voice->loopStart & alignMask) || (voice->loopEnd & alignMask)) {
            useHardware = 0;
        }
    }
    if (useHardware == 0) {
        voice->hw = 0;
        voice->ch = SoundMixer_AllocVoice();
        if (voice->ch == 0xff) {
            return 0;
        }
    } else {
        voice->hw = 1;
        voice->ch = FindFree(gSoundDeclick.mask);
        if (voice->ch == 0xff) {
            return 0;
        }
    }
    FS_SeekFile(&data_02142024, bank.tbl2 + hdr.id * 4, 0);
    FS_ReadFile(&data_02142024, &fileOffset, 4);
    FS_SeekFile(&data_02142024, fileOffset, 0);
    if (voice->size != 0) {
        needDecode  = 0;
        voice->data = NULL;
        if (voice->flags & 8) {
            allocSize = (((voice->size + 8) & ~7) >> 1) + 4;
            if (!voice->hw || filterParams.type != 7) {
                pcmBytes = voice->size + 1;
                voice->flags &= ~8;
                needDecode = 1;
                if (voice->flags & 2) {
                    pcmBytes <<= 1;
                }
                voice->data = Mem_AllocRaw(pcmBytes, 3, 4);
                if (voice->data == NULL) {
                    return 0;
                }
            }
        } else if (voice->flags & 2) {
            allocSize = ((voice->size + 1) * 2 + 3) & ~3;
        } else {
            allocSize = (voice->size + 4) & ~3;
        }
        buf = Mem_AllocRaw(allocSize, 3, 4);
        if (buf == NULL) {
            if (voice->data != NULL) {
                Mem_Free(voice->data);
            }
            return 0;
        }
        FS_ReadFile(&data_02142024, buf, allocSize);
        Check();
        if (needDecode == 1) {
            Sound_DecodeImaAdpcm(voice->data, buf, voice->size + 1, (voice->flags & 2) != 0);
            Mem_Free(buf);
        } else {
            voice->data = buf;
        }
        s = filterParams;
        if (s.type != 7) {
            filter.type = s.type;
            filter.a    = s.a;
            filter.b    = s.b;
            stream.is16 = (voice->flags & 2) != 0;
            stream.pos  = 0;
            stream.data = voice->data;
            stream.size = voice->size;
            Mem_Set(stream.hist, 0, 0x20);
            if (filter.type < 2) {
                Mem_Copy(filter.coef, data_021366ac + filter.type * 0x20, 0x20);
            } else if (filter.type < 7) {
                SoundFilter_ComputeCoefs(&filter);
            }
            SoundFilter_ProcessRing(&filter, &stream, voice->size);
        }
    } else {
        return 0;
    }
    if (!voice->hw) {
        data_0214299c[voice->ch] = 5;
    } else {
        gSoundDeclick.mask &= ~(1 << voice->ch);
    }
    return 1;
}

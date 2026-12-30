/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 x, y;
} Pos;

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3[3];
    s8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE[32];
} Info;

typedef struct {
    u8 pad0[8];
    s32 mode;
    void *saved;
    u8 pad10[0x18];
    u8 thread[0x94];
    u8 stack[0x800];
    u8 pad8BC[4];
    void *unk8C0;
    u8 pad8C4[0x1C];
    Info info;
    u8 pad90E[0x2E];
    void *unk93C;
    u8 pad940[6];
    Pos pos;
    u8 pad94A[2];
    void *unk94C;
    u8 pad950[4];
    void *unk954;
    u8 pad958[0x54];
    u8 unk9AC[0x88];
    void *bufs[2];
    u32 unkA3C;
    u8 padA40[0xC];
    u16 unkA4C;
    u16 unkA4E;
    u8 padA50[2];
    u8 flags;
    u8 padA53[8];
    u8 unkA5B;
    u8 unkA5C;
    u8 unkA5D;
    u8 unkA5E;
    u8 unkA5F;
    u8 unkA60[3];
    u8 list[8];
    u8 count;
    u8 unkA6C;
} Obj;

typedef struct {
    u8 pad0[0xB];
    u8 unkB;
} G4f8;

typedef struct {
    u8 pad0[0x664];
    u8 unk664;
    u8 unk665;
} G848;

extern GameState *gState;
extern G848 gSoundMixer;
extern const Pos data_021250b8[];
extern G4f8 gSound;
extern u8 *gStylus;

void Music_StopAll(void);
void Sound_SetSoftwareVoiceCount(s32);
void Music_SetVolume(s32);
void CMusicGame_RestoreSession(Obj *);
void Mem_Set(void *, s32, s32);
void *Mem_NewArray(s32, s32, s32);
void *Mem_New(s32, s32, s32);
void *BitStream_Ctor(void *);
void BitStream_Alloc(void *, s32, s32);
void MusicSong_InitInstrument(void *, s32);
void PM_SetAmp(s32);
void PM_SetAmpGain(s32);
void Music_SetCallback(void *);
void CMusicGame_LoadSong(Obj *);
void OS_CreateThread(void *, void *, void *, void *, s32, s32);
void OS_WakeupThreadDirect(void *);
void CMusicGame_LoadGraphics(Obj *);
void SoundMixer_Mix(void);
void CMusicGame_OnPlayerEvent(s32, s32, s32);
void CMusicGame_MixerThread(void *);

static inline void SetPos(Pos *d, const Pos *s) {
    d->x = s->x;
    d->y = s->y;
}

/* Opens the music mixer: +8 = 0 song, 1 ringtone, 2 return from the save screen; the 8 songs offered depend on
 * bits 9 to 16 of State. */
void CMusicGame_Start(Obj *self) {
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    void *p;
    void *q;

    self->unkA5F = *(s32 *) &gState->time[4];
    self->unkA5D = gSoundMixer.unk665;
    self->unkA5E = gSoundMixer.unk664;
    Music_StopAll();
    Sound_SetSoftwareVoiceCount(0x20);
    Music_SetVolume(0x7F);
    self->count = 0;
    for (i = 0; i < 8; i++) {
        if (((u32 *) gState)[(i + 9) >> 5] & (1 << ((i + 9) & 0x1F))) {
            self->list[self->count++] = i;
        }
    }
    switch (self->mode) {
        case 2:
            self->unk8C0 = self->saved;
            CMusicGame_RestoreSession(self);
            break;
        case 0:
            self->unkA5C = self->list[0];
            SetPos(&self->pos, &data_021250b8[self->unkA5C]);
            Mem_Set(&self->info, 0, sizeof(self->info));
            self->info.unk7 = 1;
            self->info.unk6 = 0;
            self->info.unk2 = 0xFF;
            self->info.unkC = 0x7D;
            self->info.unkA = 0xD;
            self->info.unkB = 0;
            self->info.unkD = 0;
            self->unk94C    = Mem_NewArray(0x4000, 3, 4);
            self->unkA4C    = 0;
            self->unk954    = Mem_NewArray(0x8000, 3, 4);
            self->unkA4E    = 0;
            p               = Mem_New(0xC, 3, 4);
            if (p != NULL) {
                p = BitStream_Ctor(p);
            }
            self->unk93C = p;
            BitStream_Alloc(self->unk93C, 0x3E00, 3);
            for (j = 0; j < 2; j++) {
                self->bufs[j] = Mem_NewArray(0x14020, 3, 4);
                Mem_Set(self->bufs[j], 0, 0x14020);
            }
            self->unkA3C = ((u32) self->bufs[1] + 0x1F) & ~0x1F;
            MusicSong_InitInstrument(self->unk9AC, 1);
            break;
        case 1:
            self->unkA5C = 8;
            SetPos(&self->pos, &data_021250b8[self->unkA5C]);
            Mem_Set(&self->info, 0, sizeof(self->info));
            self->info.unk7 = 1;
            self->info.unk6 = 0;
            self->info.unkC = 0x7D;
            self->info.unkA = 0xD;
            self->info.unkB = 0;
            self->unk94C    = NULL;
            self->unkA4C    = 0;
            self->unk954    = Mem_NewArray(0x8000, 3, 4);
            self->unkA4E    = 0;
            q               = Mem_New(0xC, 3, 4);
            if (q != NULL) {
                q = BitStream_Ctor(q);
            }
            self->unk93C = q;
            BitStream_Alloc(self->unk93C, 0x3E00, 3);
            for (k = 0; k < 2; k++) {
                self->bufs[k] = NULL;
            }
            self->unkA3C = 0;
            break;
    }
    for (l = 0; l < 3; l++) {
        self->info.unk3[l] = 0xD;
        self->unkA60[l]    = 0xD;
    }
    PM_SetAmp(1);
    PM_SetAmpGain(1);
    gSound.unkB |= 8;
    *gStylus |= 0x40;
    Music_SetCallback(CMusicGame_OnPlayerEvent);
    CMusicGame_LoadSong(self);
    OS_CreateThread(self->thread, CMusicGame_MixerThread, self, self->stack + sizeof(self->stack), sizeof(self->stack), 8);
    OS_WakeupThreadDirect(self->thread);
    self->info.unkC = self->unkA5B;
    CMusicGame_LoadGraphics(self);
    if (self->flags & 0x20) {
        return;
    }
    if (self->unkA6C & 1) {
        self->flags &= ~8;
        self->flags |= 0x20;
        while ((self->flags & 8) == 0) {
            SoundMixer_Mix();
        }
        self->flags &= ~0x20;
        self->unkA6C &= ~1;
    }
    self->flags &= ~1;
}

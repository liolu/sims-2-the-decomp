/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 a, b, c;
} S12;

typedef struct {
    u16 x, y;
} Pt;

typedef struct {
    u8 op;
    u8 arg;
} Cmd;

typedef struct {
    u16 cnt;
    u8 b2;
    u8 b3[2];
    u8 b5;
    s8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
    u8 bc;
    u8 bd;
    u8 pe[0x20];
} Snd;

typedef struct {
    u16 held;
    u16 prev;
    u16 press;
    u16 release;
    Pt pt;
    u8 touch;
    u8 pad;
} Keys;

typedef struct {
    u8 p0[0x14];
    u8 *p14;
    u8 p18[0xa];
    u16 f22;
    u8 p24[6];
    u8 b2a;
    u8 p2b[2];
    u8 b2d;
    u8 b2e;
} G;

typedef struct {
    u8 p0[8];
    s32 kind;
    u8 pc[0x8bc - 0xc];
    s32 tick;
    s32 p8c0;
    Keys irq;
    Keys main;
    Snd cur;
    Snd saved;
    u32 *bits;
    u8 p940[0x94c - 0x940];
    Cmd *text;
    Cmd *textCur;
    Cmd *draw;
    Cmd *drawCur;
    Cmd cmds[0x20];
    G *trk;
    u8 p9a0[8];
    u8 **tbl;
    u8 p9ac[0xa40 - 0x9ac];
    u32 fa40;
    u32 fa44;
    u32 fa48;
    u16 textLen;
    u16 drawLen;
    u8 pa50[2];
    u8 flags;
    u8 pa53;
    u8 fa54;
    u8 mode;
    u8 key;
    u8 pa57[0xa6c - 0xa57];
    u8 flags2;
} Obj;

extern s32 gStylus;
extern u8 data_0212564c[];

void MusicGame_ReadInput(Obj *, Keys *);
void Mem_Set(void *, s32, s32);
void Music_CutModuleVoices(void);
void MusicSong_ApplyTrackMask(Snd *);
void SoundFilter_MakeNone(S12 *);
void Sound_SetOutputFilter(S12);
void SoundFilter_MakeParams(S12 *, s32, s32, s32, s32);
void CMusicGame_SetState(Obj *, s32, s32);
void MusicSong_RunKeyboardCommands(Cmd *, Snd *);
void MusicSong_RunMixerCommands(Cmd *, Snd *, u8 **, u8);
void CMusicGame_PollMixerControls(Obj *, s32);
void CMusicGame_PollKeyboard(Obj *);
s32 Stylus_FindRect(s32, Pt, void *, s32, u32 *);

/* Advances the mixer by one audio tick: changes pattern, applies filters, then replays the recording or reads the
 * player's commands; nonzero tick = new row. */
void CMusicGame_Tick(Obj *self, s32 tick) {
    S12 noFilter;
    S12 filter;
    u32 keyIndex;
    s32 filterType;
    s32 cutoff;

    self->flags |= 8;
    self->fa54 = self->trk->b2e - self->trk->b2a;
    self->tick = 2500 / self->trk->b2d;
    if (!(self->flags2 & 8)) {
        MusicGame_ReadInput(self, &self->irq);
    } else {
        Mem_Set(&self->irq, 0, sizeof(Keys));
    }
    if (tick != 0) {
        self->trk->f22++;
        self->cur.cnt--;
        if (self->cur.cnt == 0) {
            if ((self->flags & 0x10) && self->kind != 1) {
                self->trk->p14 = self->tbl[self->cur.bd * 2];
            } else {
                self->trk->p14 = self->tbl[4];
            }
            self->cur.cnt = *self->trk->p14 + 1;
            self->trk->p14++;
        }
    }
    if (self->flags2 & 4) {
        Music_CutModuleVoices();
        self->flags2 &= ~4;
    }
    if ((self->flags & 0x40) && tick != 0) {
        MusicSong_ApplyTrackMask(&self->cur);
        if (self->cur.ba < 13) {
            cutoff     = self->cur.ba * self->cur.ba * 0x2c + 0x200;
            filterType = 3;
        } else if (self->cur.ba > 13) {
            cutoff     = (self->cur.ba - 12) * 100;
            filterType = 4;
        } else {
            SoundFilter_MakeNone(&noFilter);
            Sound_SetOutputFilter(noFilter);
            goto done;
        }
        SoundFilter_MakeParams(&filter, filterType, 0x8000, cutoff, self->cur.bb + 1);
        Sound_SetOutputFilter(filter);
    done:
        self->flags &= ~0x40;
    }
    if ((self->mode == 1 || (self->mode == 10 && (self->flags & 0x10))) && (self->textLen != 0 || self->drawLen != 0)) {
        self->fa48 = -1;
        if (self->drawCur >= self->draw + self->drawLen) {
            CMusicGame_SetState(self, 10, 0);
        } else {
            MusicSong_RunKeyboardCommands(self->drawCur, &self->cur);
            while ((self->drawCur++)->op != 10) {
            }
        }
        if (tick == 0) {
            return;
        }
        if (self->textCur == 0) {
            return;
        }
        if (self->textCur >= self->text + self->textLen) {
            CMusicGame_SetState(self, 10, 0);
            return;
        }
        MusicSong_RunMixerCommands(self->textCur, &self->cur, self->tbl, (self->flags & 0x10) ? 1 : 0);
        while ((self->textCur++)->op != 10) {
        }
        return;
    }
    if (self->flags2 & 8) {
        self->fa40 = 0;
        self->fa44 = 0;
        self->fa48 = 0;
        return;
    }
    self->fa48 |= self->fa44;
    self->fa44 = 0;
    if (self->kind != 1) {
        CMusicGame_PollMixerControls(self, tick);
        if (tick != 0) {
            MusicSong_RunMixerCommands(self->cmds, &self->cur, self->tbl, (self->flags & 0x10) ? 1 : 0);
        }
    }
    CMusicGame_PollKeyboard(self);
    if (self->irq.touch & 1) {
        if (Stylus_FindRect(gStylus, self->irq.pt, data_0212564c, 0x27, &keyIndex) != 0) {
            self->key = keyIndex;
        } else {
            self->key = 0x27;
        }
    } else {
        self->key = 0x27;
    }
}

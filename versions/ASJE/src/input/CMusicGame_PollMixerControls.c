/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 x;
    s16 y;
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
    u8 b0;
    u8 b1;
    u8 bits;
    u8 b3;
    u8 b4;
    u8 b5;
} Drum;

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
    Drum drum;
    u8 p946[0x94c - 0x946];
    Cmd *text;
    Cmd *textCur;
    Cmd *draw;
    Cmd *drawCur;
    Cmd cmds[0x20];
    void *trk;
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
    u8 ncmds;
    u8 fa54;
    u8 mode;
    u8 key;
    u8 pa57[0xa6c - 0xa57];
    u8 flags2;
} Obj;

extern s32 gStylus;
extern u8 data_02125510[];

s32 Stylus_FindRect(s32, Pt, void *, s32, u32 *);
void MusicGame_EmitPreparedTracks(Cmd **, u32 *, Drum *);

static inline void Toggle(Obj *o, Cmd **cur, u32 *n) {
    if (o->flags & 4) {
        o->flags &= ~4;
        MusicGame_EmitPreparedTracks(cur, n, &o->drum);
    } else {
        o->flags |= 4;
        o->drum.b0   = 13;
        o->drum.b1   = 0;
        o->drum.bits = 0;
        o->drum.b3   = 4;
        o->drum.b4   = 2;
    }
}

static inline void Put(Cmd *d, Cmd *s) {
    d->op  = s->op;
    d->arg = s->arg;
}

/* Turns tracks, filter sliders, tempo, variations and the PREP button into commands, run on the next beat and
 * appended to the recording when recording. */
void CMusicGame_PollMixerControls(Obj *self, s32 tick) {
    u32 region;
    Cmd *cmdPtr;
    u32 cmdCount;
    Cmd pending[32];
    s32 level;
    s32 offset;
    s32 handled;
    u32 i;
    u32 j;
    Cmd *vol;
    Cmd *cmd;
    s32 k;
    s32 m;
    u32 bit;

    cmdCount = 0;
    cmdPtr   = pending;
    if (Stylus_FindRect(gStylus, self->irq.pt, data_02125510, 0x27, &region) == 0) {
        region = 0x27;
    }
    if (((self->irq.press & 0x21) && !(self->flags & 4)) || ((self->irq.release & 0x21) && (self->flags & 4))) {
        Toggle(self, &cmdPtr, &cmdCount);
    }
    if (self->irq.touch & 1) {
        if (region == 8 || region == 9) {
            level = self->irq.pt.y - 41;
            level = 27 - level * 28 / 56;
            if (level < 0) {
                level = 0;
            } else if (level >= 26) {
                level = 26;
            }
            if (region == 8) {
                offset = level - 13;
                if (offset < 0) {
                    offset = -offset;
                }
                if (offset <= 1) {
                    level = 13;
                }
            }
            cmdPtr->arg = level;
            if (region == 8) {
                cmdPtr->op = 7;
                cmdCount++;
                cmdPtr++;
            } else {
                cmdPtr->op = 8;
                cmdCount++;
                cmdPtr++;
            }
        } else if (region != self->key) {
            handled = 0;
            if (region < 7) {
                handled = 1;
            } else if (region == 7) {
                Toggle(self, &cmdPtr, &cmdCount);
                handled = 1;
            } else if (region < 12) {
                cmdPtr->op  = 6;
                cmdPtr->arg = region - 10;
            } else if (region < 20) {
                cmdPtr->op  = 0;
                cmdPtr->arg = region - 12;
            } else if (region < 22) {
                cmdPtr->op  = 5;
                cmdPtr->arg = region - 20;
            } else if (region < 26) {
                cmdPtr->op  = 4;
                cmdPtr->arg = region - 22;
            } else {
                handled = 1;
            }
            if (handled == 0) {
                cmdCount++;
                cmdPtr++;
            }
        }
    }
    if (self->flags & 4) {
        for (i = 0; i < cmdCount; i++) {
            if (pending[i].op == 0) {
                self->drum.bits ^= 1 << pending[i].arg;
                pending[i].op  = 12;
                pending[i].arg = 0;
            }
        }
    }
    for (j = 0; j < cmdCount; j++) {
        if (pending[j].op != 12) {
            Put(&self->cmds[self->ncmds++], &pending[j]);
        }
    }
    if (tick != 0) {
        self->cmds[self->ncmds].op  = 10;
        self->cmds[self->ncmds].arg = 0;
        self->ncmds++;
        if (self->mode == 2) {
            Cmd *lastSlider[2] = {0, 0};
            vol                = 0;
            k                  = 0;
            if (k < self->ncmds) {
                cmd = self->cmds;
                do {
                    switch (self->cmds[k].op) {
                        case 7:
                            if (self->cur.ba != self->cmds[k].arg) {
                                lastSlider[0] = cmd;
                            }
                            break;
                        case 8:
                            if (self->cur.bb != self->cmds[k].arg) {
                                lastSlider[1] = cmd;
                            }
                            break;
                        case 5:
                            vol = cmd;
                            break;
                        default:
                            Put(&self->text[self->textLen++], &self->cmds[k]);
                            break;
                    }
                    k++;
                    cmd++;
                } while (k < self->ncmds);
            }
            if (vol != 0) {
                Put(&self->text[self->textLen++], vol);
            }
            for (m = 0; m < 2; m++) {
                if (lastSlider[m] != 0) {
                    Put(&self->text[self->textLen++], lastSlider[m]);
                }
            }
            self->textCur = self->text + self->textLen;
        }
        cmdPtr      = self->cmds;
        self->ncmds = 0;
    }
    if (self->irq.touch & 1) {
        bit = region;
        if (bit != 0x27 && bit >= 7 && bit != 8 && bit != 9 && bit < 26) {
            self->fa40 |= 1 << bit;
            self->fa48 &= ~(1 << bit);
        }
    }
}

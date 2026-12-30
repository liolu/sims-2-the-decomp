/* compiler: 1.2/sp2p3 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef short s16;
typedef struct {
    s16 x;
    s16 y;
    u8 act;
    u8 pad;
} Ent;
typedef struct {
    u8 *obj;
    s16 px;
    s16 pv;
    s16 cnt;
    Ent e[16];
    s16 pad6a;
    s16 g6c;
    s16 g6e;
    s16 g70;
    s32 s74;
    s32 s78;
    s32 s7c;
    s32 s80;
    s32 s84;
    u8 pad88[0x10];
    u8 f98;
} G;
extern s32 Random_Chance(s32);
extern void Sound_PlayAt(s32, void *);
extern G *gArcadePie;

/* Pie Factory: the baker drops (level + 1) x 5 pies; a caught pie is worth 25 + 2 x level, a missed one removes
 * one of 3 trays; level 20 at most. */
void ArcadePie_UpdatePies(void) {
    u8 i;
    s32 slotOffset;
    u8 k;
    s32 pieOffset;
    u8 j;
    u8 anyPie;
    s32 zero;
    u8 *pieBase;
    G *game;
    u8 *pieRecord;
    s32 pieCenterX;
    s32 trayCount;
    if (gArcadePie->s78 > 0) {
        gArcadePie->s78 = gArcadePie->s78 - 1;
        if (gArcadePie->s78 != 0) {
            return;
        }
        i    = 0;
        zero = i;
        for (; i < 16; i++) {
            pieBase = (u8 *) gArcadePie + i * 6;
            if (pieBase[0xe] != 0) {
                pieBase[0xe] = zero;
            }
        }
        return;
    }
    if (gArcadePie->s7c > 0) {
        gArcadePie->s7c = gArcadePie->s7c - 1;
        if (gArcadePie->s7c == 0) {
            gArcadePie->cnt = (gArcadePie->s80 + 1) * 5;
            if (Random_Chance(0x32) != 0) {
                gArcadePie->pv = gArcadePie->s80 / 2 + 1;
            } else {
                gArcadePie->pv = -(gArcadePie->s80 / 2 + 1);
            }
        }
    } else {
        gArcadePie->px = gArcadePie->px + gArcadePie->pv;
        if (gArcadePie->px < 0) {
            gArcadePie->px = 0;
            gArcadePie->pv = gArcadePie->s80 / 2 + 1;
        }
        if (gArcadePie->px > 0x70) {
            gArcadePie->px = 0x70;
            gArcadePie->pv = -(gArcadePie->s80 / 2 + 1);
        }
        if (Random_Chance(0xf) != 0) {
            if (Random_Chance(0x32) != 0) {
                gArcadePie->pv = gArcadePie->s80 / 2 + 1;
            } else {
                gArcadePie->pv = -(gArcadePie->s80 / 2 + 1);
            }
        }
        if (Random_Chance((u16) (gArcadePie->s80 * 4 + 3)) != 0) {
            game = gArcadePie;
            if (game->cnt > 0) {
                for (j = 0; j < 16; j++) {
                    slotOffset = j * 6;
                    pieBase    = (u8 *) game + slotOffset;
                    if (pieBase[0xe] == 0) {
                        Sound_PlayAt(0x26, gArcadePie->obj + 0x78);
                        *(s16 *) ((u8 *) gArcadePie + slotOffset + 0xa) = gArcadePie->px;
                        *(s16 *) ((u8 *) gArcadePie + slotOffset + 0xc) = 0x10;
                        *((u8 *) gArcadePie + slotOffset + 0xe)         = 1;
                        gArcadePie->cnt                                 = gArcadePie->cnt - 1;
                        break;
                    }
                }
            }
        }
    }
    zero   = 0;
    anyPie = 0;
    for (k = 0; k < 16; k++) {
        pieOffset = k * 6;
        pieBase   = (u8 *) gArcadePie + pieOffset;
        if (pieBase[0xe] != 0) {
            anyPie                   = 1;
            *(s16 *) (pieBase + 0xc) = *(s16 *) (pieBase + 0xc) + 2;
            game                     = gArcadePie;
            pieRecord                = (u8 *) game + pieOffset;
            pieCenterX               = *(s16 *) (pieRecord + 0xa) + 8;
            if (pieCenterX >= game->g6c && pieCenterX <= game->g6c + 0x10) {
                trayCount = game->g70;
                if ((trayCount >= 1 && *(s16 *) (pieRecord + 0xc) + 10 >= 0x60 && *(s16 *) (pieRecord + 0xc) + 10 <= 0x64) ||
                    (trayCount >= 2 && *(s16 *) (pieRecord + 0xc) + 10 >= 0x68 && *(s16 *) (pieRecord + 0xc) + 10 <= 0x6c) ||
                    (trayCount >= 3 && *(s16 *) (pieRecord + 0xc) + 10 >= 0x70 && *(s16 *) (pieRecord + 0xc) + 10 <= 0x74)) {
                    Sound_PlayAt(0x24, gArcadePie->obj + 0x78);
                    *((u8 *) gArcadePie + pieOffset + 0xe) = 0;
                    if (gArcadePie->f98 == 0) {
                        gArcadePie->s74 = gArcadePie->s74 + (gArcadePie->s80 * 2 + 0x19);
                        if (gArcadePie->s74 >= gArcadePie->s84) {
                            gArcadePie->s84 = gArcadePie->s74;
                        }
                    }
                }
            }
            if (*(s16 *) ((u8 *) gArcadePie + pieOffset + 0xc) >= 0x80) {
                *((u8 *) gArcadePie + pieOffset + 0xe) = 0;
                gArcadePie->g70                        = gArcadePie->g70 - 1;
                Sound_PlayAt(0x25, gArcadePie->obj + 0x78);
                if (gArcadePie->g70 <= 0) {
                    gArcadePie->s74 = 0;
                    gArcadePie->g70 = 3;
                    gArcadePie->g6c = 0x40;
                    gArcadePie->g6e = 0;
                    gArcadePie->s78 = 0;
                    gArcadePie->pv  = 0;
                    gArcadePie->cnt = (gArcadePie->s80 + 1) * 5;
                    gArcadePie->s7c = 0xf;
                    for (i = 0; i < 16; i++) {
                        *((u8 *) gArcadePie + i * 6 + 0xe) = 0;
                    }
                    gArcadePie->s80 = 0;
                    gArcadePie->s7c = 0x1e;
                    gArcadePie->px  = 0x38;
                } else {
                    gArcadePie->s78 = 0xf;
                }
            }
        }
    }
    if (anyPie != 0) {
        return;
    }
    if (gArcadePie->cnt != 0) {
        return;
    }
    gArcadePie->s80 = gArcadePie->s80 + 1;
    if (gArcadePie->s80 >= 0x14) {
        gArcadePie->s80 = 0x14;
    }
    gArcadePie->s78 = 0;
    gArcadePie->pv  = 0;
    gArcadePie->cnt = (gArcadePie->s80 + 1) * 5;
    gArcadePie->s7c = 0xf;
    for (i = 0; i < 16; i++) {
        *((u8 *) gArcadePie + i * 6 + 0xe) = 0;
    }
}

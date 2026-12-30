/* compiler: 1.2/sp2p3 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef int s32;
extern void Mem_Set(s32, s32, s32);
extern s32 Random_GetUpTo(s32);
extern u8 *Text_FormatNumber(s32, void *);
extern void ArcadeArmada_DrawSprite8(s32, s32, void *, s32);
extern void ArcadeArmada_DrawSprite16(s32, s32, void *, s32);
extern void ArcadeArmada_UpdateEnemyShots(void);
extern void ArcadeArmada_UpdateInvaders(void);
extern void ArcadeArmada_UpdatePlayerShot(void);
extern void ArcadeArmada_StartWave(void);
extern void ModelRes_LoadTextureData(void *, s32, s32, s32, s32);
extern void Sound_PlayAt(s32, void *);
extern u8 data_021246dc[];
extern u8 data_021246ec[];
extern u8 data_0212470c[];
extern u8 data_0212471c[];
extern u8 data_02124740[];
extern u8 data_02124774[];
extern u8 data_021247b4[];
extern u16 *gPad;
extern u8 *gState;
extern u8 *gArcadeArmada;
extern s32 gArcadeArmadaImage;

/* One Space Armada frame: d-pad to move, B to fire, score capped at 100000, record kept in gState +0x467C, then
 * drawing and upload to texture 1 of the machine. */
void ArcadeArmada_Update(void) {
    s32 i;
    s32 off;
    u8 scoreX;
    u8 *scoreText;
    u8 recordX;
    u8 *recordText;
    u8 c2;
    s32 off2;
    s32 j;
    s32 off3;
    s32 k;
    u8 *q;
    u8 c;
    u16 pad;
    Mem_Set(gArcadeArmadaImage, 0, 0x1000);
    if (gArcadeArmada[0xc1] != 0) {
        if (gArcadeArmada[0xc2] == 0) {
            gArcadeArmada[0xc2] = 0x1e;
        } else {
            gArcadeArmada[0xc2] = gArcadeArmada[0xc2] - 1;
            if (gArcadeArmada[0xc2] == 0) {
                gArcadeArmada[0xc1]             = 0;
                gArcadeArmada[0xa6]             = 4;
                *(s32 *) (gArcadeArmada + 0xbc) = 0;
                ArcadeArmada_StartWave();
                gArcadeArmada[0x72] = 5;
                i                   = 0;
                off                 = i;
                for (; i < 0x10; i++) {
                    (gArcadeArmada + off)[0x76] = 4;
                    off += 3;
                }
            }
        }
    } else if (gArcadeArmada[0xd9] != 0) {
        gArcadeArmada[0xd9] = gArcadeArmada[0xd9] - 1;
        if (gArcadeArmada[0xd9] == 0) {
            ArcadeArmada_StartWave();
        }
    } else {
        q = gArcadeArmada + 0x70;
        if (q[2] == 5) {
            if (Random_GetUpTo(0x64) == 0) {
                q[2] = 4;
                q[1] = 8;
                if (Random_GetUpTo(1) == 0) {
                    q[0]                = 0;
                    gArcadeArmada[0xd8] = 2;
                } else {
                    q[0]                           = 0x70;
                    *(s8 *) (gArcadeArmada + 0xd8) = -2;
                }
            }
        }
        {
            u32 k = gPad[1];
            if (k & 0x20) {
                u8 *pp = gArcadeArmada;
                if (pp[0xc0] > 2) {
                    pp[0xc0] = pp[0xc0] - 4;
                }
            } else if (k & 0x10) {
                u8 *pp = gArcadeArmada;
                if (pp[0xc0] < 0x74) {
                    pp[0xc0] = pp[0xc0] + 4;
                }
            }
        }
        if ((gPad[3] & 2) != 0) {
            q = gArcadeArmada + 0xa4;
            if (q[2] == 4) {
                q[2] = 3;
                q[0] = gArcadeArmada[0xc0] + 3;
                q[1] = 0x70;
                Sound_PlayAt(0x2d, *(u8 **) (gArcadeArmada + 0xa8) + 0x78);
            }
        }
        ArcadeArmada_UpdateInvaders();
        ArcadeArmada_UpdatePlayerShot();
        ArcadeArmada_UpdateEnemyShots();
        if (*(u32 *) (gArcadeArmada + 0xbc) > 0x186a0) {
            *(u32 *) (gArcadeArmada + 0xbc) = 0x186a0;
        }
        if (gArcadeArmada[0xc3] == 0) {
            gArcadeArmada[0xd9] = 0x10;
        }
    }
    if (*(u32 *) (gArcadeArmada + 0xbc) > *(u32 *) (gState + 0x4000 + 0x67c)) {
        *(u32 *) (gState + 0x467c) = *(u32 *) (gArcadeArmada + 0xbc);
    }
    scoreText = Text_FormatNumber(*(s32 *) (gArcadeArmada + 0xbc) * 10, gArcadeArmada + 0xac);
    scoreX    = 2;
    for (c = *scoreText; c != 0; c = *++scoreText) {
        if ((s32) c >= 0x30 && (s32) c <= 0x39) {
            ArcadeArmada_DrawSprite8(scoreX, 2, data_02124740 + (c - 0x30) * 5, 1);
            scoreX = scoreX + 4;
        }
    }
    recordText = Text_FormatNumber(*(s32 *) (gState + 0x4000 + 0x67c) * 10, gArcadeArmada + 0xac);
    recordX    = 0x4b;
    for (c2 = *recordText; c2 != 0; c2 = *++recordText) {
        if ((s32) c2 >= 0x30 && (s32) c2 <= 0x39) {
            ArcadeArmada_DrawSprite8(recordX, 2, data_02124740 + (c2 - 0x30) * 5, 1);
            recordX = recordX + 4;
        }
    }
    if (gArcadeArmada[0xc1] != 0) {
        ArcadeArmada_DrawSprite16(gArcadeArmada[0xc0], 0x70, data_021246ec, 1);
    } else {
        ArcadeArmada_DrawSprite16(gArcadeArmada[0xc0], 0x70, data_0212471c, 2);
    }
    if (gArcadeArmada[0xa6] != 4) {
        q = gArcadeArmada + 0xa4;
        if (q[2] == 2) {
            ArcadeArmada_DrawSprite16((u8) (q[0] - 1), q[1], data_02124774 + (q[1] & 3) * 16, 1);
        } else {
            ArcadeArmada_DrawSprite16(q[0], q[1], data_0212470c, 1);
        }
    }
    j    = 0;
    off2 = j;
    for (; j < 0x1d; j++) {
        u8 *e = gArcadeArmada + off2;
        c     = e[2];
        if (c != 5) {
            if (c == 6) {
                ArcadeArmada_DrawSprite16(e[0], e[1], data_021246ec, 1);
            } else {
                ArcadeArmada_DrawSprite16(e[0], e[1], data_021247b4 + c * 0x30 + (gArcadeArmada + c)[0xc9] * 16,
                                          data_021246dc[c]);
            }
        }
        off2 += 4;
    }
    k    = 0;
    off3 = k;
    for (; k < 0x10; k++) {
        u8 *e = gArcadeArmada + 0x74 + off3;
        if (e[2] != 4) {
            if (e[2] == 2) {
                ArcadeArmada_DrawSprite16((u8) (e[0] - 1), e[1], data_02124774 + (e[1] & 3) * 16, 1);
            } else {
                ArcadeArmada_DrawSprite16(e[0], e[1], data_0212470c, 1);
            }
        }
        off3 += 3;
    }
    ModelRes_LoadTextureData(*(u8 **) (gArcadeArmada + 0xa8) + 0x1a4, 1, gArcadeArmadaImage, 0x1000, 0);
}

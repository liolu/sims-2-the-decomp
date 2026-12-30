/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_0206d0b8 from https://github.com/chasmlol/nintendogs-decomp src/arm9/func_0206d0b8.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
extern u32 gRtcWork[];
extern s32 RtcBCD2HEX(u32 a);
extern s32 RTCi_WriteRawStatus2Async(void);
typedef struct {
    u32 : 8;
    u32 f : 5;
} TA8_5;
typedef struct {
    u32 : 16;
    u32 f : 6;
} TA16_6;
typedef struct {
    u32 : 24;
    u32 f : 3;
} TA24_3;
typedef struct {
    u32 f : 6;
} TC0_6;
typedef struct {
    u32 : 8;
    u32 f : 7;
} TC8_7;
typedef struct {
    u32 : 16;
    u32 f : 7;
} TC16_7;
typedef struct {
    u32 f : 3;
} TC0_3;
typedef struct {
    u32 : 8;
    u32 f : 6;
} TC8_6;
typedef struct {
    u32 : 7;
    u32 f : 1;
} TC7_1;
typedef struct {
    u32 : 15;
    u32 f : 1;
} TC15_1;
typedef struct {
    u32 : 23;
    u32 f : 1;
} TC23_1;
typedef struct {
    u16 f : 4;
} TB0_4;
typedef struct {
    u16 : 6;
    u16 f : 1;
} TB6_1;

/* Library function: PXI callback of the real time clock. */
void RtcCommonCallback(u32 tag, u32 data, s32 err) {
    u32 *q;
    u32 uVar8;
    u32 t;
    u32 lo;
    void (*pcVar5)(u32, u32);
    void (*fp)(void);

    if (err != 0) {
        t = gRtcWork[6];
        if (t != 0) {
            gRtcWork[6] = 0;
        }
        if (gRtcWork[0] != 0) {
            gRtcWork[0] = 0;
        }
        pcVar5 = (void (*)(u32, u32)) gRtcWork[1];
        if (pcVar5 == ((void *) 0)) {
            return;
        }
        t           = gRtcWork[4];
        gRtcWork[1] = 0;
        pcVar5(6, t);
        return;
    }
    lo = data & 0xff;
    if ((u8) ((data & 0x7f00) >> 8) == 0x30) {
        fp = (void (*)(void)) gRtcWork[7];
        if (fp == ((void *) 0)) {
            return;
        }
        fp();
        return;
    }
    if (lo == 0) {
        uVar8 = 0;
        switch (gRtcWork[5]) {
            case 0:
                q    = (u32 *) gRtcWork[2];
                q[0] = RtcBCD2HEX((*(u8 *) 0x027ffde8));
                q[1] = RtcBCD2HEX((((TA8_5 *) 0x027ffde8)->f));
                q[2] = RtcBCD2HEX((((TA16_6 *) 0x027ffde8)->f));
                q[3] = (((TA24_3 *) 0x027ffde8)->f);
                break;
            case 1:
                q    = (u32 *) gRtcWork[2];
                q[0] = RtcBCD2HEX((((TC0_6 *) 0x027ffdec)->f));
                q[1] = RtcBCD2HEX((((TC8_7 *) 0x027ffdec)->f));
                q[2] = RtcBCD2HEX((((TC16_7 *) 0x027ffdec)->f));
                break;
            case 2:
                q    = (u32 *) gRtcWork[2];
                q[0] = RtcBCD2HEX((*(u32 *) 0x027ffde8) & 0xff);
                q[1] = RtcBCD2HEX((((TA8_5 *) 0x027ffde8)->f));
                q[2] = RtcBCD2HEX((((TA16_6 *) 0x027ffde8)->f));
                q[3] = (((TA24_3 *) 0x027ffde8)->f);
                q    = (u32 *) gRtcWork[3];
                q[0] = RtcBCD2HEX((((TC0_6 *) 0x027ffdec)->f));
                q[1] = RtcBCD2HEX((((TC8_7 *) 0x027ffdec)->f));
                q[2] = RtcBCD2HEX((((TC16_7 *) 0x027ffdec)->f));
                break;
            case 3:
            case 4:
            case 5:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                break;
            case 6:
                q = (u32 *) gRtcWork[2];
                switch ((((TB0_4 *) 0x027ffdea)->f)) {
                    case 4:
                        *q = 1;
                        break;
                    default:
                        *q = uVar8;
                        break;
                }
                break;
            case 7:
                q = (u32 *) gRtcWork[2];
                if ((((TB6_1 *) 0x027ffdea)->f)) {
                    *q = 1;
                } else {
                    *q = uVar8;
                }
                break;
            case 8:
                q    = (u32 *) gRtcWork[2];
                q[0] = (((TC0_3 *) 0x027ffdec)->f);
                q[1] = RtcBCD2HEX((((TC8_6 *) 0x027ffdec)->f));
                q[2] = RtcBCD2HEX((((TC16_7 *) 0x027ffdec)->f));
                q[3] = uVar8;
                if ((((TC7_1 *) 0x027ffdec)->f)) {
                    t    = q[3];
                    q[3] = t + 1;
                }
                if ((((TC15_1 *) 0x027ffdec)->f)) {
                    t    = q[3];
                    q[3] = t + 2;
                }
                if ((((TC23_1 *) 0x027ffdec)->f)) {
                    t    = q[3];
                    q[3] = t + 4;
                }
                break;
            case 9:
                t = gRtcWork[6];
                if (t == 0) {
                    if (*(u32 *) gRtcWork[2] == 1) {
                        if ((((TB0_4 *) 0x027ffdea)->f) != 4) {
                            gRtcWork[6]           = t + 1;
                            (*(u16 *) 0x027ffdea) = ((*(u16 *) 0x027ffdea) & ~15) | 4;
                            if (RTCi_WriteRawStatus2Async() == 0) {
                                gRtcWork[6] = uVar8;
                                uVar8       = 3;
                            }
                        }
                    } else if ((((TB0_4 *) 0x027ffdea)->f) != 0) {
                        gRtcWork[6]           = t + 1;
                        (*(u16 *) 0x027ffdea) = (*(u16 *) 0x027ffdea) & ~15;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            gRtcWork[6] = uVar8;
                            uVar8       = 3;
                        }
                    }
                } else {
                    gRtcWork[6] = uVar8;
                }
                break;
            case 10:
                t = gRtcWork[6];
                if (t == 0) {
                    if (*(u32 *) gRtcWork[2] == 1) {
                        if ((((TB6_1 *) 0x027ffdea)->f) == 0) {
                            gRtcWork[6]           = t + 1;
                            (*(u16 *) 0x027ffdea) = (*(u16 *) 0x027ffdea) | 0x40;
                            if (RTCi_WriteRawStatus2Async() == 0) {
                                gRtcWork[6] = uVar8;
                                uVar8       = 3;
                            }
                        }
                    } else if ((((TB6_1 *) 0x027ffdea)->f) != 0) {
                        gRtcWork[6]           = t + 1;
                        (*(u16 *) 0x027ffdea) = (*(u16 *) 0x027ffdea) & ~0x40;
                        if (RTCi_WriteRawStatus2Async() == 0) {
                            gRtcWork[6] = uVar8;
                            uVar8       = 3;
                        }
                    }
                } else {
                    gRtcWork[6] = uVar8;
                }
                break;
            default:
                gRtcWork[6] = 0;
                uVar8       = 4;
                break;
        }
    } else {
        gRtcWork[6] = 0;
        switch (lo) {
            case 1:
                uVar8 = 4;
                break;
            case 2:
                uVar8 = 5;
                break;
            case 3:
                uVar8 = 1;
                break;
            case 4:
            default:
                uVar8 = 6;
                break;
        }
    }
    if (gRtcWork[6] != 0) {
        return;
    }
    t = gRtcWork[0];
    if (t != 0) {
        gRtcWork[0] = 0;
    }
    pcVar5 = (void (*)(u32, u32)) gRtcWork[1];
    if (pcVar5 == ((void *) 0)) {
        return;
    }
    t           = gRtcWork[4];
    gRtcWork[1] = 0;
    pcVar5(uVar8, t);
}

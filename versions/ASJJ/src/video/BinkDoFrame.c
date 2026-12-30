/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct E {
    u8 p0[0x28];
    u32 f28;
    u8 *f2c;
    u32 f30;
    u8 *f34;
    u32 f38;
    s32 f3c;
    s32 f40;
    u8 p1[0x17c - 0x44];
} E;
typedef struct C {
    u8 p0[0xc];
    s32 fc;
    s32 f10;
    u8 p14[0x8];
    s32 f1c;
    s32 f20;
    s32 f24;
    u8 p28[0x8c];
    s32 fb4;
    s32 fb8;
    s32 fbc;
    s32 fc0;
    s32 fc4;
    u8 pc8[0x8];
    s32 fd0;
    u32 fd4;
    u8 pd8[0xc];
    u8 *fe4;
    s32 fe8;
    s32 *fec;
    u8 pf0[0x10];
    void (*f100)(void *);
    u8 p104[0xc];
    s32 f110;
    s32 f114;
    u8 p118[0x4];
    s32 f11c;
    u8 p120[0x4];
    s32 f124;
    s32 f128;
    s32 f12c;
    u8 p130[0x8];
    union {
        u32 u;
        s32 s;
    } f138;
    u32 f13c;
    u8 p140[0x104];
    s32 *f244;
    u8 p248[0x10];
    s32 f258;
    s32 f25c;
    s32 f260;
    s32 f264;
    s32 f268;
    u8 p26c[0x8];
    s32 f274;
    u8 p278[0x10];
    s32 f288;
    s32 f28c;
    u8 p290[0x4];
    s32 f294;
    s32 f298;
    s32 f29c;
    u8 p2a0[0x4];
    s32 f2a4;
    s32 f2a8;
    s32 f2ac;
    s32 f2b0;
    s32 *f2b4;
    s32 *f2b8;
    s32 *f2bc;
    s32 *f2c0;
    s32 *f2c4;
    s32 *f2c8;
    s32 *f2cc;
    u8 p2d0[0x4];
    s32 f2d4;
    u8 p2d8[0x4];
    s32 f2dc;
    s32 f2e0;
    u8 p2e4[0x4];
    s32 f2e8;
    u8 p2ec[0x4];
    E *f2f0;
    s32 f2f4;
    s32 f2f8;
    u8 p2fc[0x2c];
    s32 f328;
    u8 p32c[0x4];
    s32 f330;
} C;

void Bink_SetTracksOnOff(C *, s32);
s32 RADTimerRead(void);
s32 mult64anddiv(s32, s32, s32);
void Bink_StartSyncTimer(C *);
void Bink_ServiceSound(C *);
void BinkAudio_DecodeBlock(s32, s32 *, u32 *, u8 *, u8 **);
s32 BinkVideo_DecodeFrame(s32, s32, s32, u8 *, s32, u8 *, s32, s32);
void memset(s32, s32, s32);
void __copy_mem(u8 *, u8 *, u32);

/* Decodes the current frame of a Bink video: decompresses the track sound then the picture, and keeps the timing
 * statistics. Returns 1 if the frame is skipped. */
s32 BinkDoFrame(C *bink) {
    s32 trackNo;
    u8 *data;
    u32 bytesLeft;
    s32 r4;
    u32 chunkSize;
    s32 i;
    s32 t0;
    u8 *cur;
    u8 *pcm;
    u32 pcmSize;
    u32 avail;
    u32 d;
    u32 lim;
    E *track;
    s32 off;
    s32 zero;
    s32 neg;
    s32 ix;

    if (bink == 0) {
        return 0;
    }
    if (bink->f2d4 == bink->fc) {
        return 0;
    }
    if (bink->f2dc != 0) {
        bink->f2dc = 0;
        if (bink->f288 != 0) {
            Bink_SetTracksOnOff(bink, 0);
            Bink_SetTracksOnOff(bink, 1);
        }
        bink->f268 = 0;
        bink->f330 = 0;
        bink->f328 = 0;
    }
    bink->f2f8 = 0;
    bink->f11c = 1;
    bink->f260 = RADTimerRead();
    r4         = bink->f2b0;
    bink->f2b0 = r4 - 1;
    if (bink->f2b0 < 0) {
        bink->f2b0 = bink->f2ac - 1;
    }
    bink->f2b4[bink->f2b0] = bink->f260;
    bink->f2bc[bink->f2b0] = bink->f294;
    bink->f2b8[bink->f2b0] = bink->f298;
    bink->f2c0[bink->f2b0] = bink->f29c;
    bink->f2c4[bink->f2b0] = bink->f124;
    bink->f2c8[bink->f2b0] = bink->f128;
    bink->f2cc[bink->f2b0] = bink->f12c;
    if (bink->f25c == 0) {
        bink->f2b4[r4] = bink->f260 - mult64anddiv(1000, bink->f2a8, bink->f2a4);
        bink->f25c     = bink->f260;
        bink->f12c     = 0;
        bink->f128     = 0;
    } else if (bink->f2e8 != 0) {
        Bink_ServiceSound(bink);
    }
    bink->f274 = bink->f260;
    data       = bink->fe4;
    if (bink->f110 != 0) {
        bink->f1c = 1;
    }
    if (bink->f1c != 0) {
        return 1;
    }
    trackNo = 0;
    zero    = 0;
    neg     = -1;
    if (bink->fd0 > 0) {
        do {
            chunkSize = *(s32 *) data;
            data += 4;
            i = zero;
            if (bink->f2e8 > 0) {
                do {
                    if (trackNo == bink->f244[i]) {
                        goto found;
                    }
                    i++;
                } while (i < bink->f2e8);
            }
            i = neg;
        found:
            if (i != -1 && chunkSize != 0) {
                cur       = data;
                bytesLeft = *(u32 *) data;
                cur       = data + 4;
                if (bytesLeft != 0) {
                    off = i * 0x17c;
                    do {
                        track = (E *) (off + (u32) bink->f2f0);
                        avail = track->f28 - track->f40;
                        BinkAudio_DecodeBlock(track->f3c, (s32 *) &pcm, &pcmSize, cur, &cur);
                        if (pcmSize > bytesLeft) {
                            pcmSize = bytesLeft;
                        }
                        bytesLeft -= pcmSize;
                        if (pcmSize > avail) {
                            d     = pcmSize - avail;
                            track = (E *) (off + (u32) bink->f2f0);
                            track->f38 += d;
                            track = (E *) ((u32) bink->f2f0 + off);
                            track->f40 -= d;
                            track = (E *) (off + (u32) bink->f2f0);
                            if (track->f38 > track->f30) {
                                track->f38 = track->f38 - track->f28;
                            }
                        }
                        track = (E *) ((u32) bink->f2f0 + off);
                        track->f40 += pcmSize;
                        track = (E *) (off + (u32) bink->f2f0);
                        t0    = (s32) track->f34;
                        avail = track->f30 - t0;
                        if (avail < pcmSize) {
                            if (avail != 0) {
                                __copy_mem(track->f34, pcm, avail);
                                pcmSize -= avail;
                                pcm += avail;
                            }
                            __copy_mem((u8 *) ((E *) (off + (u32) bink->f2f0))->f2c, pcm, pcmSize);
                            track      = (E *) (off + (u32) bink->f2f0);
                            track->f34 = track->f2c + pcmSize;
                        } else {
                            __copy_mem(track->f34, pcm, pcmSize);
                            track      = (E *) (off + (u32) bink->f2f0);
                            track->f34 = track->f34 + pcmSize;
                        }
                    } while (bytesLeft != 0);
                }
            }
            trackNo++;
            data = data + chunkSize;
        } while (trackNo < bink->fd0);
    }
    r4 = RADTimerRead();
    if (bink->f28c != 0 && bink->fb8 != 0) {
        if (bink->f2f4 == 0) {
            memset(bink->fbc, 0, bink->fc4);
        }
        if (bink->fe8 == 0 && bink->f114 == 0) {
            lim = bink->fd4;
            if (lim >= bink->f138.u) {
                lim = bink->f138.s;
            }
            if (bink->f13c < (lim * 3) >> 2) {
                bink->f100((u8 *) bink + 0xf0);
            }
        }
        ix         = bink->fc - 1;
        bink->f2e0 = BinkVideo_DecodeFrame(bink->fb8, bink->fbc, bink->fc0, data, bink->fec[ix] & 1, (u8 *) bink + 0x300,
                                           bink->f20, bink->f24);
    }
    if (bink->f2e8 != 0) {
        Bink_ServiceSound(bink);
    }
    bink->fb4  = -1;
    bink->f258 = bink->f258 + 1;
    Bink_StartSyncTimer(bink);
    t0         = RADTimerRead();
    bink->f264 = t0;
    bink->f298 = bink->f298 + (r4 - bink->f260);
    bink->f294 = bink->f294 + (t0 - r4);
    bink->f2d4 = bink->fc;
    bink->f10  = bink->fc;
    bink->f11c = 0;
    return 0;
}

/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020dbdb8Sub {
    u8 unk_00[0x40];
    // volatile: stream fill position, shared with the reader side (BinkFile_ReadHeader)
    volatile u32 unk_40;
    // volatile: stream read position, reread after every compare
    volatile u32 unk_44;
    // volatile: ring read pointer, moved by the producer BinkFile_Idle
    volatile u32 unk_48;
    // volatile: free ring space, raised here while the producer runs
    volatile u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    u32 unk_58;
} Func020dbdb8Sub;

typedef struct Func020dbdb8Obj {
    u8 unk_00[0x20];
    // volatile: end-of-stream flag, polled by the consumer
    volatile s32 unk_20;
    s32 unk_24;
    u32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    // volatile: ring size, reread for the clamp
    volatile u32 unk_40;
    u32 unk_44;
    // volatile: refill threshold, reread right after the store
    volatile u32 unk_48;
    // volatile: buffered byte count, filled by the producer BinkFile_Idle
    volatile u32 unk_4C;
    s32 unk_50;
    Func020dbdb8Sub unk_54;
    // volatile: user file handle, reread on every use (see BinkFile_Idle)
    void *volatile unk_B0;
    // volatile: file base offset, set by BinkFile_Open
    volatile s32 unk_B4;
    // volatile: stream length, set by BinkFile_SetInfo from another context
    volatile u32 unk_B8;
    s32 unk_BC;
} Func020dbdb8Obj;

u32 RADTimerRead(void);
void *__copy_mem(void *, const void *, u32);
void FS_SeekFile(void *, s32, s32);
u32 FS_ReadFile(void *, void *, u32);
void BinkFile_SimulateSpeed(Func020dbdb8Obj *, u32, u32);

/* Reads a compressed frame (position pos, destination dst, size size): serves the read-ahead buffer first then
 * reads the cartridge. Returns the bytes read. */
u32 BinkFile_ReadFrame(Func020dbdb8Obj *io, s32 unused, u32 pos, u8 *dst, u32 size) {
    u32 total;
    u32 t0;
    u32 t1;
    u32 t2;
    u32 delta;
    u32 fromRing;
    u32 toWrap;
    u32 bytesRead;
    Func020dbdb8Sub *s;

    total = 0;
    if (io->unk_20 != 0) {
        return total;
    }
    t0 = RADTimerRead();
    if (pos != (u32) -1 && io->unk_54.unk_44 != pos) {
        if (pos > io->unk_54.unk_44 && pos <= io->unk_54.unk_40) {
            delta             = pos - io->unk_54.unk_44;
            io->unk_54.unk_44 = pos;
            s                 = (Func020dbdb8Sub *) (void *) &io->unk_54;
            s->unk_4C += delta;
            io->unk_4C -= delta;
            s->unk_48 += delta;
            if (io->unk_54.unk_48 > io->unk_54.unk_54) {
                s->unk_48 -= io->unk_40;
            }
        } else {
            FS_SeekFile(io->unk_B0 != 0 ? io->unk_B0 : &io->unk_54, pos + io->unk_B4, 0);
            io->unk_54.unk_40 = pos;
            io->unk_54.unk_44 = pos;
            io->unk_54.unk_4C = io->unk_40;
            io->unk_4C        = 0;
            io->unk_54.unk_48 = io->unk_54.unk_50;
            io->unk_54.unk_58 = io->unk_54.unk_50;
        }
    }
    fromRing = io->unk_4C;
    if (fromRing != 0) {
        if (fromRing > size) {
            fromRing = size;
        }
        s = (Func020dbdb8Sub *) (void *) &io->unk_54;
        s->unk_44 += fromRing;
        toWrap = io->unk_54.unk_54 - io->unk_54.unk_48;
        size -= fromRing;
        total += fromRing;
        if (toWrap <= fromRing) {
            __copy_mem(dst, (void *) io->unk_54.unk_48, toWrap);
            io->unk_54.unk_48 = io->unk_54.unk_50;
            dst += toWrap;
            io->unk_4C -= toWrap;
            s = (Func020dbdb8Sub *) (void *) &io->unk_54;
            s->unk_4C += toWrap;
            fromRing -= toWrap;
            if (fromRing == 0) {
                goto done;
            }
        }
        __copy_mem(dst, (void *) io->unk_54.unk_48, fromRing);
        s = (Func020dbdb8Sub *) (void *) &io->unk_54;
        s->unk_48 += fromRing;
        dst += fromRing;
        io->unk_4C -= fromRing;
        s->unk_4C += fromRing;
    }
done:
    if (size != 0) {
        t1        = RADTimerRead();
        bytesRead = FS_ReadFile(io->unk_B0 != 0 ? io->unk_B0 : &io->unk_54, dst, size);
        if (bytesRead < size) {
            io->unk_20 = 1;
        }
        s = (Func020dbdb8Sub *) (void *) &io->unk_54;
        total += bytesRead;
        s->unk_40 += bytesRead;
        s->unk_44 += bytesRead;
        io->unk_28 += bytesRead;
        if (io->unk_BC != 0) {
            BinkFile_SimulateSpeed(io, bytesRead, t1);
        }
        t2 = RADTimerRead();
        io->unk_30 += t2 - t1;
        io->unk_34 += t2 - t0;
    } else {
        io->unk_34 += RADTimerRead() - t0;
    }
    delta = io->unk_B8 - io->unk_54.unk_44;
    if (delta >= io->unk_40) {
        delta = io->unk_40;
    }
    io->unk_48 = delta;
    if (io->unk_4C + 0x1000 > io->unk_48) {
        io->unk_48 = io->unk_4C;
    }
    return total;
}

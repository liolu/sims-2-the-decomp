/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FSFile {
    u8 unk_00[0xC];
    u32 stat;
    u8 unk_10[0x35];
    u8 busy;
} FSFile;

typedef struct Hdr {
    u32 start;
    u32 end;
} Hdr;

void Card_ShowRemovedScreen(void);
void File_DecompressResource(u32 *, u32 *);
u32 *RomBin_AcquireCacheEntry(s32, u16, s32);
void RomBin_AddCacheEntry(s32, u16, s32, s32, u32 *);
void RomBin_TreeFind(s32 *, s32, u16 *);
s32 RomBin_TreeGetEnd(s32);
void Mem_Free(u32 *);
u32 *Mem_AllocRaw(u32, s32, s32);
void DC_FlushRange(u32 *, u32);
void MIi_UnlockCard(void);
void MIi_LockCard(void);
s32 FS_SeekFile(FSFile *, u32, s32);
u32 FS_ReadFile(FSFile *, void *, u32);
void FS_WaitAsync(FSFile *);
s32 CARDi_ReadRomID(void);
extern s32 data_021392cc;
extern s32 gRomBinCache;
extern u32 data_02139788;
extern Hdr data_0213978c;
extern s32 data_027e0004;
extern FSFile data_027e007c;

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

/* Loads rom.bin fileId fileId: locked locks, unpack decompresses, *data receives the data; returns 0 on failure, 1
 * if read, 2 if already cached. */
u8 RomBin_LoadEntry(u16 fileId, s32 locked, s32 unpack, u32 **data) {
    s32 map;
    s32 it;
    s32 cur;
    u16 key;
    u32 *unpacked;
    u32 start;
    u32 size;
    u32 bytesRead;
    s32 found;
    u8 open;
    u8 result;

    map    = gRomBinCache;
    key    = fileId;
    result = 0;
    RomBin_TreeFind(&it, map, &key);
    cur = it;
    if (cur == RomBin_TreeGetEnd(map + 4)) {
        unpacked = NULL;
        if (data_027e007c.busy == 1) {
            if (data_027e007c.stat & 1) {
                open = 1;
            } else {
                open = 0;
            }
            if (open != 0) {
                FS_WaitAsync(&data_027e007c);
            }
            data_027e007c.busy = 0;
        }
        data_027e007c.busy = 1;
        if (FS_SeekFile(&data_027e007c, fileId * 4, 0) == 0) {
            found = 0;
            goto done;
        }
        if (FS_ReadFile(&data_027e007c, &data_0213978c, 8) != 8) {
            found = 0;
            goto done;
        }
        start              = data_0213978c.start;
        data_027e007c.busy = 0;
        size               = data_0213978c.end - start;
        if (start == (u32) -1) {
            Check();
        }
        found = 1;
    done:
        if (found == 0) {
            Check();
            return 0;
        }
        data_027e007c.busy = 1;
        if (FS_SeekFile(&data_027e007c, start, 0) == 0) {
            Check();
            return 0;
        }
        if (unpack != 0) {
            if (FS_ReadFile(&data_027e007c, &data_02139788, 4) != 4) {
                Check();
                return 0;
            }
            if (FS_SeekFile(&data_027e007c, start, 0) == 0) {
                Check();
                return 0;
            }
            unpacked = Mem_AllocRaw(data_02139788 >> 8, 3, 4);
            if (unpacked == NULL) {
                Check();
            }
        }
        *data = Mem_AllocRaw(size, 3, 4);
        if (*data != NULL) {
            DC_FlushRange(*data, size);
            bytesRead = FS_ReadFile(&data_027e007c, *data, size);
            Check();
            if (bytesRead < size) {
                Mem_Free(*data);
                *data = NULL;
                Check();
                return 0;
            }
            if (unpack != 0 && unpacked != NULL) {
                File_DecompressResource(*data, unpacked);
                Mem_Free(*data);
                *data = unpacked;
            }
            data_027e007c.busy = 0;
            RomBin_AddCacheEntry(gRomBinCache, fileId, locked != 0, unpack != 0, *data);
            result = 1;
        } else {
            Check();
        }
    } else {
        *data  = RomBin_AcquireCacheEntry(gRomBinCache, fileId, locked != 0);
        result = 2;
    }
    return result;
}

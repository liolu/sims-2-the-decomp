/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* FS_RegisterArchiveName from https://github.com/sturmds/advance-wars-dual-strike-decomp src/sdk/fs/fs_register_archive.c
 * (license: CC0-1.0), reused by tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;
typedef struct OSThreadQueue {
    u16 head;
    u16 tail;
} OSThreadQueue;
typedef struct FSArchive FSArchive;
typedef struct FSFile FSFile;
typedef struct FSFileID {
    FSArchive *arc;
    u32 file_id;
} FSFileID;
typedef struct FSDirPos {
    FSArchive *arc;
    u16 ownId;
    u16 index;
    u32 pos;
} FSDirPos;
typedef struct DirListingEntry {
    union {
        FSFileID fileId;
        FSDirPos dirId;
    };
    u32 isDirectory;
    u32 nameLength;
    char name[127 + 1];
} DirListingEntry;
typedef struct FSGetPathInfo {
    u8 *buffer;
    u32 bufferSize;
    u16 totalLength;
    u16 dirId;
} FSGetPathInfo;
struct FSFile {
    FSFile *prev;
    FSFile *next;
    FSArchive *arc;
    u32 flags;
    u32 command;
    u32 error;
    OSThreadQueue queue;
    union {
        struct {
            u32 id;
            u32 top;
            u32 bottom;
            u32 pos;
        };
        struct {
            FSDirPos dirPos;
            u32 parent;
        };
    };
    union {
        struct {
            u32 top;
            u32 bottom;
            u32 id;
        } openFileDirect;
        struct {
            u32 unused;
            u32 id;
        } openFileFast;
        struct {
            void *dest;
            u32 requested;
            u32 length;
        } readFile;
        struct {
            FSDirPos pos;
        } seekDir;
        struct {
            DirListingEntry *entry;
            BOOL skipName;
        } readDir;
        struct {
            FSDirPos pos;
            const char *path;
            BOOL findDirectory;
            union {
                FSFileID *file;
                FSDirPos *dir;
            } result;
        } findPath;
        FSGetPathInfo getPath;
    } arg;
};
typedef int (*ArchiveByteReader)(FSArchive *arc, void *dest, u32 src, u32 len);
typedef int (*ArchiveByteWriter)(FSArchive *arc, const void *src, u32 dest, u32 len);
struct FSArchive {
    u32 name;
    FSArchive *next;
    FSArchive *prev;
    OSThreadQueue queue;
    u32 flags;
    u32 unk_14;
    FSFile *command;
    u32 base;
    u32 fat;
    u32 fatSize;
    u32 fnt;
    u32 fntSize;
    u32 fatOriginal;
    u32 fntOriginal;
    u32 unk_38;
    ArchiveByteReader read;
    ArchiveByteWriter write;
    ArchiveByteReader readTable;
    void *tableBuffer;
    u32 tableBufferSize;
};
extern FSArchive *FS_FindArchive(const char *name, int length);
extern u32 FSi_GetPackedName(const char *name, int length);
extern FSArchive *data_02147a68;
extern FSDirPos data_02147a6c;
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern FSArchive *data_02147a68;
extern FSDirPos data_02147a6c;

/* Library function (cartridge files): registers an archive under a name, unless the name is already used. */
BOOL FS_RegisterArchiveName(FSArchive *arc, const char *name, int nameLength) {
    BOOL registered = 0;
    int irqState    = OS_DisableInterrupts();

    if (FS_FindArchive(name, nameLength) == ((void *) 0)) {
        if (data_02147a68 == ((void *) 0)) {
            data_02147a68       = arc;
            data_02147a6c.arc   = arc;
            data_02147a6c.pos   = 0;
            data_02147a6c.index = 0;
            data_02147a6c.ownId = 0;
        } else {
            FSArchive *last = data_02147a68;

            while (last->next != ((void *) 0)) {
                last = last->next;
            }
            last->next = arc;
            arc->prev  = last;
        }
        arc->name = FSi_GetPackedName(name, nameLength);
        arc->flags |= 0x1;
        registered = 1;
    }
    OS_RestoreInterrupts(irqState);
    return registered;
}

/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* FSi_SendCommand from https://github.com/aricloverEXTRA/PartnersInTimeDECOMP src/nitro/fs/fs_archive.c (license: none),
 * reused by tools/donor_match.py */
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef u16 OsThreadQueue;
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
extern void OS_SleepThread(OsThreadQueue *queue);
typedef struct FsFile FsFile;
typedef struct FsArchive FsArchive;
typedef struct FsLink {
    struct FsLink *previous;
    struct FsLink *next;
} FsLink;
typedef struct FsFileId {
    FsArchive *archive;
    u32 id;
} FsFileId;
typedef struct FsDirectoryPosition {
    FsArchive *archive;
    u16 directory;
    u16 index;
    u32 position;
} FsDirectoryPosition;
typedef struct FsGetPathArgs {
    char *buffer;
    u32 capacity;
    u16 length;
    u16 directory;
} FsGetPathArgs;
typedef struct FsDirectoryEntry {
    union {
        FsDirectoryPosition directory;
        FsFileId file;
    } entry;
    int is_directory;
    u32 name_length;
    char name[128];
} FsDirectoryEntry;
typedef int (*FsArchiveIo)(FsArchive *archive, void *buffer, u32 offset, u32 size);
typedef int (*FsArchiveProc)(FsFile *file, int command);
struct FsArchive {
    u32 name;
    FsArchive *next;
    FsArchive *previous;
    OsThreadQueue sync_queue;
    OsThreadQueue suspend_queue;
    volatile u32 flags;
    FsLink commands;
    u32 base;
    u32 fat;
    u32 fat_size;
    u32 fnt;
    u32 fnt_size;
    u32 original_fat;
    u32 original_fnt;
    void *table_buffer;
    FsArchiveIo read;
    FsArchiveIo write;
    FsArchiveIo table_read;
    FsArchiveProc procedure;
    u32 procedure_mask;
};
struct FsFile {
    FsLink link;
    FsArchive *archive;
    volatile u32 flags;
    int command;
    volatile int result;
    OsThreadQueue queue;
    u16 padding1a;
    union {
        struct {
            u32 id;
            s32 top;
            s32 bottom;
            s32 position;
        } file;
        struct {
            FsDirectoryPosition position;
            u32 parent;
        } directory;
    } property;
    union {
        u32 words[6];
        FsFileId file_id;
        FsDirectoryPosition directory;
        struct {
            void *buffer;
            u32 size;
            u32 length;
        } io;
        struct {
            u32 top;
            u32 bottom;
            u32 id;
        } direct;
        struct {
            FsDirectoryEntry *entry;
            int skip_name;
        } read_directory;
        FsGetPathArgs get_path;
        struct {
            FsDirectoryPosition directory;
            const char *path;
            int find_directory;
            void *output;
        } path;
    } argument;
};
static inline int FSi_TestFileFlag(const FsFile *file, u32 mask) {
    if (file->flags & mask) {
        return 1;
    }
    return 0;
}
static inline int FSi_TestArchiveFlag(const FsArchive *archive, u32 mask) {
    if (archive->flags & mask) {
        return 1;
    }
    return 0;
}
extern void FSi_ReleaseCommand(FsFile *file, int result);
extern void FSi_ExecuteAsyncCommand(FsFile *file);
extern int FSi_ExecuteSyncCommand(FsFile *file);
extern int FSi_SendCommand(FsFile *file, int command);
extern void FSi_AppendToList(FsLink *item, FsLink *list);
void FSi_ExecuteAsyncCommand(FsFile *file);
int FSi_ExecuteSyncCommand(FsFile *file);

/* Library function: sends the command command for the file file to its archive. */
int FSi_SendCommand(FsFile *file, int command) {
    FsArchive *archive = file->archive;
    u32 mask           = 1 << command;
    u32 state;
    file->command = command;
    file->result  = 2;
    file->flags |= 1;
    state = OS_DisableInterrupts();
    if (archive->flags & 0x80) {
        FSi_ReleaseCommand(file, 3);
        OS_RestoreInterrupts(state);
        return 0;
    }
    if (mask & 0x1FC) {
        file->flags |= 4;
    }
    FSi_AppendToList(&file->link, &archive->commands);
    if (!FSi_TestArchiveFlag(archive, 8) && !FSi_TestArchiveFlag(archive, 0x10)) {
        archive->flags |= 0x10;
        OS_RestoreInterrupts(state);
        if (archive->procedure_mask & 0x200) {
            archive->procedure(file, 9);
        }
        state = OS_DisableInterrupts();
        file->flags |= 0x40;
        if (!FSi_TestFileFlag(file, 4)) {
            OS_RestoreInterrupts(state);
            FSi_ExecuteAsyncCommand(file);
            return 1;
        }
        OS_RestoreInterrupts(state);
    } else {
        if (!FSi_TestFileFlag(file, 4)) {
            OS_RestoreInterrupts(state);
            return 1;
        }
        do {
            OS_SleepThread(&file->queue);
        } while (!(file->flags & 0x40));
        OS_RestoreInterrupts(state);
    }
    return FSi_ExecuteSyncCommand(file);
}

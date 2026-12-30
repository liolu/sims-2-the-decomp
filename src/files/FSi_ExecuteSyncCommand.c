/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ff318Obj {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
} Func020ff318Obj;

s32 FSi_TranslateCommand(Func020ff318Obj *, s32);
void FSi_ReleaseCommand(Func020ff318Obj *, s32);
void FSi_ExecuteAsyncCommand(void);
s32 FSi_NextCommand(s32);

/* Library function (cartridge files): runs the command of a file, releases it and starts the next one; returns 1
 * on success. */
s32 FSi_ExecuteSyncCommand(Func020ff318Obj *file) {
    FSi_ReleaseCommand(file, FSi_TranslateCommand(file, file->unk_10));
    if (FSi_NextCommand(file->unk_08) != 0) {
        FSi_ExecuteAsyncCommand();
    }
    if (file->unk_14 == 0) {
        return 1;
    }
    return 0;
}

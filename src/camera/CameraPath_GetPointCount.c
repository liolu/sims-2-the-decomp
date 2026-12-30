#include "m2c.h"

typedef struct Func02052388Obj {
    u8 unk_00[4];
    u8 unk_04;
} Func02052388Obj;

/* Returns the number of points (+4) of camera path path. */
u8 CameraPath_GetPointCount(void *path) {
    Func02052388Obj *pathData = path;
    return pathData->unk_04;
}

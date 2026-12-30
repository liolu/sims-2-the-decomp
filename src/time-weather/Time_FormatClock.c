/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0204D168Obj {
    u8 unk_00[0x10];
    s32 unk_10; /* hours */
    s32 unk_14; /* minutes */
    s32 unk_18; /* seconds */
} Func0204D168Obj;

M2C_UNK Time_FormatText(void *, u8, u8, u8, s32, s32);

/* Writes into out the time of clock clock (hour at +0x10) using textId template textId. */
void Time_FormatClock(void *clock, s32 out, s32 textId) {
    Func0204D168Obj *obj = (Func0204D168Obj *) clock;

    Time_FormatText(obj, (u8) obj->unk_10, (u8) obj->unk_14, (u8) obj->unk_18, out, textId);
}

#include "m2c.h"

typedef struct Func020F1264Entry {
    /* 0x0 */ u8 unk_00[0x10];
} Func020F1264Entry;

typedef struct Func020F1264Header {
    /* 0x0 */ u8 unk_00[0xA];
    /* 0xA */ u16 entriesOffset; /* bytes from the start of the header */
} Func020F1264Header;

/* Returns the name of palette plttIndex of texture pattern animation patAnm. */
void *NNSi_G3dGetTexPatAnmPlttNameByIdx(void *patAnm, s32 plttIndex) {
    Func020F1264Header *header = patAnm;
    Func020F1264Entry *entries = (Func020F1264Entry *) ((u8 *) header + header->entriesOffset);

    return &entries[plttIndex];
}

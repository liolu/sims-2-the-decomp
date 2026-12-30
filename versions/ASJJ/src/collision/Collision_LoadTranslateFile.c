/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void *RomBin_Get(s32 a);
void *Mem_NewArray(s32 a, s32 b, s32 c);
void *__cxa_vec_newinit(void *a, s32 b, s32 c, s32 d, void *e, void *f);
void CollisionAnim_LoadTrack(void *a, void *b, s32 c, s32 d);
void Collision_TranslateGroupCtor(void);
void Collision_TranslateGroupDtor(void);

/* Loads collision file fileId from rom.bin into translateData: frame count (+0xA), shapes per frame (+9), 0xFFFF =
 * none. */
s32 Collision_LoadTranslateFile(u8 *translateData, s32 fileId) {
    u8 *cursor;
    s32 i;
    u8 frameCount;
    s32 v;
    s32 h;

    *(u16 *) (translateData + 0xe) = (u16) fileId;
    if (fileId == 0xffff) {
        return 0;
    }
    cursor             = RomBin_Get(fileId);
    v                  = *cursor;
    cursor             = cursor + 1;
    translateData[0xb] = v;
    v                  = *cursor;
    cursor             = cursor + 1;
    translateData[9]   = v;
    h                  = *(u16 *) cursor;
    cursor             = cursor + 2;
    translateData[0xa] = h;
    frameCount         = translateData[0xa];
    if (frameCount != 0) {
        *(void **) translateData = __cxa_vec_newinit(Mem_NewArray(frameCount * 8 + 8, 3, 4), frameCount, 8, 8,
                                                     Collision_TranslateGroupCtor, Collision_TranslateGroupDtor);
        i                        = 0;
        if ((s32) translateData[0xa] > 0) {
            do {
                CollisionAnim_LoadTrack(translateData, &cursor, i, translateData[9]);
                i++;
            } while (i < (s32) translateData[0xa]);
        }
    }
    return 1;
}

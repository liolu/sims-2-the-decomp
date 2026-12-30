/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Ent {
    u8 pad[0x300];
    u8 f300;
    u8 f301;
} Ent;

typedef struct Obj {
    u8 pad[0x28];
    s32 f28;
    u8 pad2c;
    u8 f2d;
    u8 pad2e[2];
    u8 *map;
} Obj;

extern Ent gPaintings[];
void Painting_Pack(u8 *, Ent *);
void CArtGalleryPaintingController_UploadTexture(Obj *);
s32 CArtGalleryPaintingController_StartPainting(Obj *, s32);

/* Message 8: clears the picture and its save (gPaintings); message 0xA: actor actor starts painting. */
s32 CArtGalleryPaintingController_OnMessage(Obj *self, s32 msg, s32 actor) {
    switch (msg) {
        case 8: {
            u32 i, j;
            u8 *row;
            Ent *painting;
            self->f2d = 0;
            row       = self->map;
            for (i = 0; i < 0x20; i++) {
                for (j = 0; j < 0x30; j++) {
                    row[j] = 1;
                }
                row += 0x30;
            }
            self->map[0x605] = 0;
            painting         = &gPaintings[self->f28];
            painting->f300   = 0;
            painting->f300 |= 2;
            Painting_Pack(self->map, painting);
            CArtGalleryPaintingController_UploadTexture(self);
            return 0;
        }
        case 10:
            return CArtGalleryPaintingController_StartPainting(self, actor);
    }
    return 0;
}

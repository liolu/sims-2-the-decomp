/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 CHotelMusicMenu_vtable;
void CMenu_Ctor(void *, s32, s32, s32, s32);

/* Hotel music menu constructor (menu 0x22): no button, no song and empty selection (0xFF at +0x70). */
void *CHotelMusicMenu_Ctor(CHotelMusicMenu *self, s32 arg1, s32 arg2, s32 arg3) {
    CMenu_Ctor(self, 34, arg1, arg2, arg3);
    self->vtable       = &CHotelMusicMenu_vtable;
    self->buttons      = 0;
    self->scrollTop    = 0;
    self->songCount    = 0;
    self->selectedSong = 255;
    return self;
}

/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 CCellphoneMenu_vtable;

typedef struct {
    u32 w[4];
} Blk16;

typedef struct {
    u8 a, b, c, d;
} P4;
void CMenu_Ctor(void *a, s32 b, void *c, s32 d, s32 e);
void Mem_Set(void *a, s32 b, s32 c);

/* Builds the cellphone menu (8). message = 0x24-byte received message to copy to +0x28 (or null); non-zero
 * openMessage = open that message directly. */
void *CCellphoneMenu_Ctor(CCellphoneMenu *self, u8 *message, s32 openMessage, s32 arg3) {
    u8 p;
    u8 q;

    CMenu_Ctor(self, 8, message, openMessage, arg3);
    self->vtable         = (void *) &CCellphoneMenu_vtable;
    self->unk_28         = (s32) 0x80000000;
    self->messageTextId  = 0;
    self->callerNpcId    = 0;
    self->messageUsed    = 1;
    self->unk_47         = 0;
    self->voiceSound     = 0x47;
    self->messageParam0  = 0;
    self->messageParam1  = 0;
    self->messageParam2  = 0;
    self->messageParam3  = 0;
    self->isNumberParam1 = 0;
    self->isNumberParam0 = 0;
    self->isNumberParam2 = 0;
    self->isNumberParam3 = 0;
    if (message != 0) {
        self->unk_28                    = *(s32 *) message;
        *(Blk16 *) &self->messageParam0 = *(Blk16 *) (message + 4);
        *(P4 *) &self->isNumberParam0   = *(P4 *) (message + 0x14);
        self->messageTextId             = *(s32 *) (message + 0x18);
        self->callerNpcId               = *(u16 *) (message + 0x1C);
        self->messageUsed               = message[0x1E];
        self->unk_47                    = message[0x1F];
        self->voiceSound                = *(s32 *) (message + 0x20);
    } else {
        Mem_Set((u8 *) &self->unk_28, 0, 0x24);
        self->messageUsed = 0;
    }
    self->openMessage = (u8) openMessage;
    return self;
}

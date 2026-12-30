/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern u8 data_0211e0c8;
extern u8 data_0211e0cc;
void Sound_SetPosition(s32 a, u8 *b);

typedef void (*Fn)(void);

/* Tracks the ambient sound position and calls the game update; when stopped, only games 3, 5 and 6 keep running
 * their demo. */
void CArcadeController_Update(CArcadeController *self) {
    u8 gameMode;
    s32 hasDemo;
    u8 *p;
    if (self->ambientSound != -1) {
        Sound_SetPosition(self->ambientSound, (u8 *) &self->actor->pos.x);
    }
    switch (self->state) {
        case 1:
            return;
        case 0:
            gameMode = self->gameMode;
            if (gameMode == 3 || (hasDemo = 5, gameMode == hasDemo) || (hasDemo = 6, gameMode == hasDemo)) {
                hasDemo = 1;
            } else {
                hasDemo = 0;
            }
            if (hasDemo != 0) {
                (*(Fn *) (&data_0211e0c8 + gameMode * 12))();
                return;
            }
            if (self->demoDrawn == 0) {
                return;
            }
            (*(Fn *) (&data_0211e0cc + gameMode * 12))();
            self->demoDrawn = 0;
            return;
        case 2:
            (*(Fn *) (&data_0211e0c8 + self->gameMode * 12))();
            return;
    }
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 a, b, c;
} W3;
typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[16];
} T32;

void *Mem_New(s32, s32, s32);

/* Stores instruments, settings and recordings in a 0x108-byte block (+0x8C0) to hand them over to the save screen
 * (menu 19). */
void CMusicGame_SaveSession(void *self) {
    u8 *game = (u8 *) self;
    u8 *session;
    u8 *section;
    s32 i;

    *(u8 **) (game + 0x8C0)   = Mem_New(0x108, 3, 4);
    session                   = *(u8 **) (game + 0x8C0);
    *(s32 *) session          = *(s32 *) (game + 0x9AC);
    session[4]                = *(u8 *) (game + 0x9B0);
    session[5]                = *(u8 *) (game + 0x9B1);
    session[6]                = *(u8 *) (game + 0x9B2);
    session[7]                = *(u8 *) (game + 0x9B3);
    *(s32 *) (session + 8)    = *(s32 *) (game + 0x9B4);
    *(s32 *) (session + 0xC)  = *(s32 *) (game + 0x9B8);
    *(s32 *) (session + 0x10) = *(s32 *) (game + 0x9BC);
    *(s32 *) (session + 0x14) = *(s32 *) (game + 0x9C0);
    *(s32 *) (session + 0x18) = *(s32 *) (game + 0x9C4);
    *(s32 *) (session + 0x1C) = *(s32 *) (game + 0x9C8);
    session[0x20]             = *(u8 *) (game + 0x9CC);
    session[0x21]             = *(u8 *) (game + 0x9CD);
    session[0x22]             = *(u8 *) (game + 0x9CE);
    session[0x23]             = *(u8 *) (game + 0x9CF);
    session                   = *(u8 **) (game + 0x8C0);
    session[0x24]             = *(u8 *) (game + 0x9D0);
    section                   = session + 0x24;
    section[1]                = *(u8 *) (game + 0x9D1);
    section[2]                = *(u8 *) (game + 0x9D2);
    section[3]                = *(u8 *) (game + 0x9D3);
    *(u16 *) (section + 4)    = *(u16 *) (game + 0x9D4);
    *(s8 *) (section + 6)     = *(s8 *) (game + 0x9D6);
    section[7]                = *(u8 *) (game + 0x9D7);
    section[8]                = *(u8 *) (game + 0x9D8);
    section[9]                = *(u8 *) (game + 0x9D9);
    section[0xA]              = *(u8 *) (game + 0x9DA);
    section[0xB]              = *(u8 *) (game + 0x9DB);
    *(s32 *) (section + 0xC)  = *(s32 *) (game + 0x9DC);
    *(s32 *) (section + 0x10) = *(s32 *) (game + 0x9E0);
    *(W3 *) (section + 0x14)  = *(W3 *) (game + 0x9E4);
    session                   = *(u8 **) (game + 0x8C0);
    *(s32 *) (session + 0x44) = *(s32 *) (game + 0x9F0);
    section                   = session + 0x44;
    section[4]                = *(u8 *) (game + 0x9F4);
    section[5]                = *(u8 *) (game + 0x9F5);
    section[6]                = *(u8 *) (game + 0x9F6);
    section[7]                = *(u8 *) (game + 0x9F7);
    *(s32 *) (section + 8)    = *(s32 *) (game + 0x9F8);
    *(s32 *) (section + 0xC)  = *(s32 *) (game + 0x9FC);
    *(s32 *) (section + 0x10) = *(s32 *) (game + 0xA00);
    *(s32 *) (section + 0x14) = *(s32 *) (game + 0xA04);
    *(s32 *) (section + 0x18) = *(s32 *) (game + 0xA08);
    *(s32 *) (section + 0x1C) = *(s32 *) (game + 0xA0C);
    section[0x20]             = *(u8 *) (game + 0xA10);
    section[0x21]             = *(u8 *) (game + 0xA11);
    section[0x22]             = *(u8 *) (game + 0xA12);
    section[0x23]             = *(u8 *) (game + 0xA13);
    session                   = *(u8 **) (game + 0x8C0);
    session[0x68]             = *(u8 *) (game + 0xA14);
    section                   = session + 0x68;
    section[1]                = *(u8 *) (game + 0xA15);
    section[2]                = *(u8 *) (game + 0xA16);
    section[3]                = *(u8 *) (game + 0xA17);
    *(u16 *) (section + 4)    = *(u16 *) (game + 0xA18);
    *(s8 *) (section + 6)     = *(s8 *) (game + 0xA1A);
    section[7]                = *(u8 *) (game + 0xA1B);
    section[8]                = *(u8 *) (game + 0xA1C);
    section[9]                = *(u8 *) (game + 0xA1D);
    section[0xA]              = *(u8 *) (game + 0xA1E);
    section[0xB]              = *(u8 *) (game + 0xA1F);
    *(s32 *) (section + 0xC)  = *(s32 *) (game + 0xA20);
    *(s32 *) (section + 0x10) = *(s32 *) (game + 0xA24);
    *(W3 *) (section + 0x14)  = *(W3 *) (game + 0xA28);
    for (i = 0; i < 2; i++) {
        ((s32 *) (*(u8 **) (game + 0x8C0) + 0x88))[i] = ((s32 *) (game + 0xA34))[i];
    }
    *(s32 *) (*(u8 **) (game + 0x8C0) + 0x90)  = *(s32 *) (game + 0xA3C);
    session                                    = *(u8 **) (game + 0x8C0);
    *(u16 *) (session + 0x94)                  = *(u16 *) (game + 0x8E0);
    section                                    = session + 0x94;
    section[2]                                 = *(u8 *) (game + 0x8E2);
    *(P2 *) (section + 3)                      = *(P2 *) (game + 0x8E3);
    section[5]                                 = *(u8 *) (game + 0x8E5);
    *(s8 *) (section + 6)                      = *(s8 *) (game + 0x8E6);
    section[7]                                 = *(u8 *) (game + 0x8E7);
    section[8]                                 = *(u8 *) (game + 0x8E8);
    section[9]                                 = *(u8 *) (game + 0x8E9);
    section[0xA]                               = *(u8 *) (game + 0x8EA);
    section[0xB]                               = *(u8 *) (game + 0x8EB);
    section[0xC]                               = *(u8 *) (game + 0x8EC);
    section[0xD]                               = *(u8 *) (game + 0x8ED);
    *(T32 *) (section + 0xE)                   = *(T32 *) (game + 0x8EE);
    session                                    = *(u8 **) (game + 0x8C0);
    *(u16 *) (session + 0xC2)                  = *(u16 *) (game + 0x90E);
    section                                    = session + 0xC2;
    section[2]                                 = *(u8 *) (game + 0x910);
    *(P2 *) (section + 3)                      = *(P2 *) (game + 0x911);
    section[5]                                 = *(u8 *) (game + 0x913);
    *(s8 *) (section + 6)                      = *(s8 *) (game + 0x914);
    section[7]                                 = *(u8 *) (game + 0x915);
    section[8]                                 = *(u8 *) (game + 0x916);
    section[9]                                 = *(u8 *) (game + 0x917);
    section[0xA]                               = *(u8 *) (game + 0x918);
    section[0xB]                               = *(u8 *) (game + 0x919);
    section[0xC]                               = *(u8 *) (game + 0x91A);
    section[0xD]                               = *(u8 *) (game + 0x91B);
    *(T32 *) (section + 0xE)                   = *(T32 *) (game + 0x91C);
    session                                    = *(u8 **) (game + 0x8C0);
    section                                    = session + 0xF0;
    *(u16 *) section                           = *(u16 *) (game + 0x946);
    ((u16 *) section)[1]                       = *(u16 *) (game + 0x948);
    *(s32 *) (*(u8 **) (game + 0x8C0) + 0xF4)  = *(s32 *) (game + 0x93C);
    *(s32 *) (*(u8 **) (game + 0x8C0) + 0xF8)  = *(s32 *) (game + 0x94C);
    *(u16 *) (*(u8 **) (game + 0x8C0) + 0x100) = *(u16 *) (game + 0xA4C);
    *(s32 *) (*(u8 **) (game + 0x8C0) + 0xFC)  = *(s32 *) (game + 0x954);
    *(u16 *) (*(u8 **) (game + 0x8C0) + 0x102) = *(u16 *) (game + 0xA4E);
    *(u8 *) (*(u8 **) (game + 0x8C0) + 0x104)  = *(u8 *) (game + 0xA5C);
    *(u8 *) (*(u8 **) (game + 0x8C0) + 0x105)  = *(s32 *) (game + 8);
}

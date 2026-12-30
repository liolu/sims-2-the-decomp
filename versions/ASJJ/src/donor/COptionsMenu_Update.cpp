/* compiler: 1.2/sp2p3  */
/* func_020563cc from sims-2-the/src/auto/func_020563cc.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef long s32;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    s32 f4v;
};
typedef struct {
    u8 p[0x8c];
    u8 flag;
} F;
typedef struct {
    u16 v;
} S16;
struct HW {
    u8 p[6];
    u16 w6;
};
struct GS {
    u8 p[0xdf0];
    s32 mode;
};
extern "C" {
extern void Sound_Play(s32);
extern void Bg_SetControl(s32, S16);
extern void Game_OpenMenu(void *, s32, s32, s32, s32, s32);
extern HW *gPad;
extern GS *gGame;
typedef struct {
    u8 p0[0x28];
    VA *cur;
    VA *o[4];
    F *fl[4];
    F *fe;
    u16 w50;
} T;

/* Switches page when one of the 4 buttons was touched (sound 0x16A) and updates the current page (+0x28); B or the
 * back button returns to the title screen. */
void COptionsMenu_Update(T *menu) {
    s32 i;
    u8 zero;
    VA *newPage;
    F *button;
    u8 wasTouched;
    i    = 0;
    zero = 0;
    do {
        button       = menu->fl[i];
        wasTouched   = button->flag;
        button->flag = zero;
        if (wasTouched != 0) {
            newPage = menu->o[i];
            if (menu->cur != 0) {
                Sound_Play(0x16a);
                menu->cur->f3();
            }
            newPage->f2();
            menu->w50 = (menu->w50 & ~0x1f00) | (((u16) newPage->f4v & 0x1f) << 8);
            Bg_SetControl(2, *(S16 *) &menu->w50);
            menu->cur = newPage;
            break;
        }
        i += 1;
    } while (i < 4);
    if (menu->cur != 0) {
        menu->cur->f4();
    }
    if ((gPad->w6 & 2) == 0) {
        button       = menu->fe;
        wasTouched   = button->flag;
        button->flag = 0;
        if (wasTouched == 0) {
            return;
        }
    }
    if (gGame->mode != 0x32) {
        return;
    }
    Sound_Play(0x159);
    Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
    Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
}
}

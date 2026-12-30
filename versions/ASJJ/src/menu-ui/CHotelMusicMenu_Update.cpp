/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct BgCnt {
    u16 v;
};

struct Item {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void SetState(s32 s);
    u8 pad[0x8c - 4];
    u8 pressed;
    u8 b8d;
    u8 b8e;
};

struct Menu {
    u8 pad0[0x24];
    Item **items;
    u32 top;
    u8 ids[0x40];
    u32 total;
    u32 sel;
    u32 count;
};

struct Entry {
    u8 kind;
    u8 b;
    u16 val;
};

struct Pos {
    u8 x;
    u8 y;
};

struct G580 {
    u8 pad[0xf4];
    s32 f4;
};

extern "C" {
void Sound_Play(s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
void CActorSprite_SetFrame(Item *, s32);
void Bg_ClearLayer(s32);
void Text_SetLayer(BgCnt);
void Text_SetFont(s32, s32, s32);
void *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, void *, s32);
void MusicSong_Play(s32, s32);
void Music_Play(s32);
extern s32 gGame;
extern u8 *gState;
extern G580 *gWorld;
extern const BgCnt data_ov005_0214a5e0;
extern const Pos data_ov005_0214a5e8[];
extern Entry gHotelMusics[];
}

static inline u8 Consume(Item *it) {
    u8 r        = it->pressed;
    it->pressed = 0;
    return r;
}

static inline void Refresh(Menu *m) {
    u32 i;
    u32 s;
    Bg_ClearLayer(0);
    Text_SetLayer(data_ov005_0214a5e0);
    Text_SetFont(3, 0, 0);
    for (i = 0; i < m->count; i++) {
        u8 id = m->ids[m->top + i];
        void *p;
        if (gHotelMusics[id].kind > 0x2a) {
            p = gState + 0x46b4 + (gHotelMusics[id].kind - 0x2b) * 16;
        } else {
            p = Text_GetString(gHotelMusics[id].val);
        }
        Text_DrawLine(i * 0x30 + 0x40, data_ov005_0214a5e8[i].x, data_ov005_0214a5e8[i].y, p, 0);
    }
    s = m->sel;
    if (s - m->top < m->count) {
        m->items[s - m->top]->b8e = 1;
        m->items[s - m->top]->b8d = 1;
        CActorSprite_SetFrame(m->items[s - m->top], 4);
    }
}

static inline void Deselect(Menu *m) {
    u32 s = m->sel;
    if (s - m->top < m->count) {
        m->items[s - m->top]->b8e = 0;
        m->items[s - m->top]->b8d = 0;
        CActorSprite_SetFrame(m->items[s - m->top], 0);
    }
}

/* Handles the music choice: scrolling and selection; stores the current room's music at State+0x44A4+room and
 * plays it at once. */
extern "C" void CHotelMusicMenu_Update(Menu *menu) {
    u32 i;
    if (Consume(menu->items[7])) {
        Sound_Play(0x16c);
        Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
        return;
    }
    if (Consume(menu->items[5])) {
        Sound_Play(0x16c);
        if (menu->top != 0) {
            Deselect(menu);
            menu->top--;
            Refresh(menu);
        }
        return;
    }
    if (Consume(menu->items[6])) {
        Sound_Play(0x16c);
        if (menu->top < menu->total - menu->count) {
            Deselect(menu);
            menu->top++;
            Refresh(menu);
        }
        return;
    }
    for (i = 0; i < menu->count; i++) {
        if (Consume(menu->items[i]) && menu->sel != menu->top + i) {
            u8 songId;
            Sound_Play(0x16c);
            if (menu->sel != 0xff && menu->sel >= menu->top && menu->sel - menu->top < menu->count) {
                menu->items[menu->sel - menu->top]->b8e = 0;
                menu->items[menu->sel - menu->top]->SetState(0);
            }
            menu->sel = menu->top + i;
            songId    = menu->ids[menu->sel];
            {
                Entry *e                    = &gHotelMusics[songId];
                gState[gWorld->f4 + 0x44a4] = e->kind;
                if (e->kind > 0x2a) {
                    MusicSong_Play(e->kind - 0x2b, 0);
                } else {
                    Music_Play(e->kind);
                }
            }
        }
    }
}

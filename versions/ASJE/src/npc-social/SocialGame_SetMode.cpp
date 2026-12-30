/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
};

struct Move {
    u8 cost;
    u8 cost2;
    u16 anim;
    u16 hit;
    u16 hit2;
    u8 snd;
    u8 snd2;
    u8 pad[2];
};

struct Snd {
    u16 id;
    u16 delay;
};

struct Slot {
    u8 pad[0x1a];
    u8 kind;
};

struct Thing {
    u8 pad[0xa];
    u16 id;
    u8 padc[0x214 - 0xc];
    u8 f214[4];
};

struct Range {
    u8 lo;
    u8 hi;
};

struct Six {
    u8 v[3][2];
};

struct Game {
    u8 pad[0x5e];
    u8 f5e;
};

struct St {
    u8 pad[0x18];
    s32 mode;
    Thing *a;
    Thing *b;
    u8 pad24[0x98 - 0x24];
    void *bar;
    u8 bar2[0xb8 - 0x9c];
    Move *moves;
    Slot *slot;
    u8 padc0[4];
    s32 cur;
    s32 last;
    s32 wait;
    u8 fd0;
    u8 fd1;
    u8 fd2;
    u8 fd3;
    Fx32 hp;
    Fx32 hpMax;
    Fx32 hp2;
    Fx32 hp2Max;
    u16 ids[8];
    u16 delays[8];
};

extern "C" {
extern Game *gState;
extern Range data_02125d54[];
extern Range data_02125d4c[];
extern Six data_02134e84;
Snd *Npc_GetSocialVoice(Slot *, s32, s32);
void Bubble_Show(void *, void *, s32, s32, s32);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void CMoodMeter_SetRatio(void *, Fx32, s32);
s32 CActorHero_GetVoiceSound(void *, s32);
s32 CActor_GetBasicAnim(void *, s32);
s32 Random_GetRange(s32, s32);
s32 Random_GetUpTo(s32);

static inline void Queue(St *o, u16 id, u16 delay) {
    s32 i;
    if (id == 0x2a0) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (o->delays[i] == 0) {
            if (id < 0x2a0) {
                o->ids[i]    = id;
                o->delays[i] = delay + 1;
            }
            break;
        }
    }
}

/* Changes phase +0x18: 1 choice made, 2 wait, 3 gesture, 4 NPC cue, 5 round won, 6 round lost, 7 camera arrival;
 * animations, sounds and damage. */
void SocialGame_SetMode(St *game, s32 mode) {
    Move *move;
    Snd *voice;

    game->mode = mode;
    switch (mode) {
        case 0:
            break;
        case 1:
            break;
        case 5:
            move  = &game->moves[game->cur];
            voice = Npc_GetSocialVoice(game->slot, game->slot->kind * 3 + game->cur, 2);
            Bubble_Show(game->b->f214, game->b, 3, 0, 0x24);
            if (move->hit == 0xd8 && game->b->id == 5) {
                Actor_PlayAnim(game->a, 0xaf, 0, 1, 0);
            } else {
                Actor_PlayAnim(game->a, move->hit, 0, 1, 0);
            }
            Actor_PlayAnim(game->b, move->anim + 2, 0, 1, 0);
            game->hp2 -= Fx32((move->cost + gState->f5e) << 12);
            CMoodMeter_SetRatio(game->bar2, game->hp2 / game->hp2Max, 1);
            Queue(game, voice->id, voice->delay);
            Queue(game, CActorHero_GetVoiceSound(game->a, move->snd), 0);
            game->fd0 &= ~3;
            return;
        case 6:
            move  = &game->moves[game->cur];
            voice = Npc_GetSocialVoice(game->slot, game->slot->kind * 3 + game->cur, 3);
            Bubble_Show(game->b->f214, game->b, 3, 1, 0x24);
            Actor_PlayAnim(game->b, move->anim + 3, 0, 1, 0);
            Actor_PlayAnim(game->a, move->hit2, 0, 1, 0);
            game->hp -= Fx32(move->cost2 << 12);
            CMoodMeter_SetRatio(game->bar, game->hp / game->hpMax, 1);
            Queue(game, voice->id, voice->delay);
            Queue(game, CActorHero_GetVoiceSound(game->a, move->snd2), 0);
            game->fd0 &= ~3;
            return;
        case 2:
            game->cur = 3;
            Actor_PlayAnim(game->b, CActor_GetBasicAnim(game->b, 1), 0, 1, 0);
            game->wait = Random_GetRange(data_02125d54[game->fd2].lo, data_02125d54[game->fd2].hi);
            return;
        case 3:
            Actor_PlayAnim(game->b, CActor_GetBasicAnim(game->b, Random_GetUpTo(1) + 2), 0, 1, 0);
            return;
        case 4: {
            Six t      = data_02134e84;
            game->cur  = t.v[game->last][Random_GetUpTo(1)];
            game->last = game->cur;
            s32 k      = game->slot->kind * 3;
            voice      = Npc_GetSocialVoice(game->slot, k + game->cur, 0);
            Queue(game, voice->id, voice->delay);
            Actor_PlayAnim(game->b, game->moves[game->cur].anim, 0, 1, 0);
            game->wait = Random_GetRange(data_02125d4c[game->fd2].lo, data_02125d4c[game->fd2].hi);
            break;
        }
        case 7:
            break;
    }
}
}

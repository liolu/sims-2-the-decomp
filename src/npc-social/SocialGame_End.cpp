/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Actor {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x78 - 0xc];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[0x128 - 0xdd];
    void *handlers;
    u8 pad12c[0x214 - 0x12c];
    u8 icon[0xc];
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

enum Mood {
    MOOD_0,
    MOOD_5 = 5
};

struct Stat {
    s32 until;
    u8 pad4[0x10 - 4];
    s32 f10;
    u32 flags;
    u16 f18;
    u8 state;
    u8 level;
    s8 score;
    Mood State() const {
        return (Mood) state;
    }
    bool Has(u32 f) const {
        return (flags & f) != 0;
    }
    void SetFlag(u32 f) {
        flags |= f;
    }
    void ClearFlag(u32 f) {
        flags &= ~f;
    }
    u8 pad1d[0x28 - 0x1d];
    u8 busy : 1;
    u8 rest : 7;
    u8 pad29[3];
};

struct Bar {
    Fx32 cur;
    Fx32 max;
    void Set(Fx32 x) {
        cur = x;
        if (cur < Fx32(0)) {
            cur = Fx32(0);
        }
        const Fx32 &m = max;
        if (cur > m) {
            cur = m;
        }
    }
};

struct Money {
    s32 cur;
    s32 gain;
    s32 loss;
    u8 flag;
    void Add(s32 d) {
        cur += d;
        if (cur > 0xF423F) {
            cur = 0xF423F;
        } else if (cur < 0) {
            cur = 0;
        }
        if (d > 0) {
            flag = 1;
            gain += d;
            if (gain > 0xF423F || gain < 0) {
                gain = 0xF423F;
            }
        } else {
            loss -= d;
            if (loss > 0xF423F || loss < 0) {
                loss = 0xF423F;
            }
        }
    }
};

struct Skills {
    u8 pad0[0xc];
    u8 f24;
    u8 f25;
    u8 f26;
    u8 pad27[0x54 - 0xf];
    s32 rank;
};

enum Place {
    PLACE_0,
    PLACE_1
};

struct Inv {
    u8 place;
    u8 items[0x2b];
    Place GetPlace() const {
        return (Place) place;
    }
};

struct Game {
    u8 pad0[0x18];
    Skills skills;
    u8 pad70[0x2164 - 0x70];
    Bar hp;
    u8 pad216c[0x21dc - 0x216c];
    Stat stats[57];
    u8 pad2ba8[0x2f60 - 0x2ba8];
    Money money;
    u8 pad2f70[0x2f78 - 0x2f70];
    Inv inv;
    u8 pad2fa4[0x4648 - 0x2fa4];
    u8 fade[0x480c - 0x4648];
    s32 now;
};

struct Goal {
    s32 flag;
    u8 who;
    u8 place;
    u8 item;
    u8 pad;
    bool Is(const Actor *a) const {
        return who == a->id;
    }
};

struct Scene {
    u8 pad[0x4c];
    u8 f4c;
};

struct Engine {
    u8 pad[0xda8];
    Scene *scene;
    u8 paddac[0xe38 - 0xdac];
    s32 message;
    s32 param;
    u8 done;
};

struct Cam {
    u8 pad0[0x23c];
    Vec3 *follow;
    u8 pad240[0x264 - 0x240];
    s32 state;
    s32 prev;
};

struct World {
    u8 pad[0xfc];
    u8 *col;
};

struct Battle {
    u8 pad0[0x1c];
    Actor *a;
    Actor *b;
    u8 pad24[0x9c - 0x24];
    u8 bar[0xbc - 0x9c];
    Stat *stat;
    u8 padc0[0xd1 - 0xc0];
    u8 fd1;
    u8 fd2;
    u8 fd3;
    Fx32 hpA;
    Fx32 maxA;
    Fx32 hpB;
    Fx32 maxB;
    u8 pade4[0x10c - 0xe4];
    Vec3 posA;
    Vec3 posB;
};

struct MsgS {
    u16 a;
    u8 b;
    u8 c;
    u16 d;
    u8 e;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 5;
};

struct Msg {
    union {
        MsgS s;
        s32 w[2];
    };
};

extern "C" {
extern Game *gState;
extern Engine *gGame;
extern World *gWorld;
extern Cam gCamera;
extern Goal data_0212606c[];
extern s8 gSocialGameResults[][2];

s32 Goal_IsUnlocked(Inv *, s32);
s32 Goal_IsCompleted(Inv *, s32);
void State_SetFlag(Game *, s32, s32);
s32 State_GetFlag(Game *, s32);
void Player_AddMoodWin(Skills *, s32);
void Npc_SetMood(...);
u16 Npc_GetVoiceSound(Stat *, s32);
void Sound_PlayAt(s32, void *);
void Bubble_Show(void *, void *, s32, u16, s32);
void Npc_AddFriendship(Stat *, s32);
void Player_UnlockConceptArt(Skills *, u32);
s32 Game_HasPendingPopup(Engine *);
void Player_AddAspirationPoint(Skills *, s32);
void CControllerManager_SendMessage(void *, s32, void *, s32);
s32 Random_GetUpTo(s32);
void Text_SetNumberParam(s32, s32);
u8 *Text_GetString(s32);
void Text_SetThirdString(u8 *);
void Game_OpenMenu(Engine *, s32, s32, Actor *, s32, s32);
void Camera_OnStateChange(Cam *);
void Weather_SetOverride(u8 *, u8, Fx32);
void CScene_PlayMusic(u8 *);
void CNPCMoodMeter_BaseDtor(void *);
void Mem_Delete(void *);

static inline void SendMsg(Actor *pl, u8 e, u16 id) {
    Msg m;
    m.s.e  = e;
    m.s.f0 = 0;
    m.s.d  = 0x58;
    m.s.f1 = 0;
    m.s.f2 = 1;
    m.s.a  = id;
    m.s.b  = 0;
    m.s.c  = 0;
    Game_OpenMenu(gGame, 0xe, 1, pl, m.w[0], m.w[1]);
}

static inline void SendMsg2(Actor *pl, u8 e, u16 id) {
    Msg m;
    m.s.e  = e;
    m.s.f0 = 0;
    m.s.d  = 0x58;
    m.s.f1 = 0;
    m.s.f2 = 0;
    m.s.a  = id;
    m.s.b  = 0;
    m.s.c  = 0;
    Game_OpenMenu(gGame, 0xe, 1, pl, m.w[0], m.w[1]);
}

/* Ends the battle: applies the result to the opponent's stats and to the player's bar, queues the closing
   message, puts both fighters back where they stood and deletes the battle. */

/* Ends the social game: NPC relationship from table gSocialGameResults, mood, objective or gift if won, else loss
 * of 30 Sanity points, then restores camera and characters. */
void SocialGame_End(Battle *game) {
    u8 arg      = 0;
    s32 gotGift = 0;

    gGame->scene->f4c = 1;
    if (game->hpB <= Fx32(0)) {
        Goal *goal;
        s32 goalDone = 0;
        for (goal = data_0212606c; goal->who != 0x3f; goal++) {
            if (goal->Is(game->b) && goal->place == gState->inv.GetPlace() && Goal_IsUnlocked(&gState->inv, goal->item) != 0 &&
                Goal_IsCompleted(&gState->inv, goal->item) == 0) {
                if (goal->flag != 0x58) {
                    State_SetFlag(gState, goal->flag, 1);
                    goalDone = 1;
                }
                break;
            }
        }
        s32 moodKind = game->stat->state;
        if (moodKind == 5) {
            moodKind = 0;
        }
        Player_AddMoodWin(&gState->skills, moodKind);
        if (game->fd1 == 0 || game->fd1 == 2) {
            Npc_SetMood(game->stat, 5, 0);
        } else {
            Npc_SetMood(game->stat, 0, 0);
        }
        game->stat->until = gState->now + 300;
        Sound_PlayAt(Npc_GetVoiceSound(game->stat, 1), &game->b->pos);
        Bubble_Show(game->b->icon, game->b, 0, game->stat->State(), 0x3c);
        Npc_AddFriendship(game->stat, gSocialGameResults[game->fd1][0]);
        if (!goalDone && !game->stat->Has(2) && game->stat->score >= 100) {
            gotGift = 1;
            game->stat->SetFlag(2);
            game->stat->ClearFlag(4);
            if (game->b->id == 5) {
                State_SetFlag(gState, 0x54, 1);
                gState->stats[5].f10 = 3;
            }
            Player_UnlockConceptArt(&gState->skills, game->b->id);
        }
        if (!goalDone && Game_HasPendingPopup(gGame) == 0) {
            s32 oldRank = gState->skills.rank;
            Player_AddAspirationPoint(&gState->skills, game->fd1);
            if (oldRank != gState->skills.rank) {
                Engine *s  = gGame;
                s->message = 0xc34;
                s->param   = -1;
                s->done    = 0;
            }
        }
        if (gState->hp.cur < gState->hp.max * Fx32(0x333)) {
            gState->hp.Set(gState->hp.max * Fx32(0x333));
        }
    } else {
        if (game->fd1 == 5 || game->fd1 == 2) {
            Npc_SetMood(game->stat, 0, 0);
        } else {
            Npc_SetMood(game->stat, game->stat->state);
        }
        if (gState->hp.cur < gState->hp.max * Fx32(0x333) || gState->hp.cur - Fx32(0x1e000) < gState->hp.max * Fx32(0x333)) {
            gState->hp.Set(gState->hp.max * Fx32(0x333));
        } else {
            gState->hp.Set(gState->hp.cur - Fx32(0x1e000));
        }
        Npc_AddFriendship(game->stat, gSocialGameResults[game->fd1][1]);
    }
    CControllerManager_SendMessage(&game->a->handlers, 0x40, &arg, 2);
    if (!gotGift) {
        s32 friendLevel = game->stat->level;
        s32 textId      = 0xc37;
        if (game->hpB <= Fx32(0) && State_GetFlag(gState, 0x13) != 0) {
            if (friendLevel <= 2) {
                if (game->fd1 == 1) {
                    textId = 0xa30;
                } else if (game->fd1 == 3) {
                    textId = 0xa31;
                } else if (game->fd1 == 4) {
                    textId = 0xa32;
                } else {
                    textId = friendLevel + 0xa2d;
                }
            } else {
                if (game->fd1 == 1) {
                    textId = 0xa33;
                } else if (game->fd1 == 3) {
                    textId = 0xa34;
                } else if (game->fd1 == 4) {
                    textId = 0xa35;
                }
                if (textId != 0xc37) {
                    s32 r         = Random_GetUpTo(2);
                    s32 n         = friendLevel >= 5 ? 2 : 1;
                    s32 bonusText = 0xc37;
                    switch (r) {
                        case 0: {
                            s32 reward = (friendLevel - 2) * 5;
                            Text_SetNumberParam(reward, 3);
                            gState->money.Add(reward);
                            bonusText = 0xa36;
                            break;
                        }
                        case 1: {
                            bonusText    = n == 1 ? 0xa37 : 0xa3a;
                            s32 newSkill = gState->skills.f26 + n;
                            if (newSkill < 250) {
                                gState->skills.f26 = newSkill;
                            }
                            break;
                        }
                        case 2: {
                            bonusText    = n == 1 ? 0xa38 : 0xa3b;
                            s32 newSkill = gState->skills.f24 + n;
                            if (newSkill < 250) {
                                gState->skills.f24 = newSkill;
                            }
                            break;
                        }
                    }
                    Text_SetThirdString(Text_GetString(bonusText));
                }
            }
        }
        if (textId != 0xc37) {
            SendMsg(game->a, game->b->id, textId);
        } else {
            Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
        }
    } else {
        SendMsg2(game->a, 0x3f, game->b->id + 0xc0);
    }
    CControllerManager_SendMessage(&game->b->handlers, 0x40, &arg, 2);
    gCamera.prev  = gCamera.state;
    gCamera.state = 3;
    Camera_OnStateChange(&gCamera);
    gCamera.follow = &game->a->pos;
    game->a->SetPos(game->posA);
    game->b->SetPos(game->posB);
    game->a->flags &= ~0x40400;
    game->b->flags &= ~0x40400;
    Weather_SetOverride(gState->fade, 0, Fx32(0x199));
    CScene_PlayMusic(gWorld->col);
    Stat *moodKind = &gState->stats[game->b->id];
    moodKind->busy = 0;
    if (game != 0) {
        CNPCMoodMeter_BaseDtor(game->bar);
        Mem_Delete(game);
    }
}
}

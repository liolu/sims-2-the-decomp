/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
typedef struct {
    C16 *f0;
    char *f4;
    s32 f8;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
    u8 f10;
    u8 pad[0x33];
} Param;

extern u8 *gRenderer;
extern char data_02131e34[]; /* "Movies/Alien" */
extern char data_02131e44[]; /* "Movies/RatFemale" */
extern char data_02131e58[]; /* "Movies/RatMale" */
extern char data_02131e68[]; /* "Movies/Sims1" */
extern C16 data_0211e990;
extern u8 gVideoScreenMenuObject[];

/* Compiler intrinsic: with a constant size it is expanded inline as a byte pair loop. */
void *__memcpy(void *dst, const void *src, u32 size);

void Render3D_SetVramMode(u8 *, u32, s32);
void Video_ParamsCtor(Param *);
void Screen_SetVideoModeAndReset(s32);
void Bg_SetControl(s32, C16);
void Video_Open(void *, Param *);
u8 Video_Update(void *, s32);

/* Plays video number +0x2C: 0 Movies/Alien, 1 Movies/RatFemale, 2 Movies/RatMale, 3 Movies/Sims1, on layer 3 in
 * VRAM mode 5. */
void CVideoScreenMenu_Start(CVideoScreenMenu *self) {
    char path[64];
    Param params;

    Render3D_SetVramMode(gRenderer, 5, 0);
    Video_ParamsCtor(&params);
    switch (self->videoIndex) {
        case 0:
            __memcpy(path, data_02131e34, 13);
            break;
        case 1:
            __memcpy(path, data_02131e44, 17);
            break;
        case 2:
            __memcpy(path, data_02131e58, 15);
            break;
        case 3:
            __memcpy(path, data_02131e68, 13);
            break;
    }
    Screen_SetVideoModeAndReset(3);
    Bg_SetControl(3, data_0211e990);
    params.f0  = &data_0211e990;
    params.f8  = 3;
    params.ff  = 0;
    params.f4  = path;
    params.fe  = 0;
    params.fd  = 0;
    params.fc  = 1;
    params.f10 = 1;
    Video_Open(gVideoScreenMenuObject, &params);
    Video_Update(gVideoScreenMenuObject, 0);
}

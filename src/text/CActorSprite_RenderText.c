/* compiler: 1.2/sp2p3 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef long s32;
typedef unsigned long u32;
typedef struct {
    u8 pad0[0x10];
    u32 rsv : 13;
    u32 bank : 1;
    u32 rsv2 : 16;
    u32 mode : 2;
    u8 pad14[4];
    u16 w;
    u16 h;
    u16 cols;
    u8 pad1e[0x44 - 0x1e];
    u16 size;
    u16 base;
} Obj;
extern s32 gScreen;
s32 Text_MeasureWidth(void *);
s32 Text_GetHeight(void *);
void Oam_FreeTiles(u16, u16, u8);
void CActorSprite_AllocTiles(Obj *, s32);
s32 Mem_AllocRaw(s32, s32, s32);
s32 Mem_AllocZeroed(s32, s32, s32);
void Text_SaveLayer(void);
void Text_SetDrawBuffers(s32, s32, s32);
void Text_DrawNextLine(s32, s32, s32, s32, void *, s32, s32 *);
void Mem_DmaCopy(s32, s32, s32, s32, s32);
void Text_RestoreLayer(void);
void Mem_Free(s32);

/* Draws the string pointed to by textRef into the tiles of text sprite self, limited to 240 x 16 pixels. */
void CActorSprite_RenderText(Obj *self, void **textRef) {
    s32 maxWidth;
    void *str;
    u16 textWidth;
    u16 textHeight;
    s32 cols;
    u16 tileSize;
    s32 lineBuffer;
    s32 pixelBuffer;
    s32 src;
    s32 vram;
    s32 i;
    s32 j;
    maxWidth   = 0x7fffffff;
    str        = *textRef;
    textWidth  = Text_MeasureWidth(str);
    textHeight = Text_GetHeight(str);
    self->w    = (textWidth < 0xf0) ? (textWidth) : (0xf0);
    self->h    = (textHeight < 0x10) ? (textHeight) : (0x10);
    cols       = (textWidth + 31) / 32;
    self->cols = cols;
    tileSize   = (((u16) (cols * 4)) * ((u16) (textHeight = (textHeight + 7) / 8))) * 64;
    if (tileSize != self->size) {
        if (self->size != 0) {
            Oam_FreeTiles(self->base, self->size, self->bank);
        }
        self->size = tileSize;
        CActorSprite_AllocTiles(self, 0);
    }
    lineBuffer  = Mem_AllocRaw(0x78, 3, 4);
    pixelBuffer = Mem_AllocZeroed((self->bank + 1) * 0x780, 3, 4);
    Text_SaveLayer();
    Text_SetDrawBuffers(lineBuffer, pixelBuffer, self->bank);
    Text_DrawNextLine(0, 0, 0, 0xf0, textRef, 0, &maxWidth);
    if (self->h <= 8) {
        self->mode = 1;
        Mem_DmaCopy(3, pixelBuffer, ((gScreen << 21) + 0x6400000) + (self->base << 5), self->cols << 7, 0x10);
    } else {
        self->mode = 2;
        src        = pixelBuffer;
        vram       = self->base;
        vram       = ((gScreen << 21) + 0x6400000) + (vram << 5);
        for (i = 0; i < self->cols; i++) {
            for (j = 4; j > 0; j--) {
                Mem_DmaCopy(3, src, vram, 0x20, 0x10);
                Mem_DmaCopy(3, src + 0x20, vram + 0x80, 0x20, 0x10);
                src += 0x40;
                vram += 0x20;
            }

            vram += 0x80;
        }
    }
    Text_RestoreLayer();
    Mem_Free(pixelBuffer);
    Mem_Free(lineBuffer);
}

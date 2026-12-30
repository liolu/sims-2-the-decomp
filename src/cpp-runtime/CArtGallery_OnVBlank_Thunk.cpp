/* compiler: 1.2/sp2p3 */
/* thunkobj: CArtGallery_OnVBlank_Thunk -> CArtGallery_OnVBlank */
/* CArtGallery_OnVBlank_Thunk: this-adjusting thunk (this -= 36) of the override CArtGallery_OnVBlank in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void CArtGallery_OnVBlank(void);

struct ThunkB0_CArtGallery_OnVBlank_Thunk {
    virtual void Base0Key();
    char pad[32];
};
struct ThunkB1_CArtGallery_OnVBlank_Thunk {
    virtual void Target();
};
struct Thunk_CArtGallery_OnVBlank_Thunk : ThunkB0_CArtGallery_OnVBlank_Thunk, ThunkB1_CArtGallery_OnVBlank_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CArtGallery_OnVBlank_Thunk::Key() {}

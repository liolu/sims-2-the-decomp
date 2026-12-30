/* compiler: 1.2/sp2p3 */
/* thunkobj: GPMenu_CCore_OnVBlank_Thunk -> GPMenu_CCore_OnVBlank */
/* GPMenu_CCore_OnVBlank_Thunk: this-adjusting thunk (this -= 36) of the override GPMenu_CCore_OnVBlank in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void GPMenu_CCore_OnVBlank(void);

struct ThunkB0_GPMenu_CCore_OnVBlank_Thunk {
    virtual void Base0Key();
    char pad[32];
};
struct ThunkB1_GPMenu_CCore_OnVBlank_Thunk {
    virtual void Target();
};
struct Thunk_GPMenu_CCore_OnVBlank_Thunk : ThunkB0_GPMenu_CCore_OnVBlank_Thunk, ThunkB1_GPMenu_CCore_OnVBlank_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_GPMenu_CCore_OnVBlank_Thunk::Key() {}

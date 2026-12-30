/* compiler: 1.2/sp2p3 */
/* thunkobj: CMusicSaveMenu_OnPopupResult_Thunk -> CMusicSaveMenu_OnPopupResult */
/* CMusicSaveMenu_OnPopupResult_Thunk: this-adjusting thunk (this -= 36) of the override CMusicSaveMenu_OnPopupResult in the
   vtable of the second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void CMusicSaveMenu_OnPopupResult(void);

struct ThunkB0_CMusicSaveMenu_OnPopupResult_Thunk {
    virtual void Base0Key();
    char pad[32];
};
struct ThunkB1_CMusicSaveMenu_OnPopupResult_Thunk {
    virtual void Target();
};
struct Thunk_CMusicSaveMenu_OnPopupResult_Thunk : ThunkB0_CMusicSaveMenu_OnPopupResult_Thunk,
                                                  ThunkB1_CMusicSaveMenu_OnPopupResult_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CMusicSaveMenu_OnPopupResult_Thunk::Key() {}

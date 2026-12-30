/* compiler: 1.2/sp2p3 */
/* thunkobj: ILoadSaveMenu_StartCardAccess_Thunk -> ILoadSaveMenu_StartCardAccess */
/* ILoadSaveMenu_StartCardAccess_Thunk: this-adjusting thunk (this -= 36) of the override ILoadSaveMenu_StartCardAccess in the
   vtable of the second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void ILoadSaveMenu_StartCardAccess(void);

struct ThunkB0_ILoadSaveMenu_StartCardAccess_Thunk {
    virtual void Base0Key();
    char pad[32];
};
struct ThunkB1_ILoadSaveMenu_StartCardAccess_Thunk {
    virtual void Target();
};
struct Thunk_ILoadSaveMenu_StartCardAccess_Thunk : ThunkB0_ILoadSaveMenu_StartCardAccess_Thunk,
                                                   ThunkB1_ILoadSaveMenu_StartCardAccess_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_ILoadSaveMenu_StartCardAccess_Thunk::Key() {}

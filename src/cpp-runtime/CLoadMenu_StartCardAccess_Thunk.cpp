/* compiler: 1.2/sp2p3 */
/* thunkobj: CLoadMenu_StartCardAccess_Thunk -> CLoadMenu_StartCardAccess */
/* CLoadMenu_StartCardAccess_Thunk: this-adjusting thunk (this -= 36) of the override CLoadMenu_StartCardAccess in the vtable
   of the second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its own
   file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void CLoadMenu_StartCardAccess(void);

struct ThunkB0_CLoadMenu_StartCardAccess_Thunk {
    virtual void Base0Key();
    char pad[32];
};
struct ThunkB1_CLoadMenu_StartCardAccess_Thunk {
    virtual void Target();
};
struct Thunk_CLoadMenu_StartCardAccess_Thunk : ThunkB0_CLoadMenu_StartCardAccess_Thunk,
                                               ThunkB1_CLoadMenu_StartCardAccess_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CLoadMenu_StartCardAccess_Thunk::Key() {}

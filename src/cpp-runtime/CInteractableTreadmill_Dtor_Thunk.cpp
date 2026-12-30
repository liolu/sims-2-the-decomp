/* compiler: 1.2/sp2p3 */
/* thunkobj: CInteractableTreadmill_Dtor_Thunk -> CInteractableTreadmill_Dtor */
/* CInteractableTreadmill_Dtor_Thunk: this-adjusting thunk (this -= 76) of the override CInteractableTreadmill_Dtor in the
   vtable of the second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void CInteractableTreadmill_Dtor(void);

struct ThunkB0_CInteractableTreadmill_Dtor_Thunk {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_CInteractableTreadmill_Dtor_Thunk {
    virtual void Target();
};
struct Thunk_CInteractableTreadmill_Dtor_Thunk : ThunkB0_CInteractableTreadmill_Dtor_Thunk,
                                                 ThunkB1_CInteractableTreadmill_Dtor_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CInteractableTreadmill_Dtor_Thunk::Key() {}

/* compiler: 1.2/sp2p3 */
/* thunkobj: CInteractableSink_Dtor_Thunk -> CInteractableSink_Dtor */
/* CInteractableSink_Dtor_Thunk: this-adjusting thunk (this -= 76) of the override CInteractableSink_Dtor in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void CInteractableSink_Dtor(void);

struct ThunkB0_CInteractableSink_Dtor_Thunk {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_CInteractableSink_Dtor_Thunk {
    virtual void Target();
};
struct Thunk_CInteractableSink_Dtor_Thunk : ThunkB0_CInteractableSink_Dtor_Thunk, ThunkB1_CInteractableSink_Dtor_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CInteractableSink_Dtor_Thunk::Key() {}

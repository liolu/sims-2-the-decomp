/* compiler: 1.2/sp2p3 */
/* thunkobj: CInteractableSlotMachine_Dtor_Thunk -> CInteractableSlotMachine_Dtor */
/* CInteractableSlotMachine_Dtor_Thunk: this-adjusting thunk (this -= 76) of the override CInteractableSlotMachine_Dtor in the
   vtable of the second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void CInteractableSlotMachine_Dtor(void);

struct ThunkB0_CInteractableSlotMachine_Dtor_Thunk {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_CInteractableSlotMachine_Dtor_Thunk {
    virtual void Target();
};
struct Thunk_CInteractableSlotMachine_Dtor_Thunk : ThunkB0_CInteractableSlotMachine_Dtor_Thunk,
                                                   ThunkB1_CInteractableSlotMachine_Dtor_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CInteractableSlotMachine_Dtor_Thunk::Key() {}

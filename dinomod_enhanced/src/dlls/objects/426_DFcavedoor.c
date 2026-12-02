#include "modding.h"

#include "game/gamebits.h"
#include "game/objects/object.h"
#include "game/objects/setups/103.h"
#include "sys/main.h"
#include "sys/objects.h"

#include "recomp/dlls/objects/426_DFcavedoor_recomp.h"

//TEMPORARY DEFINES
#define DFcavedoor_obj_Setup DFcavedoor_setup
#define DFcavedoor_obj_Control DFcavedoor_control
//END OF TEMPORARY DEFINES

RECOMP_PATCH void DFcavedoor_obj_Setup(Object* self, Ctrl103_Setup* setup, s32 reset) {
    self->srt.roll = setup->roll << 8;
    self->srt.pitch = setup->pitch << 8;
    self->srt.yaw = setup->yaw << 8;

    //@recomp: hide on load if destroyed
    if (mainGetBits(BIT_DF_Mole_Cave_Destroyed_Door)) {
        self->opacity = 0;
    }
}

RECOMP_PATCH void DFcavedoor_obj_Control(Object* self) {
    //Become invisible (bit 0x293, which doesn't persist)
    if (!(self->srt.flags & OBJFLAG_INVISIBLE) && mainGetBits(BIT_DF_Mole_Cave_Destroy_Door)) {
        self->srt.flags |= OBJFLAG_INVISIBLE;
    }

    //@recomp: Unload self when fully destroyed (bit 0x294, which does persist)
    if (mainGetBits(BIT_DF_Mole_Cave_Destroyed_Door)) {
        objFreeObject(self);
    }
}

#include "modding.h"

#include "custom_gamebits.h"

#include "dlls/objects/421_DFcradle.h"
#include "game/gamebits.h"
#include "game/objects/object_id.h"
#include "game/objects/object.h"
#include "game/objects/setups/103.h"
#include "sys/main.h"
#include "sys/objects.h"
#include "sys/objtype.h"

#include "recomp/dlls/objects/422_DFpulley_recomp.h"

typedef struct {
    u32 soundHandle;
    u16 rotateSpeed;
    u8 state;
} DFPulley_Data;

typedef enum {
    STATE_0_Unpowered,          //Stopped
    STATE_1_Powered,            //Pulley: plays sound when nearby, Turbine: starts sound and advances state
    STATE_2_Spin_Turbine        //Turbine only: spins
} DFPulley_States;

#define SOUND_RANGE 120.0f

RECOMP_PATCH void DFPulley_setup(Object* self, Ctrl103_Setup* objSetup, s32 reset) {
    DFPulley_Data* objData = self->data;
    
    if (self->id == OBJ_DFpulley) {
        objAddObjectType(self, OBJTYPE_Pulley);
    }
    
    self->srt.roll = objSetup->roll << 8;
    self->srt.pitch = objSetup->pitch << 8;
    self->srt.yaw = objSetup->yaw << 8;
    self->srt.scale *= objSetup->size;
    
    self->stateFlags = objSetup->setting;
    
    /* @recomp: use a separate activation bit for the turbine, so it can start spinning earlier on in
       `Seq_002F_Kyte_Activates_Turbine` while still retaining Rare's timing for the cradle's departure
        (moving just after the camera cuts to it, so it's clear that the turbine has powered it) */
    if (self->id == OBJ_DFturbine) {
        objData->state = mainGetBits(DINOMOD_BIT_977_DF_Turbine_Powered);
    } else {
        objData->state = mainGetBits(BIT_DF_Cradle_Powered);
    }

    if (objData->state != STATE_0_Unpowered) {
        objData->rotateSpeed = 350;
    } else {
        objData->rotateSpeed = 0;
    }
}

RECOMP_PATCH void DFPulley_control(Object* self) {
    DFCradle_Data* cradleData;
    DFPulley_Data* objData;
    Object* cradle;
    f32 distance;
    f32 pitch;
    f32 audioValue;

    objData = self->data;
    
    switch (objData->state) {
    case STATE_0_Unpowered:
        /* @recomp: use a separate activation bit for the turbine, so it can start spinning earlier on in
           `Seq_002F_Kyte_Activates_Turbine` while still retaining Rare's timing for the cradle's departure
           (moving just after the camera cuts to it, so it's clear that the turbine has powered it) */
        if (self->id == OBJ_DFturbine) {
            objData->state = mainGetBits(DINOMOD_BIT_977_DF_Turbine_Powered);
        } else {
            objData->state = mainGetBits(BIT_DF_Cradle_Powered);
        }
        break;
    case STATE_1_Powered:
        //Turbine behaviour
        if (self->id == OBJ_DFturbine) {
            objData->state = STATE_2_Spin_Turbine;
            objData->soundHandle = dll_amSfx->Play(self, SOUND_76F, MAX_VOLUME, NULL, NULL, 0, NULL);
            break;
        }

        //Pulley behaviour
        if (!(self->stateFlags & 2)) {
            cradle = objGetObjectByUID(0x2CA7);
            cradleData = cradle->data;
            distance = vec3Distance(&self->globalPosition, &cradle->globalPosition);

            //Play sound loop when nearby
            if (distance < SOUND_RANGE) {
                if (objData->soundHandle == 0) {
                    objData->soundHandle = dll_amSfx->Play(self, SOUND_782, MAX_VOLUME, NULL, NULL, 0, NULL);
                }
                
                //Adjust pitch and volume
                if (objData->soundHandle) {
                    pitch = (cradleData->speed / 2.0f * 0.5f) + 0.5f;

                    if (pitch > 1.0f) {
                        audioValue = 1.0f;
                    } else {
                        audioValue = pitch;
                    }
                    dll_amSfx->SetPitch(objData->soundHandle, audioValue);
                    
                    if (cradleData->pauseTimer != 0) {
                        audioValue = 0.0f;
                    }
                    dll_amSfx->SetVol(objData->soundHandle, (((SOUND_RANGE - distance) / SOUND_RANGE) * MAX_VOLUME * audioValue));
                }

            //Otherwise, stop sound
            } else if (objData->soundHandle) {
                dll_amSfx->Stop(objData->soundHandle);
                objData->soundHandle = 0;
            }
        }
        break;
    case STATE_2_Spin_Turbine:
        if (objData->rotateSpeed < 350) {
            objData->rotateSpeed += 30;
        }
        self->srt.pitch -= objData->rotateSpeed * gUpdateRateF;
        break;
    }
}

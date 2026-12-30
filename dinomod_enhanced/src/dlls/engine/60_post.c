#include "modding.h"
#include "recompconfig.h"
#include "configs.h"

#include "PR/gbi.h"
#include "PR/ultratypes.h"
#include "PR/os.h"
#include "game/objects/object.h"
#include "game/gamebits.h"
#include "sys/fonts.h"
#include "sys/gfx/texture.h"
#include "sys/main.h"
#include "sys/memory.h"
#include "sys/menu.h"
#include "sys/rcp.h"
#include "dll.h"
#include "types.h"

#include "recomp/dlls/engine/60_post_recomp.h"

extern u8 data_0;
extern u8 dExpansionPakMissing;
extern Texture *dTexN64Logo;
extern Texture *dTexN64LogoShadow;
extern Texture *dTexExpansionPak;

extern f32 bss_0;
extern s8 bss_4;
extern s8 bss_5;
extern s8 bss_6;
extern f32 bss_8;
extern f32 bss_C;
extern f32 bss_10;
extern GameTextChunk *splashGametext;
extern Texture *sTexDolbyBig;
extern Texture *sTexDolbySmall;

static char dinomod_enhanced_message[] = "(Dinomod Enhanced: Recompiled - v1.0.0)";

/** Option to skip directly to Game Select on boot-up (to speed up testing things when working on mods) */
RECOMP_PATCH void dll_60_update2(void) {
    if (configs_GetBootUpMode() == BOOTCONFIG_Skip_to_Game_Select) {
        mainSetBits(BIT_Menus_Selection_Blocked, 0);
        gDLL_29_Gplay->vtbl->load_game_options();
        menuSet(MENU_GAME_SELECT);
    }
}

// Repositions the N64 and text (originally by MusicalProgrammer)
RECOMP_PATCH void dll_60_draw(Gfx **gdl, Mtx **mtxs, Vertex **vtxs) {
    u8 dColourTint[4] = {0xe4, 0x9c, 0x44, 0xff}; //Colour multiplier for the greyscale background
    u8 _stackPad[4];
    f32 var5;
    s32 fontYSpacing;

    fontWindowSetCoords(2, 0, 0, 
        (GET_VIDEO_WIDTH(viGetCurrentSize())) - 50,
        (GET_VIDEO_HEIGHT(viGetCurrentSize())));
    
    fontWindowFlushStrings(2);
    fontWindowUseFont(2, FONT_FUN_FONT);
    rcpClearScreen(gdl, mtxs, CLEAR_COLOR);

    if (dExpansionPakMissing == TRUE) {
        fontYSpacing = fontGetYSpacing(FONT_FUN_FONT);

        fontWindowSetTextColour(2, 183, 139, 97, 255, 255);
        fontWindowAddStringXY(2, 320, 198,                splashGametext->strings[0], 1, ALIGN_TOP_CENTER);
        fontWindowAddStringXY(2, 320, 272,                splashGametext->strings[1], 1, ALIGN_TOP_CENTER);
        fontWindowAddStringXY(2, 320, fontYSpacing + 272, splashGametext->strings[2], 1, ALIGN_TOP_CENTER);
        fontWindowAddStringXY(2, 320, 356,                splashGametext->strings[3], 1, ALIGN_TOP_CENTER);
        fontWindowAddStringXY(2, 320, fontYSpacing + 356, splashGametext->strings[4], 1, ALIGN_TOP_CENTER);
        rcpScreenFullWrite(gdl, dTexExpansionPak, 0xfd, 0x42, 0, 0, 0xff, SCREEN_WRITE_TRANSLUCENT);
    } else {
        gDLL_76->vtbl->func2(gdl, mtxs);

        if (bss_0 < 240.0f) {
            fontWindowEnableWordwrap(2);
            fontWindowSetTextColour(2, 183, 139, 97, 255, 255);

            //@recomp: print mod date
            fontWindowUseFont(2, FONT_DINO_SUBTITLE_FONT_1);
            fontWindowAddStringXY(2, GET_VIDEO_WIDTH(viGetCurrentSize())/2, 30,  dinomod_enhanced_message, 1, ALIGN_TOP_CENTER);
            fontWindowUseFont(2, FONT_FUN_FONT);

            fontWindowAddStringXY(2, 57, 54,  splashGametext->strings[0], 1, ALIGN_TOP_LEFT);
            fontWindowAddStringXY(2, 179, 88, splashGametext->strings[1], 1, ALIGN_TOP_LEFT);
            fontWindowAddStringXY(2, 57, 172, splashGametext->strings[2], 1, ALIGN_TOP_LEFT);
            fontWindowAddStringXY(2, 57, 222, splashGametext->strings[3], 1, ALIGN_TOP_LEFT);
            fontWindowAddStringXY(2, 57, 381, splashGametext->strings[4], 1, ALIGN_TOP_LEFT);
            rcpScreenFullWrite(gdl, sTexDolbyBig, 0x3a, 0x65, 0, 0, 0xff, SCREEN_WRITE_TRANSLUCENT);
            rcpScreenFullWrite(gdl, sTexDolbySmall, 0x16d, 0x68, 0, 0, 0xff, SCREEN_WRITE_TRANSLUCENT);
        }

        if (bss_0 > 240.0f && data_0 == 0) {
            data_0 = 1;
            gDLL_76->vtbl->func0(0x41a, 0x2c9, 0xf, -470, 0xffffffee, 1.0f, (u32*)&dColourTint, 0xe002, 5, 1, 0, 0);
        }

        if (bss_0 > 280.0f && data_0 == 1) {
            data_0 = 3;
            bss_8 = 425.0f;
        }
        
        if (bss_0 > 450.0f && data_0 == 3) {
            data_0 = 4;
            bss_10 = 200.0f;
        }
        
        //@recomp: tweak logo position
        #define LOGO_OFFSET_X -2
        #define LOGO_OFFSET_Y -7

        if (data_0 > 3) {
            if (bss_10 <= 100.0f) {
                var5 = 1.0f - ((100.0f - bss_10) / 100.0f);
            } else {
                var5 = 1.0f - ((bss_10 - 100.0f) / 100.0f);
            }

            if (var5 < 0.0f) {
                var5 = 0.0f;
            } else if (var5 > 1.0f) {
                var5 = 1.0f;
            }
            
            //@recomp: reposition logo
            rcpScreenFullWrite(gdl, dTexN64LogoShadow, LOGO_OFFSET_X + 43, LOGO_OFFSET_Y + 190, 0, 0, (s16)(255.0f * var5), SCREEN_WRITE_TRANSLUCENT);
        }

        if (data_0 >= 2) {
            if (bss_8 <= 106.0f) {
                var5 = 1.0f - ((106.0f - bss_8) / 106.0f);
            } else {
                var5 = 1.0f - ((bss_8 - 319.0f) / 106.0f);
            }

            if (var5 < 0.0f) {
                var5 = 0.0f;
            } else if (var5 > 1.0f) {
                var5 = 1.0f;
            }

            //@recomp: reposition logo
            rcpScreenFullWrite(gdl, dTexN64Logo, LOGO_OFFSET_X + 43, LOGO_OFFSET_X + 190, 0, 0, (u32)(255.0f * var5) & 0xFF, SCREEN_WRITE_TRANSLUCENT);
        }
    }

    fontWindowDraw(gdl, NULL, NULL, 2);
    bss_5 -= 1;
    if (bss_5 < 0) {
        bss_5 = 0;
    }
}

#include "modding.h"
#include "recompconfig.h"
#include "recomputils.h"
#include "reasset.h"

#include "core/map.h"
#include "custom/dlls/SHbarrel.h"
#include "custom/dlls/SHbarrelcreator.h"
#include "custom/dlls/WCDialProjectileSwitch.h"
#include "custom/dlls/LODAnimator.h"
#include "custom_object_ids.h"
#include "custom_objsetups.h"
#include "custom_sound_ids.h"
#include "compression_util.h"
#include "common_objsetups.h"
#include "configs.h"
#include "custom_textable_ids.h"
#include "custom_gamebits.h"
#include "map_util.h"
#include "math_util.h"
#include "mod_common.h"
#include "object_util.h"
#include "objects/307_SeqDoor.h"
#include "objects/419_DFdockpoint.h"
#include "objects/427_DFLevelControl.h"
#include "objects/511_SHboulder.h"
#include "objects/779_WCLevelControl.h"
#include "objects/781_WCPressureSwitch.h"
#include "trigger_object_macros.h"

#include "PR/libaudio.h"
#include "PR/ultratypes.h"
#include "dlls/engine/29_gplay.h"
#include "dlls/engine/33_BaddieControl.h"
#include "dlls/engine/90_camstatic.h"
#include "dlls/objects/325_trigger.h"
#include "dlls/objects/420_DFlevelcontrol.h"
#include "dlls/objects/779_WCLevelControl.h"
#include "game/objects/object.h"
#include "game/objects/object_id.h"
#include "game/objects/setups/6_Collectable.h"
#include "game/objects/setups/9_EffectBox.h"
#include "game/objects/setups/35_TexScroll.h"
#include "game/objects/setups/51_Generic.h"
#include "game/objects/setups/55_Riverflow.h"
#include "game/objects/setups/71_LevelName.h"
#include "game/objects/setups/78_GroundAnimator.h"
#include "game/objects/setups/79_HitAnimator.h"
#include "game/objects/setups/82_VisAnimator.h"
#include "game/objects/setups/85_ProjectileTarget.h"
#include "game/objects/setups/88_UseObj.h"
#include "game/objects/setups/89_SeqObj.h"
#include "game/objects/setups/92_NWMultiSeq.h"
#include "game/objects/setups/100_EWTrobotpatrolB.h"
#include "game/objects/setups/103.h"
#include "game/objects/setups/108_MagicPlant.h"
#include "game/objects/setups/118_FXEmit.h"
#include "game/objects/setups/Trigger.h"
#include "game/gamebits.h"
#include "macros.h"
#include "sys/gfx/animseq.h"
#include "sys/curves.h"
#include "sys/pi.h"
#include "sys/map.h"
#include "sys/map_enums.h"
#include "sys/math.h"
#include "sys/memory.h"
#include "sys/objtype.h"

INCBIN(block351, "inc/blocks_0351_SHriver_rocky_waterfall.bin");
INCBIN(block358, "inc/blocks_0358_SH_reflection_pool.bin");
INCBIN(block362, "inc/blocks_0362_SH_Walled_City_gateway.bin");
INCBIN(block579, "inc/blocks_0579_SHwell_lily_pond_climb.bin");
INCBIN(block580, "inc/blocks_0580_SHwell_lily_pond_vines.bin");
INCBIN(block581, "inc/blocks_0581_SHwell_entrance.bin");
INCBIN(block582, "inc/blocks_0582_SHwell_stalactite_tunnels.bin");
INCBIN(block583, "inc/blocks_0583_SHwell_river_end.bin");
INCBIN(block718, "inc/blocks_0718_DIM1_river_crossing.bin");
INCBIN(block724, "inc/blocks_0724_DIM1_cannon_silo.bin");
INCBIN(block725, "inc/blocks_0725_DIM1_snowball_track_start.bin");
INCBIN(block989, "inc/blocks_0989_DBriver_waterfall_basin_1.bin");
INCBIN(hits989, "inc/hits_0989_DBriver_waterfall_basin_1.bin");
INCBIN(block995, "inc/blocks_0995_DBriver_bend_1.bin");
INCBIN(block994, "inc/blocks_0994_DBriver_waterfall_basin_2.bin");
INCBIN(block336, "inc/blocks_0336_DF_entrance_1_waterfall.bin");
INCBIN(block340, "inc/blocks_0340_DF_entrance_2_corner.bin");
INCBIN(block339, "inc/blocks_0339_DF_lower_falls_entrance.bin");
INCBIN(block338, "inc/blocks_0338_DF_lower_falls_cliff_face.bin");
INCBIN(block335, "inc/blocks_0335_DF_lower_falls_west.bin");
INCBIN(block334, "inc/blocks_0334_DF_lower_falls_foodbag_cave_entrance.bin");
INCBIN(block333, "inc/blocks_0333_DF_foodbag_cave.bin");
INCBIN(block331, "inc/blocks_0331_DF_middle_falls_cradle_station_1.bin");
INCBIN(block325, "inc/blocks_0325_DF_middle_falls_cradle_station_2.bin");
INCBIN(block329, "inc/blocks_0329_DF_middle_falls_cradle_station_3_and_turbine.bin");
INCBIN(block330, "inc/blocks_0330_DF_middle_falls_corner.bin");
INCBIN(block344, "inc/blocks_0344_DF_middle_falls_mole_cave_entrance.bin");
INCBIN(block326, "inc/blocks_0326_DF_mole_cave.bin");
INCBIN(block332, "inc/blocks_0332_DF_toxic_cave.bin");
INCBIN(block328, "inc/blocks_0328_DF_upper_falls.bin");
INCBIN(block324, "inc/blocks_0324_DF_upper_falls_rapids.bin");
INCBIN(block327, "inc/blocks_0327_DF_stalactite_cave.bin");
INCBIN(block322, "inc/blocks_0322_DF_demolition_cave.bin");
INCBIN(block319, "inc/blocks_0319_DF_whirlpool_cave.bin");
INCBIN(block323, "inc/blocks_0323_DF_upper_falls_shrine_exit_climb.bin");
INCBIN(block320, "inc/blocks_0320_DF_shrine_area_exit.bin");
INCBIN(block321, "inc/blocks_0321_DF_shrine_exterior.bin");
INCBIN(block343, "inc/blocks_0343_DF_shrine_interior.bin");
INCBIN(block337, "inc/blocks_0337_DF_tunnel_to_MMP.bin");
INCBIN(block341, "inc/blocks_0341_DF_BWC_exit_corner.bin");
INCBIN(block342, "inc/blocks_0342_DF_BWC_exit.bin");
INCBIN(block722, "inc/blocks_0722_DIM1_river_end.bin");
INCBIN(block597, "inc/blocks_0597_WC_approach_gateway_corridor.bin");
INCBIN(block599, "inc/blocks_0599_WC_jungle_door_area_ne.bin");
INCBIN(block600, "inc/blocks_0600_WC_jungle_door_area_se.bin");
INCBIN(block616, "inc/blocks_0616_WC_jungle_door_area_sw.bin");
INCBIN(block615, "inc/blocks_0615_WC_approach_cave_entrance.bin");
INCBIN(block607, "inc/blocks_0607_WC_approach_cave_exit.bin");
INCBIN(block606, "inc/blocks_0606_WC_approach_corridor_bend_to_obelisk.bin");
INCBIN(block598, "inc/blocks_0598_WC_approach_corridor_bend.bin");
INCBIN(block614, "inc/blocks_0614_WC_approach_obelisk.bin");
INCBIN(block601, "inc/blocks_0601_WC_central_temple_north_east.bin");
INCBIN(block602, "inc/blocks_0602_WC_central_temple_east.bin");
INCBIN(block608, "inc/blocks_0608_WC_jungle_door.bin");
INCBIN(block609, "inc/blocks_0609_WC_central_temple_north.bin");
INCBIN(block610, "inc/blocks_0610_WC_central_temple_middle.bin");
INCBIN(block611, "inc/blocks_0611_WC_central_temple_south.bin");
INCBIN(block612, "inc/blocks_0612_WC_central_temple_southmost.bin");
INCBIN(block617, "inc/blocks_0617_WC_central_temple_north_west.bin");
INCBIN(block618, "inc/blocks_0618_WC_central_temple_west.bin");
INCBIN(block619, "inc/blocks_0619_WC_central_temple_south_west.bin");
INCBIN(block625, "inc/blocks_0625_WC_moon_passageway.bin");
INCBIN(block630, "inc/blocks_0630_WC_moon_pushblock_puzzle.bin");
INCBIN(block594, "inc/blocks_0594_WC_sun_passageway.bin");
INCBIN(block589, "inc/blocks_0589_WC_sun_pushblock_puzzle.bin");
INCBIN(block590, "inc/blocks_0590_WC_sun_temple_entrance.bin");
INCBIN(block585, "inc/blocks_0585_WC_sun_temple_ne.bin");
INCBIN(block586, "inc/blocks_0586_WC_sun_temple_se.bin");
INCBIN(block591, "inc/blocks_0591_WC_sun_temple_sw.bin");
INCBIN(block635, "inc/blocks_0635_WC_sun_temple_dial_hall.bin");
INCBIN(block628, "inc/blocks_0628_WC_moon_temple_ne.bin");
INCBIN(block633, "inc/blocks_0633_WC_moon_temple_nw.bin");
INCBIN(block629, "inc/blocks_0629_WC_moon_temple_se.bin");
INCBIN(block634, "inc/blocks_0634_WC_moon_temple_sw.bin");
INCBIN(block636, "inc/blocks_0636_WC_moon_temple_dial_hall.bin");
INCBIN(block623, "inc/blocks_0623_WC_outskirts_1.bin");
INCBIN(block624, "inc/blocks_0624_WC_outskirts_2.bin");
INCBIN(block626, "inc/blocks_0626_WC_outskirts_3.bin");
INCBIN(block631, "inc/blocks_0631_WC_outskirts_4.bin");
INCBIN(block632, "inc/blocks_0632_WC_outskirts_5.bin");
INCBIN(block627, "inc/blocks_0627_WC_outskirts_6.bin");
INCBIN(block620, "inc/blocks_0620_WC_outskirts_7.bin");
INCBIN(block621, "inc/blocks_0621_WC_outskirts_8.bin");
INCBIN(block613, "inc/blocks_0613_WC_outskirts_9.bin");
INCBIN(block605, "inc/blocks_0605_WC_outskirts_10.bin");
INCBIN(block604, "inc/blocks_0604_WC_outskirts_11.bin");
INCBIN(block596, "inc/blocks_0596_WC_outskirts_12.bin");
INCBIN(block595, "inc/blocks_0595_WC_outskirts_13.bin");
INCBIN(block593, "inc/blocks_0593_WC_outskirts_14.bin");
INCBIN(block588, "inc/blocks_0588_WC_outskirts_15.bin");
INCBIN(block587, "inc/blocks_0587_WC_outskirts_16.bin");
INCBIN(block592, "inc/blocks_0592_WC_outskirts_17.bin");
INCBIN(block1086, "inc/blocks_1086_WC_boss_corner_sw.bin");
INCBIN(block1087, "inc/blocks_1087_WC_boss_west_corridor_south.bin");
INCBIN(block1088, "inc/blocks_1088_WC_boss_west_corridor_north.bin");
INCBIN(block1089, "inc/blocks_1089_WC_boss_corner_nw.bin");
INCBIN(block1093, "inc/blocks_1093_WC_boss_north_corridor_west.bin");
INCBIN(block1094, "inc/blocks_1094_WC_boss_south_corridor_east.bin");
INCBIN(block1098, "inc/blocks_1098_WC_boss_corner_se.bin");
INCBIN(block1099, "inc/blocks_1099_WC_boss_east_corridor_south.bin");
INCBIN(block1100, "inc/blocks_1100_WC_boss_east_corridor_north.bin");
INCBIN(block1101, "inc/blocks_1101_WC_boss_corner_ne.bin");
INCBIN(block207, "inc/blocks_0207_DFPT_top_lift_entrance.bin");
INCBIN(block772, "inc/blocks_0772_DFPT_bottom_central_hall.bin");
INCBIN(block651, "inc/blocks_0651_SC_discovery_falls_entrance_pond.bin");
INCBIN(block669, "inc/blocks_0669_CRF_dungeon_cells.bin");

INCBIN(tex0_kiosk_gold_key,             "inc/tex0_kiosk_gold_key.bin");
INCBIN(tex0_kiosk_silver_key,           "inc/tex0_kiosk_silver_key_custom.bin");
INCBIN(tex0_kiosk_firefly,              "inc/tex0_kiosk_firefly_custom.bin");
// INCBIN(tex0_kiosk_replay_disk,          "inc/tex0_kiosk_replay_disk_custom.bin");
INCBIN(tex0_custom_energy_egg,          "inc/tex0_energy_egg_custom.bin");
INCBIN(tex0_custom_energy_egg_moldy,    "inc/tex0_energy_egg_moldy_custom.bin");
INCBIN(tex0_kiosk_fox,                  "inc/tex0_kiosk_fox_icon_custom.bin");
INCBIN(tex0_0294_centred,               "inc/tex0_0294_centred.bin");

INCBIN(models_dimtent_burnt,      "inc/models_0886_DIMtent_burnt_opacity.bin");
INCBIN(objects_dimtent,           "inc/objects_0320_DIMTent.bin");

INCBIN(models_purple_mushroom,    "inc/models_purple_mushroom_recreation.bin");
INCBIN(modanim_purple_mushroom,   "inc/modanim_purple_mushroom_recreation.bin");
INCBIN(amap_purple_mushroom,      "inc/amap_purple_mushroom_recreation.bin");
INCBIN(objects_purple_mushroom,   "inc/objects_0571_SHrocketmushroo.bin");

INCBIN(objects_vampirebat,        "inc/objects_0053_VampireBat.bin");
INCBIN(objects_bwlog,             "inc/objects_0242_BWLog.bin");
INCBIN(objects_wcseqobject,       "inc/objects_0252_WCSeqObject.bin");
INCBIN(objects_wctemplebridge,    "inc/objects_0288_WCTempleBridge.bin");
INCBIN(objects_shseqobject,       "inc/objects_0561_SHseqobject.bin");
INCBIN(objects_shboulder,         "inc/objects_0583_SHboulder.bin");
INCBIN(objects_warppoint,         "inc/objects_1124_WarpPoint.bin");

INCBIN(objects_shbarrel,          "inc/objects_SHbarrel.bin");
INCBIN(objects_shbarrelcreator,   "inc/objects_SHbarrelcreator.bin");
INCBIN(objects_wcdialswitch,      "inc/objects_WCDialProjectileSwitch.bin");
INCBIN(objects_lodanimator,       "inc/objects_LODAnimator.bin");

INCBIN(models_dfpodium,           "inc/models_0252_DFpodium.bin");
INCBIN(models_dfpodiumswitch,     "inc/models_0253_DFpodiumswitch.bin");
INCBIN(models_wcsuntempledoor,    "inc/models_0938_WCSunTempleDoor.bin");
INCBIN(models_wcmoontempledoor,   "inc/models_0939_WCMoonTempleDoor.bin");
INCBIN(models_wcslabdoor,         "inc/models_0942_WCSlabDoor.bin");
INCBIN(models_wcbossdoor,         "inc/models_0943_WCBossDoor.bin");
INCBIN(models_wctemplebridgesun,  "inc/models_0969_WCTempleBridgeSun.bin");
INCBIN(models_wctemplebridgemoon, "inc/models_0970_WCTempleBridgeMoon.bin");
INCBIN(models_wcfloortile,        "inc/models_0974_WCFloorTile.bin");
INCBIN(models_wcsundoor,          "inc/models_0940_WCSunDoor.bin");
INCBIN(models_wcmoondoor,         "inc/models_0941_WCMoonDoor.bin");
INCBIN(models_wcgeneraldoor,      "inc/models_0959_WCGeneralDoor.bin");
INCBIN(models_wcsuntemplelift,    "inc/models_0957_WCSunTempleLift.bin");
INCBIN(models_wcmoontemplelift,   "inc/models_0958_WCMoonTempleLift.bin");
INCBIN(models_wcsuntempleswitch,  "inc/models_0964_WCSunTempleSwitch.bin");
INCBIN(models_dfpt_lift1,         "inc/models_0364_DFPLift1.bin");
INCBIN(models_shadowhunter,       "inc/models_0136_ShadowHunter_repaired.bin");
INCBIN(models_lightfoot_chief,    "inc/models_0202_LightFoot_Chief_repaired.bin");

#define BLOCKS_REPLACE_BASE(trkblk, trkblkBaseID, blockID, file) (reasset_blocks_set(trkblk, reasset_base_id(blockID - trkblkBaseID), REASSET_BASE_NAMESPACE, file, file##_end  - file))
#define MODELS_REPLACE_BASE(modelID, file) (reasset_models_set(reasset_base_id(modelID), REASSET_BASE_NAMESPACE, file, file##_end  - file))

#define OBJECT_GET_OBJSEQS(objDef) ((s16*)((u8*)objDef + (u32)objDef->pSeq))

#define INCFST(fileID, filename, ext) \
    INCBIN(fst_assets_##filename##_##ext, "assets/" #filename "."#ext); \
    reasset_fst_set_static(fileID, fst_assets_##filename##_##ext, fst_assets_##filename##_##ext##_end - fst_assets_##filename##_##ext);

static void music_patch(void);

REASSET_ON_FST_SET_LOW_PRIORITY void dinomod_on_reasset_fst_set(void) {
    INCFST(AMAP_BIN, AMAP, bin)
    INCFST(AMAP_TAB, AMAP, tab)

    INCFST(ANIM_BIN, ANIM, bin)
    INCFST(ANIM_TAB, ANIM, tab)

    INCFST(ANIMCURVES_BIN, ANIMCURVES, bin)
    INCFST(ANIMCURVES_TAB, ANIMCURVES, tab)

    INCFST(AUDIO_BIN, AUDIO, bin)
    music_patch();

    INCFST(BITTABLE_BIN, BITTABLE, bin)

    INCFST(BLOCKS_BIN, BLOCKS, bin)
    INCFST(BLOCKS_TAB, BLOCKS, tab)

    INCFST(CAMACTIONS_BIN, CAMACTIONS, bin)
    INCFST(ENVFXACT_BIN, ENVFXACT, bin)
    INCFST(FONTS_BIN, FONTS, bin)

    if (configs_GetGametextFlavour() == GAMETEXT_COSMETIC) {
        INCFST(GAMETEXT_BIN, GAMETEXT_cosmetic, bin)
        INCFST(GAMETEXT_TAB, GAMETEXT_cosmetic, tab)
    } else {
        INCFST(GAMETEXT_BIN, GAMETEXT, bin)
        INCFST(GAMETEXT_TAB, GAMETEXT, tab)
    }

    INCFST(GLOBALMAP_BIN, GLOBALMAP, bin)

    INCFST(HITS_BIN, HITS, bin)
    INCFST(HITS_TAB, HITS, tab)

    INCFST(LACTIONS_BIN, LACTIONS, bin)

    INCFST(MAPS_BIN, MAPS, bin)
    INCFST(MAPS_TAB, MAPS, tab)

    INCFST(MODANIM_BIN, MODANIM, bin)
    INCFST(MODANIM_TAB, MODANIM, tab)

    INCFST(MODELS_BIN, MODELS, bin)
    INCFST(MODELS_TAB, MODELS, tab)

    INCFST(MODLINES_BIN, MODLINES, bin)
    INCFST(MODLINES_TAB, MODLINES, tab)

    INCFST(MPEG_BIN, MPEG, bin)
    INCFST(MPEG_TAB, MPEG, tab)

    INCFST(MUSICACTIONS_BIN, MUSICACTIONS, bin)

    INCFST(OBJECTS_BIN, OBJECTS, bin)
    INCFST(OBJECTS_TAB, OBJECTS, tab)
    INCFST(OBJINDEX_BIN, OBJINDEX, bin)

    INCFST(OBJSEQ_BIN, OBJSEQ, bin)
    INCFST(OBJSEQ_TAB, OBJSEQ, tab)
    INCFST(OBJSEQ2CURVE_TAB, OBJSEQ2CURVE, tab)

    INCFST(TABLES_BIN, TABLES, bin)

    INCFST(TEX0_BIN, TEX0, bin)
    INCFST(TEX0_TAB, TEX0, tab)
    INCFST(TEX1_BIN, TEX1, bin)
    INCFST(TEX1_TAB, TEX1, tab)

    INCFST(WARPTAB_BIN, WARPTAB, bin)
}

s32 OBJ_SHbarrel = 1466;
s32 OBJ_SHbarrelcreator = 1467;
s32 OBJ_WCDialProjectileSwitch = 1469;
s32 OBJ_LODAnimator = 1470;

static ReAssetNamespace dinomodNs;

static ReAssetID shBarrelIndexID;
static ReAssetID shBarrelcreatorIndexID;
static ReAssetID wcDialProjectileSwitchIndexID;
static ReAssetID lodAnimatorIndexID;

static ReAssetID shCustomCurve2ID;
static ReAssetID shCustomCurve1ID;
static ReAssetID shCustomCurve3ID;
static ReAssetID shCustomCurve4ID;

s32 UID_SH_BurrowsSharpClaw = 0x10000;

static s32 UID_SH_CustomCurve1 = 0x1000000;
static s32 UID_SH_CustomCurve2 = 0x1000001;
static s32 UID_SH_CustomCurve3 = 0x1000002;
static s32 UID_SH_CustomCurve4 = 0x1000003;

REASSET_ON_INIT void dinomod_reasset_on_init(void) {
    dinomodNs = reasset_namespace("dinomod");

    shBarrelIndexID = reasset_id(dinomodNs, OBJ_SHbarrel);
    shBarrelcreatorIndexID = reasset_id(dinomodNs, OBJ_SHbarrelcreator);
    wcDialProjectileSwitchIndexID = reasset_id(dinomodNs, OBJ_WCDialProjectileSwitch);
    lodAnimatorIndexID = reasset_id(dinomodNs, OBJ_LODAnimator);

    shCustomCurve1ID = reasset_id(dinomodNs, UID_SH_CustomCurve1);
    shCustomCurve2ID = reasset_id(dinomodNs, UID_SH_CustomCurve2);
    shCustomCurve3ID = reasset_id(dinomodNs, UID_SH_CustomCurve3);
    shCustomCurve4ID = reasset_id(dinomodNs, UID_SH_CustomCurve4);
}

static void walled_city_additions(void) {
    ReAssetID walledCity = reasset_base_id(MAP_WALLED_CITY);

    // Add two FXEmit objects to enable in the moon temple aperture cutscene
    for (s32 i = 0; i < 2; i++) {
        FXEmit_Setup fxemit = {0};
        fxemit.base.objId = OBJ_FXEmit;
        fxemit.base.actExclusions1 = 0;
        fxemit.base.actExclusions2 = 0;
        fxemit.base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
        fxemit.base.fadeFlags = OBJSETUP_FADE_CAMERA;
        fxemit.base.mapObjGroup = 7;
        fxemit.base.fadeDistance = 50;

        // base off of WCApertureSymbol position
        fxemit.base.x = 3008.52490234375f;
        fxemit.base.y = -694.7548828125f;
        fxemit.base.z = -3690.62060546875f;
        
        switch (i) {
            case 0:
                fxemit.base.x += 0.0f;
                fxemit.base.y += -0.24524f;
                fxemit.base.z += 0.846679f;
                fxemit.id = 0x741; // Circular blue glow inside of aperture
                fxemit.fxRate = -5;
                fxemit.yawSpeed = 0;
                break;
            case 1:
                fxemit.base.x += -0.266602f;
                fxemit.base.y += -1.635926f - 9.0f;
                fxemit.base.z += 0.492187f + -70.0f;
                fxemit.id = 0x25A; // Blue beams
                fxemit.fxRate = -1;
                fxemit.yawSpeed = 0;
                break;
        }

        fxemit.activationRange = 0;
        fxemit.bank = 0;
        fxemit.toggleGamebit = 0x848; // Active during the aperture cutscene
        fxemit.disableGamebit = -1;
        fxemit.roll = 0;
        fxemit.pitch = 0;
        fxemit.yaw = 0;
        fxemit.rollSpeed = 0;
        fxemit.pitchSpeed = 0;
        fxemit.flagConfig = 0;
        fxemit.interval = 0;
        fxemit.intervalSoundID = 0;

        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &fxemit, sizeof(fxemit));
    }

    //Add a HitAnimator to ensure ledge grab HITS aren't active until WCSlabDoor moves out of the way
    {
        HitAnimator_Setup hitAnimator = {
            .base = {
                .objId = OBJ_HitAnimator,
                .actExclusions1 = 0,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 32,
                .fadeDistance = 32,
                .x = 959,
                .y = -858,
                .z = -5601
            },
            .mode = HitAnimator_Mode_HITS, //HITS line switched on when gamebit set
            .gamebitActivate = 0x7F8, //WCSlabDoor open
            .hitsAnimatorID = 8 //tag for the ledge grab line
        };

        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitAnimator, sizeof(hitAnimator));
    }
}

static void walled_city_modifications(void) {
    ReAssetID walledCity = reasset_base_id(MAP_WALLED_CITY);
    ReAssetID wcBossRoom = reasset_base_id(MAP_BOSS_KLANADACK);
    ReAssetID wcTrkblk = reasset_base_id(20);
    ReAssetID ktTrkblk = reasset_base_id(53);
    int wcBlocksBase = 585;
    int ktBlocksBase = 1086;

    //MAPS - VisGrid
    {
        VisGridCellROM* gridA1 = reasset_maps_get_grid_a1(walledCity, NULL);
        VisGridCellROM* gridA2 = reasset_maps_get_grid_a2(walledCity, NULL);

        //See a little of the end of the outskirts through its exit onto the Jungle Door area,
        //so it doesn't immediately vanish as you're crossing its threshold
        //(TODO: revisit and refine this area's visibility a bit more)
        {
            u32 cellIdx = VISGRID_CELL_IDX(walledCity, 3, 5);
            VISGRID_SET_CELL_RANGE_PAIRED(0, &gridA1[cellIdx], &gridA2[cellIdx], 6, 7, 7, 7);
        }
    }

    //Approach
    {
        //BLOCKS
        {
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 597, block597); //Corridor: Fix UV and colour discontinuity where SH and WC meet
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 598, block598); //Corridor bend: Minor UV edits/optimisation
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 606, block606); //Corridor bend to obelisk: Fix gaps/discontinuities in tree border, repair nonmanifold geometry
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 614, block614); //Obelisk: Fix single-sided tree, gaps in tree border, improve glitchy collision around jutting root
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 615, block615); //Cave entrance: fix gap in ceiling, clean up UVs
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 607, block607); //Cave exit: clean up UVs
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 599, block599); //Jungle Door exterior NE: fix gap in trees, clean up UVs
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 600, block600); //Jungle Door exterior SE: clean up exit of outskirts
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 616, block616); //Jungle Door exterior SW: clean up UVs, Tricky dig spot
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 608, block608); //Jungle Door: Blend between exterior and interior of WC
        }

        //Add new TriggerPlanes
        {
            //Obelisk Archway
            {
                Trigger_Setup plane = {
                    .base = {
                        .objId = OBJ_TriggerPlane,
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = 50,
                        .fadeDistance = 50,
                        .x = 1285.444,
                        .y = -733.000,
                        .z = -2237.867
                    },
                    .rotationY = TRIGGER_YAW(270),
                    .sizeX = TRIGGER_SCALE(0.841),
                    .sizeY = 0x10,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = NO_GAMEBIT,
                    .bitFlagID = NO_GAMEBIT
                };
                DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Approach_Cave_Entrance, &plane, 0, 1); //Load/unload cave entrance objects
                reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &plane, sizeof(plane));
            }

            //Cave entrance
            {
                Trigger_Setup plane = {
                    .base = {
                        .objId = OBJ_TriggerPlane,
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = 50,
                        .fadeDistance = 50,
                        .x = 1701.000,
                        .y = -785.008,
                        .z = -2469.848
                    },
                    .rotationY = 0,
                    .sizeX = TRIGGER_SCALE(1.2),
                    .sizeY = 0x10,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = NO_GAMEBIT,
                    .bitFlagID = NO_GAMEBIT
                };
                DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Approach_Cave_Exit, &plane, 0, 1); //Load/unload cave exit objects
                reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &plane, sizeof(plane));
            }

            //Cave exit
            {
                Trigger_Setup plane = {
                    .base = {
                        .objId = OBJ_TriggerPlane,
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = 100,
                        .fadeDistance = 100,
                        .x = 772.980,
                        .y = -881.985,
                        .z = -2979.903
                    },
                    .rotationY = 0,
                    .sizeX = TRIGGER_SCALE(1.42),
                    .sizeY = 0x10,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = NO_GAMEBIT,
                    .bitFlagID = NO_GAMEBIT
                };
                DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_OBJGROUP_Approach_Cave_Entrance, &plane, 0, 1); //Load/unload cave entrance objects
                DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Jungle_Door_Area, &plane, 2, 3); //Load/unload Jungle Door area objects
                DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup5_Central_Temple, &plane, 4, 5); //Load/unload central temple objects
                reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &plane, sizeof(plane));
            }

            //Jungle Door
            {
                Trigger_Setup plane = {
                    .base = {
                        .objId = OBJ_TriggerPlane,
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = 100,
                        .fadeDistance = 100,
                        .x = 960.000,
                        .y = -874.000,
                        .z = -3840.000
                    },
                    .rotationY = 0,
                    .sizeX = TRIGGER_SCALE(3.1),
                    .sizeY = 0x10,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = NO_GAMEBIT,
                    .bitFlagID = NO_GAMEBIT
                };
                DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_OBJGROUP_Approach_Cave_Exit, &plane, 0, 1); //Load/unload cave exit objects
                DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_OBJGROUP_Jungle_Door_Area, &plane, 2, 3); //Load/unload Jungle Door area objects
                DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Moon_Passageway_Door, &plane, 4, 5); //Load/unload Moon Passageway Door
                DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Sun_Passageway_Door, &plane, 6, 7);  //Load/unload Sun Passageway Door
                reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &plane, sizeof(plane));
            }

            //Outskirts entrance
            {
                Trigger_Setup plane = {
                    .base = {
                        .objId = OBJ_TriggerPlane,
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = 50,
                        .fadeDistance = 50,
                        .x = 1920.000,
                        .y = -862.000,
                        .z = -3323.000
                    },
                    .rotationY = TRIGGER_YAW(270),
                    .sizeX = TRIGGER_SCALE(0.97),
                    .sizeY = 0x10,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = NO_GAMEBIT,
                    .bitFlagID = NO_GAMEBIT
                };
                DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_OBJGROUP_Approach_Cave_Exit, &plane, 0, 1); //Load/unload cave exit objects
                DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_OBJGROUP_Jungle_Door_Area, &plane, 2, 3); //Load/unload Jungle Door area objects
                DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_ObjGroup5_Central_Temple, &plane, 4, 5); //Load/unload central temple objects
                DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Outskirts, &plane, 6, 7); //Load/unload outskirts objects
                reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &plane, sizeof(plane));
            }

            //Outskirts exit (load/unload cave exit objects)
            {
                Trigger_Setup plane = {
                    .base = {
                        .objId = OBJ_TriggerPlane,
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = 60,
                        .fadeDistance = 60,
                        .x = 0,
                        .y = -771.000,
                        .z = -3472.000
                    },
                    .rotationY = TRIGGER_YAW(270),
                    .sizeX = TRIGGER_SCALE(0.97),
                    .sizeY = 0x10,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = NO_GAMEBIT,
                    .bitFlagID = NO_GAMEBIT
                };
                DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Approach_Cave_Exit, &plane, 0, 1); //Load/unload cave exit objects
                DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Jungle_Door_Area, &plane, 2, 3); //Load/unload Jungle Door area objects
                DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup5_Central_Temple, &plane, 4, 5); //Load/unload central temple objects
                DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_OBJGROUP_Outskirts, &plane, 6, 7); //Load/unload outskirts objects
                reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &plane, sizeof(plane));
            }
        }

        //Add subtle animation to the caves' light beams
        {
            TexScroll_Setup texScrollData[] = {
                { COORDS_SETUP(1593, -693, -2772), .base.mapObjGroup = WC_OBJGROUP_Approach_Cave_Entrance },
                { COORDS_SETUP(919,  -693, -2699), .base.mapObjGroup = WC_OBJGROUP_Approach_Cave_Exit },
            };

            for (u32 i = 0; i < ARRAYCOUNT(texScrollData); i++) {
                TexScroll_Setup* scroll = &texScrollData[i];
                scroll->base.objId = OBJ_texscroll;
                scroll->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                scroll->base.fadeFlags = OBJSETUP_FADE_CAMERA;
                scroll->base.fadeDistance = 255;
                scroll->textureIndex = 58;
                scroll->uSpeedA = 2;
                scroll->gamebitActivate = NO_GAMEBIT;
                reasset_map_objects_set(walledCity, 
                    reasset_auto_id(dinomodNs), scroll, sizeof(TexScroll_Setup)
                );
            }
        }

        // Walk group fixes
        {
            CurveSetup* curve;

            curve = GET_MAPS_OBJECT(walledCity, 0x4108A); // tunnel on path from sh to wc
            curve->unk1A = 26;
            curve = GET_MAPS_OBJECT(walledCity, 0x4108B); // tunnel on path from sh to wc
            curve->unk1A = 24;
            curve = GET_MAPS_OBJECT(walledCity, 0x4108C); // tunnel on path from sh to wc
            curve->unk1A = 16;
        }

        // Tricky curve fixes
        {
            CurveSetup* curve;

            // Add missing links between tricky curves and walk groups. Not sure why these are missing
            curve = GET_MAPS_OBJECT(walledCity, 0x40F03);
            curve->base_type24.linkWalkGroups[0] = 179;
            curve->base_type24.linkWalkGroups[1] = 178;
            curve = GET_MAPS_OBJECT(walledCity, 0x40F02);
            curve->base_type24.linkWalkGroups[0] = 180;
            curve->base_type24.linkWalkGroups[1] = 179;
            curve = GET_MAPS_OBJECT(walledCity, 0x40EFD);
            curve->base_type24.linkWalkGroups[0] = 181;
            curve->base_type24.linkWalkGroups[1] = 180;
            curve = GET_MAPS_OBJECT(walledCity, 0x40EFB);
            curve->base_type24.linkWalkGroups[0] = 182;
            curve->base_type24.linkWalkGroups[1] = 181;
            curve = GET_MAPS_OBJECT(walledCity, 0x40EF8);
            curve->base_type24.linkWalkGroups[0] = 183;
            curve->base_type24.linkWalkGroups[1] = 182;
            curve = GET_MAPS_OBJECT(walledCity, 0x40EF6);
            curve->base_type24.linkWalkGroups[0] = 184;
            curve->base_type24.linkWalkGroups[1] = 183;
            curve = GET_MAPS_OBJECT(walledCity, 0x40EE9);
            curve->base_type24.linkWalkGroups[0] = 185;
            curve->base_type24.linkWalkGroups[1] = 184;
            curve = GET_MAPS_OBJECT(walledCity, 0x40EE8);
            curve->base_type24.linkWalkGroups[0] = 185;
            curve->base_type24.linkWalkGroups[1] = 186;
            curve = GET_MAPS_OBJECT(walledCity, 0x40EE7);
            curve->base_type24.linkWalkGroups[0] = 187;
            curve->base_type24.linkWalkGroups[1] = 186;
            curve = GET_MAPS_OBJECT(walledCity, 0x40EE6);
            curve->base_type24.linkWalkGroups[0] = 188; // this link is broken, the linked curve doesn't seem to exist
            curve->base_type24.linkWalkGroups[1] = 187;
        }
    }

    //Jungle Door area
    {
        //Move mushrooms into objectGroup (so they're not constantly loaded)
        {
            u32 mushroomUIDs[] = {
                0x41111,
                0x41112,
                0x41114,
                0x41115
            };

            for (u32 i = 0; i < ARRAYCOUNT(mushroomUIDs); i++) {
                ObjSetup* mushroom = GET_MAPS_OBJECT(walledCity, mushroomUIDs[i]);
                mushroom->loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                mushroom->mapObjGroup = WC_OBJGROUP_Jungle_Door_Area;
            }
        }

        //Add levers
        {
            UseObj_Setup levers[] = {
                { COORDS_SETUP(1718.522, -597.755, -3775.0), .gamebitUsed = DINOMOD_BIT_964_WC_Jungle_Door_Lever_Moon },
                { COORDS_SETUP(201.478,  -597.755, -3775.0), .gamebitUsed = DINOMOD_BIT_965_WC_Jungle_Door_Lever_Sun }
            };

            for (u32 i = 0; i < ARRAYCOUNT(levers); i++) {
                UseObj_Setup* lever = &levers[i];
                lever->base.objId = OBJ_DIMLever;
                lever->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                lever->base.fadeFlags = OBJSETUP_FADE_CAMERA;
                lever->base.fadeDistance = 255;
                lever->base.mapObjGroup = WC_OBJGROUP_Jungle_Door_Area;
                lever->flags = USEOBJ_SeqControlsUsedBit | USEOBJ_DisableAfterUse | USEOBJ_NoTargetingWhenDisabled;
                lever->gamebitRequiredItem = NO_GAMEBIT;
                lever->gamebitEnabled = NO_GAMEBIT;
                lever->replayStartTime = 155;

                reasset_map_objects_set(walledCity, 
                    reasset_auto_id(dinomodNs), lever, sizeof(UseObj_Setup)
                );
            }
        }

        //Add ladder
        {
            typedef struct {
                ObjSetup base;
                s8 yaw;
                s8 modelIdx;        //Which ladder model to use
                s16 raisedOffsetY;  //When raised, the ladder starts off this far above its base position
                s16 unused1C;
                s16 gamebitRaise;   //Ladder rises up by sequence when this gamebit is set (exclusive to `VFP_Ladders2`)
                s16 gamebitFall;    //Ladder starts falling when this gamebit is set
            } Fall_Ladders_Setup;

            Fall_Ladders_Setup ladder = {
                .base = {
                    .objId = OBJ_Fall_Ladders,
                    .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .fadeDistance = FADE_DISTANCE(640),
                    .mapObjGroup = WC_OBJGROUP_Jungle_Door_Area
                },
                COORDS_SETUP(1331, -695, -3752.859),
                .raisedOffsetY = 104,
                .gamebitFall = DINOMOD_BIT_964_WC_Jungle_Door_Lever_Moon
            };
            reasset_map_objects_set(walledCity, 
                reasset_auto_id(dinomodNs), &ladder, sizeof(Fall_Ladders_Setup)
            );
        }

        //Add ladder HitAnimators
        {
            HitAnimator_Setup hitAnims[] = {
                { COORDS_SETUP(1346, -766, -3752.859), .hitsAnimatorID = 0xE,   .mode = HITANIMATOR_MODE_HITS_ON },
                { COORDS_SETUP(1346, -738, -3752.859), .blocksAnimatorID = 0xE, .mode = HITANIMATOR_MODE_SHAPE_ON }
            };

            for (u32 i = 0; i < ARRAYCOUNT(hitAnims); i++) {
                HitAnimator_Setup* hitAnim = &hitAnims[i];
                hitAnim->base.objId = OBJ_HitAnimator;
                hitAnim->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                hitAnim->base.fadeFlags = OBJSETUP_FADE_CAMERA;
                hitAnim->base.fadeDistance = FADE_DISTANCE(50);
                hitAnim->base.mapObjGroup = WC_OBJGROUP_Jungle_Door_Area;
                hitAnim->gamebitActivate = DINOMOD_BIT_964_WC_Jungle_Door_Lever_Moon;
                
                reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), hitAnim, sizeof(HitAnimator_Setup));
            }
        }

        //Add camera triggers to the ladder
        {
            Trigger_Setup camTrigs[] = {
                { .base.objId = OBJ_TriggerPoint, COORDS_SETUP(1331, -766, -3752.859), 
                    .sizeX = 26, .sizeY = 100, .sizeZ = 100,
                    .commands = {
                        {
                            .condition = CMD_COND_IN | CMD_COND_RE_ENTER,
                            .id = TRG_CMD_CAMERA_ACTION,
                            .paramCombined = 98
                        },
                        {
                            .condition = CMD_COND_OUT | CMD_COND_RE_EXIT,
                            .id = TRG_CMD_CAMERA_ACTION,
                            .paramCombined = 1
                        },
                    }
                },
                { .base.objId = OBJ_TriggerPlane, COORDS_SETUP(1346, -766, -3752.859), 
                    .sizeX = TRIGGER_SCALE(0.1875), .sizeY = 0x10, .sizeZ = 0x10, 
                    .rotationX = DEGREES_TO_ANGLE8(270), .rotationY = TRIGGER_YAW(90), 
                    .commands = {
                        {
                            .condition = CMD_COND_IN | CMD_COND_RE_ENTER,
                            .id = TRG_CMD_CAMERA_ACTION,
                            .paramCombined = 98
                        },
                    }
                }
            };

            for (u32 i = 0; i < ARRAYCOUNT(camTrigs); i++) {
                Trigger_Setup* camTrig = &camTrigs[i];
                camTrig->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                camTrig->base.fadeFlags = OBJSETUP_FADE_CAMERA;
                camTrig->base.fadeDistance = FADE_DISTANCE(50);
                camTrig->base.mapObjGroup = WC_OBJGROUP_Jungle_Door_Area;
                camTrig->conditionBitFlagIDs[0] = DINOMOD_BIT_964_WC_Jungle_Door_Lever_Moon;
                camTrig->bitFlagID = NO_GAMEBIT;
                
                reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), camTrig, sizeof(Trigger_Setup));
            }
        }

        //Add TriggerCylinders to the upper climb spots, bringing the camera closer
        //(so the camera doesn't get caught awkwardly under the nearby wooden platform)
        {
            //Moon Side
            {
                Trigger_Setup cylinder = {
                    .base = {
                        .objId = OBJ_TriggerCylinder,
                        .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .mapObjGroup = WC_OBJGROUP_Jungle_Door_Area,
                        .fadeDistance = FADE_DISTANCE(160),
                    },
                    COORDS_SETUP(1600, -728, -3715),
                    .sizeX = 22,
                    .sizeY = 93 * 2,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = NO_GAMEBIT,
                    .bitFlagID = NO_GAMEBIT
                };
                ENTER_GAMEBIT(DINOMOD_BIT_96C_CamClimb_Closer, TRUE, &cylinder, 0); //Use closer CamClimb
                EXIT_GAMEBIT(DINOMOD_BIT_96C_CamClimb_Closer, FALSE, &cylinder, 1); //Use regular CamClimb
                reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &cylinder, sizeof(cylinder));
            }

            //Sun Side
            {
                Trigger_Setup cylinder = {
                    .base = {
                        .objId = OBJ_TriggerCylinder,
                        .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .mapObjGroup = WC_OBJGROUP_Jungle_Door_Area,
                        .fadeDistance = FADE_DISTANCE(160),
                    },
                    COORDS_SETUP(320, -728, -3715),
                    .sizeX = 22,
                    .sizeY = 93 * 2,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = NO_GAMEBIT,
                    .bitFlagID = NO_GAMEBIT
                };
                ENTER_GAMEBIT(DINOMOD_BIT_96C_CamClimb_Closer, TRUE, &cylinder, 0); //Use closer CamClimb
                EXIT_GAMEBIT(DINOMOD_BIT_96C_CamClimb_Closer, FALSE, &cylinder, 1); //Use regular CamClimb
                reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &cylinder, sizeof(cylinder));
            }
        }

        //Add door HitAnimators
        {
            #define ANIMATORID_LATCH_W 1
            #define ANIMATORID_LATCH_E 2
            #define ANIMATORID_BAR 3
            #define ANIMATORID_DOOR_CLOSED 4
            #define ANIMATORID_DOOR_OPEN 5
            #define ANIMATORID_DOOR_OPEN_HITS 6

            #define BIT_MOON DINOMOD_BIT_964_WC_Jungle_Door_Lever_Moon
            #define BIT_SUN DINOMOD_BIT_965_WC_Jungle_Door_Lever_Sun
            #define BIT_DOOR DINOMOD_BIT_96A_WC_Jungle_Door_Open

            HitAnimator_Setup hitAnims[] = {
                { COORDS_SETUP(960, -758, -3593), .blocksAnimatorID = ANIMATORID_DOOR_CLOSED,  .gamebitActivate = BIT_SUN,  .mode = HITANIMATOR_MODE_SHAPE_OFF },
                { COORDS_SETUP(960, -748, -3593), .blocksAnimatorID = ANIMATORID_DOOR_OPEN,    .gamebitActivate = BIT_SUN,  .mode = HITANIMATOR_MODE_SHAPE_ON },
 
                { COORDS_SETUP(960, -718, -3593), .hitsAnimatorID = ANIMATORID_DOOR_CLOSED,    .gamebitActivate = BIT_SUN,  .mode = HITANIMATOR_MODE_HITS_OFF },
                { COORDS_SETUP(960, -708, -3593), .hitsAnimatorID = ANIMATORID_DOOR_OPEN_HITS, .gamebitActivate = BIT_DOOR, .mode = HITANIMATOR_MODE_HITS_ON },
            };

            for (u32 i = 0; i < ARRAYCOUNT(hitAnims); i++) {
                HitAnimator_Setup* hitAnim = &hitAnims[i];
                hitAnim->base.objId = OBJ_HitAnimator;
                hitAnim->base.loadFlags = OBJSETUP_LOAD_LEVEL;
                hitAnim->base.fadeFlags = OBJSETUP_FADE_CAMERA;
                hitAnim->base.fadeDistance = FADE_DISTANCE(1000);
                hitAnim->base.loadDistance = 0xFF;
                
                reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), hitAnim, sizeof(HitAnimator_Setup));
            }
        }

        //Add LevelName
        {
            LevelName_Setup wc = {
                .base = {
                    .objId = OBJ_LevelName,
                    .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .fadeDistance = 50,
                    .mapObjGroup = WC_OBJGROUP_Jungle_Door_Area
                },
                COORDS_SETUP(960, -748, -3593),
                .activationRadius = 100,
                .textID = 715,
                .gamebitShown = BIT_ALWAYS_1 //Shown by sequence message instead
            };

            reasset_map_objects_set(walledCity, 
                reasset_auto_id(dinomodNs), &wc, sizeof(wc)
            );
        }

        //Add FXEmits
        {
            ReAssetID uID;
            
            FXEmit_Setup dustFx[] = {
                {COORDS_SETUP(738.713, -874, -3683.846)},
                {COORDS_SETUP(1180.286, -874, -3683.846)},
            };

            for (u32 i = 0; i < 2; i++) {
                FXEmit_Setup* fx = &dustFx[i];
                fx->base.objId = OBJ_FXEmit;
                fx->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                fx->base.fadeFlags = OBJSETUP_FADE_CAMERA;
                fx->base.mapObjGroup = WC_OBJGROUP_Jungle_Door_FXEmits;
                fx->base.fadeDistance = 50;
                fx->activationRange = 0;
                fx->bank = 0;
                fx->id = 0xD4;
                fx->fxRate = -2;
                fx->toggleGamebit = DINOMOD_BIT_965_WC_Jungle_Door_Lever_Sun;
                fx->disableGamebit = DINOMOD_BIT_96A_WC_Jungle_Door_Open;

                reasset_map_objects_set(walledCity, 
                    reasset_auto_id(dinomodNs), fx, sizeof(FXEmit_Setup));
            }
        }

        //Add extra seq to WCSeqObject
        {
            ReAssetID objects_wcseqobject_id = reasset_base_id(252); //OBJ_WCSeqObject
            reasset_objects_set(objects_wcseqobject_id, REASSET_BASE_NAMESPACE, objects_wcseqobject, objects_wcseqobject_end - objects_wcseqobject);
        }

        //Add WCSeqObject
        {
            SeqObj_Setup doorSeq = {
                .base = {
                    .objId = OBJ_WCSeqObject,
                    .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .fadeDistance = 50,
                    .mapObjGroup = WC_OBJGROUP_Jungle_Door_Area
                },
                COORDS_SETUP(960, -874, -3750),
                .gamebitPlay = DINOMOD_BIT_965_WC_Jungle_Door_Lever_Sun,
                .gamebitHasPlayed = DINOMOD_BIT_96A_WC_Jungle_Door_Open,
                .seqIndex = 14,
                .playbackOptions = SEQOBJ_OPTIONS_AutoHasPlayed_Set_After_Sequence
            };

            reasset_map_objects_set(walledCity, 
                reasset_auto_id(dinomodNs), &doorSeq, sizeof(doorSeq)
            );
        }

        //Edit the Sideload in front of King EarthWalker, so Tricky can't load in behind the door while it's still closed
        {
            SideLoad_Setup* sideLoad = GET_MAPS_OBJECT(walledCity, 0x40f24);
            sideLoad->gamebitUnlocked = DINOMOD_BIT_96A_WC_Jungle_Door_Open;
        }

        // Walk group fixes/patches
        {
            CurveSetup* curve;

            curve = GET_MAPS_OBJECT(walledCity, 0x4108E); // right-side group
            curve->unk1A = 16;
            // setup patch group with left-side
            curve->links[0] = 0x4108D;
            curve->type26.unk34[0][0] = 3;
            curve->type26.unk34[0][1] = -43;
            curve->type26.unk34[0][2] = -15;
            curve->type26.unk34[0][3] = 36;

            curve = GET_MAPS_OBJECT(walledCity, 0x4108D); // left-side group
            // setup patch group with right-side
            curve->links[0] = 0x4108E;
            curve->type26.unk34[0][0] = 37;
            curve->type26.unk34[0][1] = 63;
            curve->type26.unk34[0][2] = 14;
            curve->type26.unk34[0][3] = -41;
        }

        // Tricky curve fixes
        {
            CurveSetup* curve;

            // Add missing links between tricky curves and walk groups. Not sure why these are missing
            curve = GET_MAPS_OBJECT(walledCity, 0x40F0F);
            curve->base_type24.linkWalkGroups[1] = 176;
            curve->type24.activeBit = DINOMOD_BIT_96A_WC_Jungle_Door_Open; // also disable the node under the door until it's open
            curve = GET_MAPS_OBJECT(walledCity, 0x40F05);
            curve->base_type24.linkWalkGroups[0] = 178;
            curve->base_type24.linkWalkGroups[1] = 177;
            curve = GET_MAPS_OBJECT(walledCity, 0x40F0B);
            curve->base_type24.linkWalkGroups[0] = 176;
            curve->base_type24.linkWalkGroups[1] = 177;
            curve = GET_MAPS_OBJECT(walledCity, 0x40F0D);
            curve->base_type24.linkWalkGroups[0] = 176;
            curve->base_type24.linkWalkGroups[1] = 177;
        }
    }

    //Act 1
    {
        //BLOCKS - Central Temple
        {
            /* 
                - Fix gaps in the temple's Moon/Sun Door entrances
                - UV/terrain issues in the tunnels to the beacons
                - Decals for the tunnel's lasers
                - Prevent Tricky from falling into the pits below the beacons
                - Prevent Tricky from falling into the pits below the RedEye statues
                - Collision, UV, and double-sided face fixes around tree border
            */
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 601, block601); //NE: Prevent Tricky falling into pit below Sun Beacon
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 602, block602); //E: Fix UV/terrain issues in Sun Beacon tunnel, laser decals, add passageway LOD
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 609, block609); //N: Fix UVs on ceiling of King EarthWalker's cage room
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 610, block610); //Middle: Fix gaps in temple's Moon/Sun door entrances, beacon tunnel UV fixes, stop Tricky falling below RedEye statues
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 611, block611); //S: Fix a small gap between WCSlabDoor and its surroundings
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 612, block612); //Southmost: Fix seams and missing collision on tree border
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 617, block617); //NW: Fix stretched UVs on top of the wall beside the tree border
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 618, block618); //W: Fix UV/terrain issues in Moon Beacon tunnel, laser decals, add passageway LOD
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 619, block619); //SW: Prevent Tricky falling into pit below Moon Beacon
        }

        //WCCageDoor (Fix the door playing a sound from far away as you approach Walled City)
        {
            SeqDoor_Setup* cageDoor = reasset_map_objects_get(walledCity, 
                reasset_base_id(0x411B0), NULL);
            cageDoor->gamebitOpenA = NO_GAMEBIT;
            cageDoor->gamebitRestoreState = BIT_WC_King_EarthWalker_Cage_Opened;
            cageDoor->options = SeqDoor_OPTION_1_Delay_Play_Until_Gamebit_Set | 
                                SeqDoor_OPTION_2_Unload_If_Already_Open | 
                                SeqDoor_OPTION_4_Unload_At_End_of_Sequence;
        }

        //WCPressureSwitch
        {
            // Moon
            {
                //MAPS - Restore Moon switch's model, store Beacon Lit gamebit
                {
                    WCPressureSwitch_Setup* pSwitch = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x411b6), NULL);
                    pSwitch->modelIdx = 1;
                    pSwitch->gamebitFinished = BIT_WC_Moon_Beacon_Lit;
                    pSwitch->gamebitPlayerOnSwitch = DINOMOD_BIT_92E_WC_Player_on_Moon_Pressure_Switch;
                }
            }

            // Sun
            {
                //MAPS - Store Beacon Lit gamebit
                {
                    WCPressureSwitch_Setup* pSwitch = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x411b3), NULL);
                    pSwitch->gamebitFinished = BIT_WC_Sun_Beacon_Lit;
                    pSwitch->gamebitPlayerOnSwitch = DINOMOD_BIT_92F_WC_Player_on_Sun_Pressure_Switch;
                }
            }
        }

        //WCSunTempleDoor/WCMoonTempleDoor (Fix gaps between the doors and the temple entrances)
        {
            typedef struct {
                ObjSetup base;
                s8 yaw;
                s8 mode;
                s16 offIntervalDuration;
                s16 firingDuration;
                s16 gamebitEnabled;
            } WCSunTempleLaser_Setup;

            // Moon
            {
                //MAPS - Align the door exactly with the temple entrance, and add custom settings
                {
                    SeqDoor_Setup* moonDoor = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x411b4), NULL);
                    moonDoor->base.x = 1280;
                    moonDoor->base.y = -682;
                    moonDoor->base.z = -4800;

                    //Don't close on top of the player/sidekick
                    moonDoor->options = SeqDoor_OPTION_10_Wait_While_Player_Nearby | SeqDoor_OPTION_20_Wait_While_Sidekick_Nearby | SeqDoor_OPTION_40_3D_Nearby_Check;
                    moonDoor->range = 64;
                }

                //MODELS - Fix gaps
                {
                    MODELS_REPLACE_BASE(939, models_wcmoontempledoor);
                }

                //OBJECTS - Use a modified ObjSeq (Sink down instead of up, to avoid sticking up nonsensically through the next tier's walkway)
                {
                    ObjDef* moonTempleDoorDef = reasset_objects_get(reasset_base_id(257), NULL);
                    s16* seq = OBJECT_GET_OBJSEQS(moonTempleDoorDef);
                    seq[0] = 0x450;
                }

                //MAPS - Align the Moon Beacon tunnel's lasers exactly with the wall tiles
                //       (so it's easier to predict where they'll appear)
                {
                    WCSunTempleLaser_Setup* laser;
                    
                    laser = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x4186a), NULL);
                    laser->base.x = 1528.388;
                    laser->base.y = -939.75;
                    laser->base.z = -4900.0;
                    laser->yaw = DEGREES_TO_ANGLE8(180);

                    laser = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x41b51), NULL);
                    laser->base.x = 1693.126;
                    laser->base.y = -939.75;
                    laser->base.z = -4900.0;
                    laser->yaw = DEGREES_TO_ANGLE8(180);
                    //Put this laser into the same objectGroup as its peers 
                    //(for some reason it wasn't in an objectGroup before, unlike all the other beacon tunnel lasers)
                    laser->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                    laser->base.mapObjGroup = 1;

                    laser = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x4186b), NULL);
                    laser->base.x = 1834.060;
                    laser->base.y = -939.75;
                    laser->base.z = -4900.0;
                    laser->yaw = DEGREES_TO_ANGLE8(180);
                }
            }

            // Sun
            {
                //MAPS - Align the door exactly with the temple entrance, and add custom settings
                {
                    SeqDoor_Setup* sunDoor = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x411b1), NULL);
                    sunDoor->base.x = 640;
                    sunDoor->base.y = -682;
                    sunDoor->base.z = -4799;

                    //Don't close on top of the player/sidekick
                    sunDoor->options = SeqDoor_OPTION_10_Wait_While_Player_Nearby | SeqDoor_OPTION_20_Wait_While_Sidekick_Nearby | SeqDoor_OPTION_40_3D_Nearby_Check;
                    sunDoor->range = 64;
                }

                //MODELS - Fix gaps, draw underside (since this door moves up instead of down)
                {
                    MODELS_REPLACE_BASE(938, models_wcsuntempledoor);
                }

                //MAPS - Align the Sun Beacon tunnel's lasers exactly with the wall tiles
                //       (so it's easier to predict where they'll appear)
                {
                    WCSunTempleLaser_Setup* laser;
                    
                    laser = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x41813), NULL);
                    laser->base.x = 391.612;
                    laser->base.y = -939.75;
                    laser->base.z = -4700.0;
                    laser->yaw = 0;

                    laser = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x4183d), NULL);
                    laser->base.x = 226.874;
                    laser->base.y = -939.75;
                    laser->base.z = -4700.0;
                    laser->yaw = 0;

                    laser = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x4183c), NULL);
                    laser->base.x = 85.940;
                    laser->base.y = -939.75;
                    laser->base.z = -4700.0;
                    laser->yaw = 0;
                }
            }
        }

        //WCBeacons
        {
            // Sun beacon
            {
                WCBeacon_Setup_Dinomod* sunBeacon = reasset_map_objects_get(walledCity, 
                    reasset_base_id(0x411B2), NULL);
                sunBeacon->gamebitSwitch = BIT_WC_Sun_Pressure_Switch_Active;
                sunBeacon->gamebitSlab = BIT_WC_SlabDoor_Sun_Symbol_Lit;
            }

            // Moon beacon
            {
                WCBeacon_Setup_Dinomod* sunBeacon = reasset_map_objects_get(walledCity, 
                    reasset_base_id(0x411B5), NULL);
                sunBeacon->gamebitSwitch = BIT_WC_Moon_Pressure_Switch_Active;
                sunBeacon->gamebitSlab = BIT_WC_SlabDoor_Moon_Symbol_Lit;
            }
        }

        //WCSlabDoor
        {
            // Fix the small gap between the slab and its surroundings
            {
                //MAPS
                {
                    SeqDoor_Setup* slab = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x411b7), NULL);
                    slab->base.x = 959.000;
                    slab->base.y = -874.000;
                    slab->base.z = -5681.000;
                    slab->options = SeqDoor_OPTION_8_Sync_With_State_Gamebit; //Add custom setting too
                }

                //MODELS
                {
                    MODELS_REPLACE_BASE(942, models_wcslabdoor);
                }
            }

            //Ensure ledge grab HITS aren't active until WCSlabDoor moves out of the way
            {
                //HITS (tag line #6 with an animatorID)
                {
                    TrackLine* line = reasset_hits_get(wcTrkblk, reasset_base_id(611 - wcBlocksBase), reasset_base_id(6));
                    line->animatorID = 8;
                }
            }
        }

        //WCBossDoor (Fix the small gap between the boss door and its surroundings, and tweak the UVs to reduce seams)
        {
            //MAPS
            {
                SeqDoor_Setup* door = reasset_map_objects_get(walledCity, 
                    reasset_base_id(0x41392), NULL);
                door->base.x = 959.506;
                door->base.y = -1123.000;
                door->base.z = -4800.000;
                door->scale = 65;
                door->options = SeqDoor_OPTION_8_Sync_With_State_Gamebit; //Ensures boss room ramp door is open when Sabre's exiting it with the SpellStone
            }

            //MODELS
            {
                ReAssetID models_wcbossdoor_ID = reasset_base_id(943);
                reasset_models_set(models_wcbossdoor_ID, REASSET_BASE_NAMESPACE, models_wcbossdoor, models_wcbossdoor_end - models_wcbossdoor);
            }
        }

        // BLOCKS - Boss Room
        {
            BLOCKS_REPLACE_BASE(ktTrkblk, ktBlocksBase, 1086, block1086); //Minor UV fixes: ceiling
            BLOCKS_REPLACE_BASE(ktTrkblk, ktBlocksBase, 1087, block1087); //Minor UV fixes: ceiling
            BLOCKS_REPLACE_BASE(ktTrkblk, ktBlocksBase, 1088, block1088); //Minor UV fixes: ceiling
            BLOCKS_REPLACE_BASE(ktTrkblk, ktBlocksBase, 1089, block1089); //Minor UV fixes: ceiling, floor 
            BLOCKS_REPLACE_BASE(ktTrkblk, ktBlocksBase, 1093, block1093); //Ceiling UV fixes (fix broken range wrap)
            BLOCKS_REPLACE_BASE(ktTrkblk, ktBlocksBase, 1094, block1094); //Ceiling UV fixes (fix broken range wrap)
            BLOCKS_REPLACE_BASE(ktTrkblk, ktBlocksBase, 1098, block1098); //Minor UV fixes: ceiling, floor 
            BLOCKS_REPLACE_BASE(ktTrkblk, ktBlocksBase, 1099, block1099); //Minor UV fixes: ceiling
            BLOCKS_REPLACE_BASE(ktTrkblk, ktBlocksBase, 1100, block1100); //Minor UV fixes: ceiling
            BLOCKS_REPLACE_BASE(ktTrkblk, ktBlocksBase, 1101, block1101); //Minor UV fixes: ceiling
        }

        //Boss Room Warps
        {
            //Lobby room
            {
                //WarpPoint (handles inbound and outbound warps)
                {
                    Warp_Setup_Dinomod* warp = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x413ae), NULL);
                    warp->mode = WarpPoint_CUSTOMMODE_5;
                    warp->isInboundWarp = TRUE; //NOTE: it's both inbound and outbound!
                    warp->objectSeqIndex = 10;       //Custom sequence (arrival)
                    warp->objectSeqIndexDepart = 11; //Custom sequence (departure)

                    //Ensures the arrival sequence doesn't overlap/interfere with the post-boss sequence
                    warp->gamebit = BIT_WC_King_EarthWalker_Cage_Opened; //Post-boss sequence needs to have been viewed

                    warp->gamebitDepart = BIT_81B; //Set via a TriggerPlane to activate the warp, becomes unset afterwards
                
                    warp->zShiftArrival = -3;
                    warp->zShiftDeparture = -1;
                }

                //TriggerPlane (activates outbound warp into boss room, but only if the entrance ramp is lowered)
                {
                    Trigger_Setup* plane = reasset_map_objects_get(walledCity, 
                        reasset_base_id(0x413af), NULL);
                    plane->base.z = -4642; //Shift out slightly, so the player isn't too close to the WarpPoint when the departure sequence plays
                    plane->rotationX = DEGREES_TO_ANGLE8(336); //Tilt plane backwards, to help ensure player can't drop down from above and miss it
                    plane->sizeX = TRIGGER_SCALE(0.64f); //Scale up slightly
                    plane->conditionBitFlagIDs[0] = BIT_WC_Boss_Door_Opened; //@recomp: make sure ramp is lowered (sorry speedrunners!)
                }
            }

            //Boss room
            {
                //WarpPoint (handles inbound and outbound warp)
                //Has a custom arrival sequence and departure sequence, which only play on revisits
                {
                    Warp_Setup_Dinomod* warp = reasset_map_objects_get(wcBossRoom, 
                        reasset_base_id(0x413B0), NULL);
                    warp->base.x = 1376.557;
                    warp->base.z = -1680.0;
                    warp->mode = WarpPoint_CUSTOMMODE_5;
                    warp->isInboundWarp = TRUE; //NOTE: it's both inbound and outbound!
                    warp->yaw = DEGREES_TO_ANGLE8(180);
                    warp->quarterRange = 120;
                    warp->warpID = 91; //Walled City boss lobby
                    warp->objectSeqIndex = 10;       //Custom sequence (arrival)
                    warp->objectSeqIndexDepart = 11; //Custom sequence (departure)

                    //Ensures the arrival sequence only plays on revisits, and doesn't overlap/interfere with the boss intro sequence
                    warp->gamebit = BIT_SpellStone_WC;

                    warp->gamebitDepart = DINOMOD_BIT_962_WC_Boss_Room_Warp_to_Lobby; //Set via a TriggerPlane to activate the warp, becomes unset afterwards
                }

                //TriggerPlane (activates outbound warp back to lobby)
                {
                    Trigger_Setup plane = {
                        .base = {
                            .objId = OBJ_TriggerPlane,
                            .actExclusions1 = MAP_ACT(1), //Only appears after finishing the boss battle
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = 64,
                            .fadeDistance = 64,
                            .x = 1378.742,
                            .y = 0,
                            .z = -1725.389
                        },
                        .commands[0] = {
                            .condition = CMD_COND_IN | CMD_COND_RE_ENTER,
                            .id = TRG_CMD_BITS,
                            .paramCombined = TRG_GAMEBIT(DINOMOD_BIT_962_WC_Boss_Room_Warp_to_Lobby, TRUE)
                        },
                        .sizeX = TRIGGER_SCALE(0.812),
                        .sizeY = 0x10,
                        .sizeZ = 0x10,
                        .conditionBitFlagIDs[0] = NO_GAMEBIT,
                        .bitFlagID = NO_GAMEBIT
                    };
                    reasset_map_objects_set(wcBossRoom, reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                }
            }

            //Add HITS lines allowing the player clamber up from the sides of the ramp 
            //(No real reason for this except that you'd expect to be able to, so shur lookit... why not!)
            {
                ReAssetID blockIDCentralTempleMiddle = reasset_base_id(610 - wcBlocksBase);
                #define BOSS_RAMP_HITS_ANIMATOR 0xB5

                //Uppies
                {
                    TrackLine stepUpLines[2] = {
                        { HITS_A(356, -1210, 515), HITS_B(356, -1123, 320), .heightB = 0, .heightA = 87 },
                        { HITS_A(283, -1123, 320), HITS_B(283, -1210, 515), .heightA = 0, .heightB = 87 }
                    };

                    for (u32 i = 0; i < ARRAYCOUNT(stepUpLines); i++) {
                        stepUpLines[i].settingsA = 0xe;
                        stepUpLines[i].settingsB = TrackLine_SETTINGB_Nonsolid | HITS_Clamber_Up;
                        stepUpLines[i].animatorID = BOSS_RAMP_HITS_ANIMATOR;
                        reasset_hits_set(wcTrkblk, blockIDCentralTempleMiddle, 
                            reasset_auto_id(36 + i), REASSET_BASE_NAMESPACE, &stepUpLines[i]);
                    }
                }
            
                //Add HitAnimator for enabling these lines
                {
                    HitAnimator_Setup hitA = {
                        .base = {
                            .objId = OBJ_HitAnimator,
                            .actExclusions1 = 0, //NOTE: HITS line needs controlling regardless of current Act
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = 30,
                            .fadeDistance = 30,
                            .x = 953.487,
                            .y = -1123.000,
                            .z = -4605.000
                        },
                        .gamebitActivate = BIT_WC_Boss_Door_Opened,
                        .mode = HITANIMATOR_MODE_HITS_ON,
                        .hitsAnimatorID = BOSS_RAMP_HITS_ANIMATOR
                    };
                    reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
                }
            }
        }

        //Boss Room - Adding Act values to all boss fight objects (so they can be hidden on revisit)
        {
            
            ReAssetIterator iterator = reasset_map_objects_create_iterator(wcBossRoom);
            ReAssetID id;
            while (reasset_iterator_next(iterator, &id)) {
                ObjSetup* setup = reasset_map_objects_get(wcBossRoom, id, NULL);
                switch (setup->objId) {
                case OBJ_KT_Rex:
                case OBJ_KT_Fallingrocks:
                case OBJ_KT_RexSequences:
                case OBJ_KT_RexFloorSwit:
                case OBJ_KT_Lazerwall:
                case OBJ_KT_Lazerlight:
                    setup->actExclusions1 = ~MAP_ACT(1);
                }
            }
            reasset_iterator_destroy(iterator);
        }
    }

    //Act 2
    {
        //Sun/Moon Temple Passageways
        {
            //BLOCKS
            {
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 625, block625); //Moon passageway: fix UVs on trims at the pushblock puzzle boundary
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 630, block630); //Moon pushblock puzzle: fix gaps between vertices, tree discontinuities, visible gaps under trees 
                
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 594, block594); //Sun passageway: fix UVs on trims at the pushblock puzzle boundary, add animatorIDs for HitAnimators
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 589, block589); //Sun pushblock puzzle: fix gaps between vertices, tree discontinuities, visible gaps under trees 
            }

            //HITS
            {
                //Sun pushblock puzzle: delete duplicate line (essentially) that prevented climbing up in the south-east corner
                reasset_hits_delete(wcTrkblk, reasset_base_id(589 - wcBlocksBase), reasset_base_id(2));
            }

            //GeneralDoors (align exactly with entrances)
            {
                MODELS_REPLACE_BASE(959, models_wcgeneraldoor);

                //Moon Temple passageway door
                {
                    //Left half
                    SeqDoor_Setup* moonsideDoorL = GET_MAPS_OBJECT(walledCity, 0x413aa);
                    moonsideDoorL->yaw = DEGREES_TO_ANGLE8(270);
                    moonsideDoorL->base.x = 1853.479;
                    moonsideDoorL->base.y = -874.000;
                    moonsideDoorL->base.z = -4806.500;

                    //Right half
                    SeqDoor_Setup* moonsideDoorR = GET_MAPS_OBJECT(walledCity, 0x413a9);
                    moonsideDoorR->yaw = DEGREES_TO_ANGLE8(90); //Fix rotation: this was off by 1
                    moonsideDoorR->base.x = 1865.479;
                    moonsideDoorR->base.y = -874.000;
                    moonsideDoorR->base.z = -4806.500;
                }

                //Sun Temple passageway door
                {
                    //Left half
                    SeqDoor_Setup* sunsideDoorL = GET_MAPS_OBJECT(walledCity, 0x413ac);
                    sunsideDoorL->yaw = DEGREES_TO_ANGLE8(90); //Fix rotation: this was off by 1
                    sunsideDoorL->base.x = 66.521;
                    sunsideDoorL->base.y = -874.000;
                    sunsideDoorL->base.z = -4792.500;

                    //Right half
                    SeqDoor_Setup* sunsideDoorR = GET_MAPS_OBJECT(walledCity, 0x413ab);
                    sunsideDoorR->yaw = DEGREES_TO_ANGLE8(270);
                    sunsideDoorR->base.x = 54.521;
                    sunsideDoorR->base.y = -874.000;
                    sunsideDoorR->base.z = -4792.500;
                }
            }

            //Move objects into new objectGroups to prevent pop-in along corridors
            {
                //Move to new objGroups
                {
                    typedef struct {
                        u32 uID;
                        u32 objectGroup;
                    } ObjectGroupConfigs;

                    ObjectGroupConfigs passagewayObjects[] = {
                        {0x413aa, WC_OBJGROUP_Moon_Passageway_Door}, //WCGeneralDoor, left half
                        {0x413a9, WC_OBJGROUP_Moon_Passageway_Door}, //WCGeneralDoor, right half
                        {0x414a3, WC_OBJGROUP_Moon_Passageway}, //WL_Torch left
                        {0x414a4, WC_OBJGROUP_Moon_Passageway}, //WL_Torch right

                        {0x413ac, WC_OBJGROUP_Sun_Passageway_Door}, //WCGeneralDoor, left half
                        {0x413ab, WC_OBJGROUP_Sun_Passageway_Door}, //WCGeneralDoor, right half
                        {0x414ab, WC_OBJGROUP_Sun_Passageway}, //WL_Torch left
                        {0x414aa, WC_OBJGROUP_Sun_Passageway}, //WL_Torch right
                    };

                    for (u32 i = 0; i < ARRAYCOUNT(passagewayObjects); i++) {
                        ObjSetup* obj = GET_MAPS_OBJECT(walledCity, passagewayObjects[i].uID);
                        obj->loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                        obj->mapObjGroup = passagewayObjects[i].objectGroup;
                    }
                }

                //Add TriggerPlanes to manage new objectGroups
                {
                    //Moon Passageway Door
                    {
                        Trigger_Setup plane = {
                            .base = {
                                .objId = OBJ_TriggerPlane,
                                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                .fadeFlags = OBJSETUP_FADE_CAMERA,
                                .mapObjGroup = WC_OBJGROUP_Moon_Passageway_Door,
                                .fadeDistance = 50,
                                .x = 1865.479,
                                .y = -874.000,
                                .z = -4806.829
                            },
                            .rotationY = TRIGGER_YAW(270),
                            .sizeX = TRIGGER_SCALE(0.500),
                            .sizeY = 0x10,
                            .sizeZ = 0x10,
                            .conditionBitFlagIDs[0] = NO_GAMEBIT,
                            .bitFlagID = NO_GAMEBIT
                        };
                        DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Moon_Passageway, &plane, 0, 1);
                        DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_OBJGROUP_Sun_Passageway_Door, &plane, 2, 3);
                        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                    }

                    //Near Moon Temple Archway
                    {
                        Trigger_Setup plane = {
                            .base = {
                                .objId = OBJ_TriggerPlane,
                                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                .fadeFlags = OBJSETUP_FADE_CAMERA,
                                .mapObjGroup = WC_ObjGroup7_Moon_Temple_Exterior,
                                .fadeDistance = 50,
                                .x = 3007.554,
                                .y = -969.9134,
                                .z = -4360.130
                            },
                            .rotationY = TRIGGER_YAW(0),
                            .sizeX = TRIGGER_SCALE(0.9375),
                            .sizeY = 0x10,
                            .sizeZ = 0x10,
                            .conditionBitFlagIDs[0] = NO_GAMEBIT,
                            .bitFlagID = NO_GAMEBIT
                        };
                        DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Moon_Passageway, &plane, 0, 1);
                        DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Moon_Passageway_Door, &plane, 2, 3);
                        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                    }

                    //Sun Passageway Door
                    {
                        Trigger_Setup plane = {
                            .base = {
                                .objId = OBJ_TriggerPlane,
                                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                .fadeFlags = OBJSETUP_FADE_CAMERA,
                                .mapObjGroup = WC_OBJGROUP_Sun_Passageway_Door,
                                .fadeDistance = 50,
                                .x = 54.521,
                                .y = -874.000,
                                .z = -4792.171
                            },
                            .rotationY = TRIGGER_YAW(90),
                            .sizeX = TRIGGER_SCALE(0.500),
                            .sizeY = 0x10,
                            .sizeZ = 0x10,
                            .conditionBitFlagIDs[0] = NO_GAMEBIT,
                            .bitFlagID = NO_GAMEBIT
                        };
                        DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Sun_Passageway, &plane, 0, 1);
                        DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_OBJGROUP_Moon_Passageway_Door, &plane, 2, 3);
                        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                    }

                    //Near Sun Temple
                    {
                        Trigger_Setup plane = {
                            .base = {
                                .objId = OBJ_TriggerPlane,
                                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                .fadeFlags = OBJSETUP_FADE_CAMERA,
                                .mapObjGroup = WC_ObjGroup6_Sun_Temple_Exterior,
                                .fadeDistance = 50,
                                .x = -1087.554,
                                .y = -969.9134,
                                .z = -5238.870
                            },
                            .rotationY = TRIGGER_YAW(180),
                            .sizeX = TRIGGER_SCALE(0.9375),
                            .sizeY = 0x10,
                            .sizeZ = 0x10,
                            .conditionBitFlagIDs[0] = NO_GAMEBIT,
                            .bitFlagID = NO_GAMEBIT
                        };
                        DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Sun_Passageway, &plane, 0, 1);
                        DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Sun_Passageway_Door, &plane, 2, 3);
                        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                    }
                }

                //Edit TriggerPlanes to manage new objectGroups
                {
                    //Moon Passageway
                    {
                        Trigger_Setup* plane = GET_MAPS_OBJECT(walledCity, 0x41370);
                        ENTER_OBJGROUP_OFF(WC_OBJGROUP_Sun_Passageway_Door, plane, 2);
                    }

                    //Sun Passageway
                    {
                        Trigger_Setup* plane = GET_MAPS_OBJECT(walledCity, 0x41373);
                        ENTER_OBJGROUP_OFF(WC_OBJGROUP_Moon_Passageway_Door, plane, 2);
                    }
                }
            }

            //Add LODAnimators (a new custom kind of animator!)
            {
                //Central Temple West (stand-in for Moon Passageway)
                {
                    LODAnimator_Setup lod = {
                        .base = {
                            .objId = OBJ_LODAnimator,
                            .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .mapObjGroup = WC_ObjGroup5_Central_Temple,
                            .fadeDistance = 50
                        },
                        COORDS_SETUP(1728.825, -747, -4808.705),
                        .animatorID = 1,
                        .gridOffsetX = +1,
                        .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load
                    };
                    reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &lod, sizeof(lod));
                }

                //Moon Passageway (stand-in for pushblock puzzle area)
                {
                    LODAnimator_Setup lod = {
                        .base = {
                            .objId = OBJ_LODAnimator,
                            .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .mapObjGroup = WC_OBJGROUP_Moon_Passageway,
                            .fadeDistance = 50
                        },
                        COORDS_SETUP(2191.825, -747, -4808.705),
                        .animatorID = 1,
                        .gridOffsetX = +1,
                        .options = LODAnimator_OPTION_1_Show_LOD_on_Unload
                    };
                    reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &lod, sizeof(lod));
                }

                //Central Temple East (stand-in for Sun Passageway)
                {
                    LODAnimator_Setup lod = {
                        .base = {
                            .objId = OBJ_LODAnimator,
                            .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .mapObjGroup = WC_ObjGroup5_Central_Temple,
                            .fadeDistance = 50
                        },
                        COORDS_SETUP(191.175, -747, -4790.295),
                        .animatorID = 1,
                        .gridOffsetX = -1,
                        .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load
                    };
                    reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &lod, sizeof(lod));
                }

                //Sun Passageway (stand-in for pushblock puzzle area)
                {
                    LODAnimator_Setup lod = {
                        .base = {
                            .objId = OBJ_LODAnimator,
                            .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .mapObjGroup = WC_OBJGROUP_Sun_Passageway,
                            .fadeDistance = 50
                        },
                        COORDS_SETUP(-271.825, -747, -4790.295),
                        .animatorID = 3,
                        .gridOffsetX = -1,
                        .options = LODAnimator_OPTION_1_Show_LOD_on_Unload
                    };
                    reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &lod, sizeof(lod));
                }
            }

            //Add HitAnimators, temporarily hiding the section of outskirts that smashes through the Sun Passageway in an impossible way
            //(In the unmodified prototype you see the inner faces of the outskirts' tunnel from the passageway below, which looks really nonsensical - 
            // so I'm guessing they intended to hide the outskirts' tunnel section when standing in the passageway corridor, and vice versa!)
            {
                typedef struct {
                    Vec3f coords;
                    u8 objGroup;
                    u8 animatorID;
                    u8 show;
                } WCOutskirtsHitAnimators;

                WCOutskirtsHitAnimators hAnimData[] = {
                    //In Central Temple area
                    { VEC3F(-145.7, -779, -4792), WC_ObjGroup5_Central_Temple, 1, TRUE },   //Show passageway
                    { VEC3F(-145.7, -665, -4792), WC_ObjGroup5_Central_Temple, 2, FALSE },  //Hide outskirts

                    //In passageway
                    { VEC3F(-145.7, -779, -4792), WC_OBJGROUP_Sun_Passageway, 1, TRUE },    //Show passageway
                    { VEC3F(-145.7, -665, -4792), WC_OBJGROUP_Sun_Passageway, 2, FALSE },   //Hide outskirts

                    //In outskirts
                    { VEC3F(-145.7, -779, -4792), WC_OBJGROUP_Outskirts, 1, FALSE },        //Hide passageway
                    { VEC3F( 191.2, -779, -4792), WC_OBJGROUP_Outskirts, 1, FALSE },        //Hide passageway LOD
                    { VEC3F(-145.7, -665, -4792), WC_OBJGROUP_Outskirts, 2, TRUE },         //Show outskirts
                };

                for (u32 i = 0; i < ARRAYCOUNT(hAnimData); i++) {
                    HitAnimator_Setup hitAnim = {
                        .base = {
                            .objId = OBJ_HitAnimator,
                            .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .mapObjGroup = hAnimData[i].objGroup,
                            .fadeDistance = 50,
                            .x = hAnimData[i].coords.x,
                            .y = hAnimData[i].coords.y,
                            .z = hAnimData[i].coords.z
                        },
                        .gamebitActivate = BIT_ALWAYS_1,
                        .mode = hitAnimator_configureModeFlags(
                            (hAnimData[i].show == FALSE), TRUE, TRUE),
                        .blocksAnimatorID = hAnimData[i].animatorID
                    };
                    reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitAnim, sizeof(hitAnim));
                }
            }

            //Add TriggerAreas, just in case the Sun Corridor's objectGroups are in the wrong state
            {
                //Load outskirts
                {
                    Trigger_Setup area = {
                        .base = {
                            .objId = OBJ_TriggerArea,
                            .actExclusions1 = 0,
                            .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .mapObjGroup = WC_OBJGROUP_Sun_Passageway,
                            .fadeDistance = 64,
                        },
                        COORDS_SETUP(-160, -745, -4800),              
                        .sizeX = 70,
                        .sizeY = 40,
                        .sizeZ = 200,
                        .conditionBitFlagIDs[0] = NO_GAMEBIT,
                        .bitFlagID = NO_GAMEBIT
                    };
                    ENTER_OBJGROUP_ON(WC_OBJGROUP_Outskirts, &area, 0);
                    ENTER_OBJGROUP_OFF(WC_OBJGROUP_Sun_Passageway, &area, 1);
                    reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &area, sizeof(area));
                }

                //Load passageway
                {
                    Trigger_Setup area = {
                        .base = {
                            .objId = OBJ_TriggerArea,
                            .actExclusions1 = 0,
                            .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .mapObjGroup = WC_OBJGROUP_Outskirts,
                            .fadeDistance = 64,
                        },
                        COORDS_SETUP(-160, -865, -4800),              
                        .sizeX = 70,
                        .sizeY = 20,
                        .sizeZ = 160,
                        .conditionBitFlagIDs[0] = NO_GAMEBIT,
                        .bitFlagID = NO_GAMEBIT
                    };
                    ENTER_OBJGROUP_OFF(WC_OBJGROUP_Outskirts, &area, 0);
                    ENTER_OBJGROUP_ON(WC_OBJGROUP_Sun_Passageway, &area, 1);
                    reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &area, sizeof(area));
                }
            }
        }

        //Sun/Moon Apertures
        {
            typedef struct {
            /*00*/ ObjSetup base;
            /*18*/ s8 yaw;
            /*19*/ s8 modelIdx;
            /*1A*/ s16 opacityThreshold;
            /*1C*/ u16 unk1C;
            /*1E*/ s16 gamebitViewed;
            /*20*/ s16 gamebitEnabled;
            } WCApertureSymbol_Setup;

            // Fix terrain ID of moon temple viewing tile (to let the aperture work correctly)
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 628, block628);

            // Revert dinomod's removal of the moon temple lift sequences, so it can be used again
            {
                ObjDef* moonTempleLiftDef = reasset_objects_get(reasset_base_id(276), NULL);
                s16* seq = OBJECT_GET_OBJSEQS(moonTempleLiftDef);
                seq[0] = 0x3D4;
                seq[1] = 0x3D6;
            }

            // Moon door seqobj
            // Revert dinomod's gamebit change, so the door only opens after the aperture sequence
            {
                SeqObj_Setup* seqobj = reasset_map_objects_get(walledCity, 
                    reasset_base_id(0x41474), NULL);
                seqobj->gamebitPlay = BIT_WC_Moon_Temple_Opened;
            }

            // Moon Aperture
            {
                WCApertureSymbol_Setup* moonAperture = GET_MAPS_OBJECT(walledCity, 0x41463);

                //Don't allow the moon to be viewed until the aperture is open
                moonAperture->gamebitEnabled = BIT_WC_Moon_Aperture_Opened;

                //Reduce activation opacity threshold, since this symbol has a reputation for being fussy 
                //(Players probably try to keep the off-centre moon in the centre of screen, rather than the symbol object itself)
                moonAperture->opacityThreshold *= 0.75f;
            }

            // Sun Aperture
            {
                WCApertureSymbol_Setup* sunAperture = GET_MAPS_OBJECT(walledCity, 0x41471);

                //Don't allow the sun to be viewed until the aperture is open
                sunAperture->gamebitEnabled = BIT_WC_Sun_Aperture_Opened;
                
                //Reduce activation opacity threshold to match Moon aperture's reduction
                sunAperture->opacityThreshold *= 0.75f;
            }
        }

        //Moon/Sun Temple Interiors
        {
            // Delete DummyObjects in Moon/Sun temple basements (these are objects with an unmapped OBJINDEX.bin entry)
            reasset_map_objects_delete(walledCity, reasset_base_id(0x41AFC));
            reasset_map_objects_delete(walledCity, reasset_base_id(0x41B35));

            //BLOCKS
            {
                //Moon Temple
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 628, block628); //Northeast: align floor tiles exactly, fix UVs and optimise faces
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 629, block629); //Southeast: fix gaps between vertices near slide puzzle archway
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 633, block633); //Northwest: fix UVs and optimise faces
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 636, block636); //Dial hall (back): add Magic Bridge collision, optimise wall and sculpture faces
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 634, block634); //Dial hall (front): fix UVs and optimise sculpture faces
            
                //Sun Temple
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 586, block586); //Southeast: fix UVs at start of maze, optimise faces above ground
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 585, block585); //Northeast: fix UVs at end of maze, optimise faces above ground
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 590, block590); //Entrance: fix gaps between vertices near slide puzzle archway, improve entrance collision, unify sides with Moon Temple design
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 591, block591); //Southwest: fix UVs, split off illusory wall so other faces aren't animated too
                BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 635, block635); //Dial hall: add Magic Bridge collision, optimise wall and sculpture faces
            }

            //WCTempleDial
            {
                // Replace the dials' Projectile Switches with similar ones that use a custom DLL, 
                // to handle blocking Projectile Spells if the dial's opening isn't over the switch
                {
                    u32 dialSwitchUIDs[] = {
                        //Moon
                        0x4165C,
                        0x4165B,
                        0x4165D,

                        //Sun
                        0x41562,
                        0x41563,
                        0x41561
                    };

                    for (u32 i = 0; i < ARRAYCOUNT(dialSwitchUIDs); i++) {
                        ObjSetup* dialSwitch = GET_MAPS_OBJECT(walledCity, dialSwitchUIDs[i]);
                        dialSwitch->objId = OBJ_WCDialProjectileSwitch;
                    }
                }
            }

            //WCTempleBridge
            {
                #define MAGIC_BRIDGE_ANIMATORID 5

                typedef struct {
                    ObjSetup base;
                    s8 yaw;
                    s8 modelIdx;                    //Which bridge model to use
                    s16 hitsAnimatorID;             //@recomp: repurpose unused field
                    s16 unk1C;
                    s16 gamebitVisible;             //Stores the bridge's visibility state
                } WCTempleBridge_Setup;

                //Restore original DLL usage (another level's Magic Bridge was used as a workaround)
                {
                    ReAssetID objects_wctemplebridge_id = reasset_base_id(288); //OBJ_WCTempleBridge
                    reasset_objects_set(objects_wctemplebridge_id, REASSET_BASE_NAMESPACE, objects_wctemplebridge, objects_wctemplebridge_end - objects_wctemplebridge);
                }

                //Fix model UVs
                {
                    MODELS_REPLACE_BASE(969, models_wctemplebridgesun);
                    MODELS_REPLACE_BASE(970, models_wctemplebridgemoon);
                }

                //Add HITS animatorIDs to Magic Bridges' objSetups
                {
                    u32 bridgeUIDs[] = { 
                        0x000414BC, 
                        0x00041659 
                    };

                    for (u32 i = 0; i < ARRAYCOUNT(bridgeUIDs); i++) {
                        WCTempleBridge_Setup* bridge = GET_MAPS_OBJECT(walledCity, bridgeUIDs[i]);
                        bridge->hitsAnimatorID = MAGIC_BRIDGE_ANIMATORID;
                    }
                }

                //Edit/add HitAnimators for controlling the Magic Bridges' walkable collision
                {
                    HitAnimator_Setup* hitAnim;

                    //Sun Temple (edit)
                    hitAnim = GET_MAPS_OBJECT(walledCity, 0xBE03005);
                    hitAnim->gamebitActivate = BIT_WC_Sun_Temple_Magic_Bridge_Visible;
                    hitAnim->mode = HITANIMATOR_MODE_SHAPE_ON,
                    hitAnim->blocksAnimatorID = MAGIC_BRIDGE_ANIMATORID;

                    //Moon Temple (add)
                    HitAnimator_Setup hitA = {
                        .base = {
                            .objId = OBJ_HitAnimator,
                            .actExclusions1 = 0,
                            .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .mapObjGroup = WC_ObjGroup9_Moon_Temple_Interior,
                            .fadeDistance = 100,
                            .x = 3520,
                            .y = -1386.25,
                            .z = -4534
                        },
                        .gamebitActivate = BIT_WC_Moon_Temple_Magic_Bridge_Visible,
                        .mode = HITANIMATOR_MODE_SHAPE_ON,
                        .blocksAnimatorID = MAGIC_BRIDGE_ANIMATORID
                    };
                    reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
                }

                //Edit/add HitAnimators for removing a ledge grab section in front of each Magic Bridge
                {
                    HitAnimator_Setup* hitAnim;

                    //Sun Temple (edit)
                    hitAnim = GET_MAPS_OBJECT(walledCity, 0xBE03006);
                    hitAnim->gamebitActivate = BIT_WC_Sun_Temple_Magic_Bridge_Visible;
                    hitAnim->mode = HITANIMATOR_MODE_HITS_OFF,
                    hitAnim->hitsAnimatorID = MAGIC_BRIDGE_ANIMATORID;

                    //Moon Temple (add)
                    HitAnimator_Setup hitA = {
                        .base = {
                            .objId = OBJ_HitAnimator,
                            .actExclusions1 = 0,
                            .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .mapObjGroup = WC_ObjGroup9_Moon_Temple_Interior,
                            .fadeDistance = 100,
                            .x = 3520,
                            .y = -1339,
                            .z = -4481
                        },
                        .gamebitActivate = BIT_WC_Moon_Temple_Magic_Bridge_Visible,
                        .mode = HITANIMATOR_MODE_HITS_OFF,
                        .hitsAnimatorID = MAGIC_BRIDGE_ANIMATORID
                    };
                    reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
                }
            }

            //Ensure that the Sun/Moon Stones always draw above the dial 
            //(Previously the dial would draw over them at certain camera angles - often during their collection cutscene!)
            {
                u16 stoneObjects[] = {
                    270, //WCSunStone
                    271, //WCMoonStone
                    268, //WCAnimSunStone
                    269  //WCAnimMoonStone
                };

                for (u32 i = 0; i < ARRAYCOUNT(stoneObjects); i++) {
                    ObjDef* stone = reasset_objects_get(reasset_base_id(stoneObjects[i]), NULL);
                    stone->flags |= OBJDEF_FORCE_TRANSPARENT_DRAW_ORDER;
                }
            }

            //Increase Sun dial hall's torch fade distances very slightly, so they don't pop in while walking back along the Magic Bridge
            {
                u32 torchUIDs[] = {
                    0x4155F,
                    0x41560
                };

                for (u32 i = 0; i < ARRAYCOUNT(torchUIDs); i++) {
                    ObjSetup* torch = GET_MAPS_OBJECT(walledCity, torchUIDs[i]);
                    torch->fadeFlags = OBJSETUP_FADE_CAMERA;
                    torch->fadeDistance = FADE_DISTANCE(555);
                }
            }

            //Sun Temple Entrance Door (align exactly)
            {
                ObjSetup* sunEntrance = GET_MAPS_OBJECT(walledCity, 0x41418);
                sunEntrance->x = -1088;
                sunEntrance->y = -1002;
                sunEntrance->z = -5543;

                MODELS_REPLACE_BASE(940, models_wcsundoor);
            }

            //Sun Temple Lift 
            {
                //Align exactly
                {
                    ObjSetup* sunLift = GET_MAPS_OBJECT(walledCity, 0x413a7);
                    sunLift->x = -1088;
                    sunLift->y = -1002;
                    sunLift->z = -5543;

                    MODELS_REPLACE_BASE(957, models_wcsuntemplelift);
                }

                //Add HITS lines so you can step out of the small pit (just in case)
                {
                    #define STEP (TrackLine_SETTINGB_Nonsolid | HITS_Clamber_Up)
                    #define TEMPLE_STEP_ANIMATORID 101

                    TrackLine lines[] = {
                        { HITS_A(152, -1012, 270), HITS_B(233, -1012, 270), .heightA = 12, .heightB = 12, .settingsA = 0, .settingsB = STEP, .animatorID = 111 },
                        { HITS_A(233, -1011, 220), HITS_B(152, -1011, 220), .heightA = 10, .heightB = 10, .settingsA = 0, .settingsB = STEP, .animatorID = TEMPLE_STEP_ANIMATORID },
                    };

                    for (u32 i = 0; i < ARRAYCOUNT(lines); i++) {
                        reasset_hits_set(wcTrkblk, reasset_base_id(590 - wcBlocksBase), reasset_base_id(8 + i), REASSET_BASE_NAMESPACE, &lines[i]);
                    }

                    //Add a HitAnimator for the line leading into the temple
                    {
                        HitAnimator_Setup hitA = {
                            .base = {
                                .objId = OBJ_HitAnimator,
                                .actExclusions1 = 0,
                                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                .fadeFlags = OBJSETUP_FADE_CAMERA,
                                .mapObjGroup = WC_ObjGroup6_Sun_Temple_Exterior,
                                .fadeDistance = 200,
                            },
                            COORDS_SETUP(-1088, -1011, -5540),
                            .gamebitActivate = BIT_WC_Sun_Temple_Opened,
                            .mode = HITANIMATOR_MODE_HITS_ON,
                            .hitsAnimatorID = TEMPLE_STEP_ANIMATORID
                        };
                        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
                    }
                }


                //Add collision reinforcing the temple entrance 
                //(avoiding bug where the lift could clip you through it when running at the door's edges)
                {
                    #define TEMPLE_ENTRANCE_ANIMATORID 64

                    TrackLine line = { 
                        HITS_A(235, -1002, 202), 
                        HITS_B(150, -1002, 202), 
                        .heightA = 100, .heightB = 100, 
                        .settingsA = 0, .settingsB = HITS_1, 
                        .animatorID = TEMPLE_ENTRANCE_ANIMATORID
                    };
                    reasset_hits_set(wcTrkblk, reasset_base_id(590 - wcBlocksBase), 
                    reasset_base_id(10), REASSET_BASE_NAMESPACE, &line);

                    //Add a HitAnimator for the line
                    {
                        HitAnimator_Setup hitA = {
                            .base = {
                                .objId = OBJ_HitAnimator,
                                .actExclusions1 = 0,
                                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                .fadeFlags = OBJSETUP_FADE_CAMERA,
                                .mapObjGroup = WC_ObjGroup6_Sun_Temple_Exterior,
                                .fadeDistance = 200,
                            },
                            COORDS_SETUP(-1088, -983, -5558),
                            .gamebitActivate = BIT_WC_Sun_Temple_Opened,
                            .mode = HITANIMATOR_MODE_HITS_OFF,
                            .hitsAnimatorID = TEMPLE_ENTRANCE_ANIMATORID
                        };
                        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
                    }

                    //Add a HitAnimator for the door
                    {
                        HitAnimator_Setup hitA = {
                            .base = {
                                .objId = OBJ_HitAnimator,
                                .actExclusions1 = 0,
                                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                .fadeFlags = OBJSETUP_FADE_CAMERA,
                                .mapObjGroup = WC_ObjGroup6_Sun_Temple_Exterior,
                                .fadeDistance = 200,
                            },
                            COORDS_SETUP(-1088, -976.612, -5564.950),
                            .gamebitActivate = BIT_WC_Sun_Temple_Opened,
                            .mode = HITANIMATOR_MODE_SHAPE_OFF,
                            .blocksAnimatorID = TEMPLE_ENTRANCE_ANIMATORID
                        };
                        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
                    }
                }

                //Add HitAnimators so you can switch between the original lift rails (cleaned up) or an alternate version 
                //incorporating design elements from the Moon Temple's rails (suggested by Jeebs2kx, implemented by Banjeoin)
                {
                    //Original shapes on
                    {
                        HitAnimator_Setup hitAnimOriginal = {
                            .base = {
                                .objId = OBJ_HitAnimator,
                                .actExclusions1 = 0,
                                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                .fadeFlags = OBJSETUP_FADE_CAMERA,
                                .mapObjGroup = WC_ObjGroup6_Sun_Temple_Exterior,
                                .fadeDistance = 200,
                            },
                            COORDS_SETUP(-1087.7, -880.4, -5648.5),
                            .gamebitActivate = DINOMOD_BIT_963_WC_Alternate_Sun_Temple_Exterior,
                            .mode = HITANIMATOR_MODE_SHAPE_OFF,
                            .blocksAnimatorID = 30
                        };
                        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitAnimOriginal, sizeof(hitAnimOriginal));
                    }

                    //Alternate shapes on
                    {
                        HitAnimator_Setup hitAnimAlternate = {
                            .base = {
                                .objId = OBJ_HitAnimator,
                                .actExclusions1 = 0,
                                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                .fadeFlags = OBJSETUP_FADE_CAMERA,
                                .mapObjGroup = WC_ObjGroup6_Sun_Temple_Exterior,
                                .fadeDistance = 200,
                            },
                            COORDS_SETUP(-1087.7, -880.4, -5648.5),
                            .gamebitActivate = DINOMOD_BIT_963_WC_Alternate_Sun_Temple_Exterior,
                            .mode = HITANIMATOR_MODE_SHAPE_ON,
                            .blocksAnimatorID = 31
                        };
                        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitAnimAlternate, sizeof(hitAnimAlternate));
                    }
                }
            }

            //Sun Temple Maze
            {
                //Fix texture on WCSunTempleSwitch (the sun model showed the moon icon by mistake - the moon model already had the correct icon though!)
                {
                    MODELS_REPLACE_BASE(964, models_wcsuntempleswitch);
                }

                //Slightly increase the fade distance of the wall switch that leads into the maze
                {
                    ObjSetup* button = GET_MAPS_OBJECT(walledCity, 0x414b3);
                    button->fadeFlags = OBJSETUP_FADE_CAMERA;
                    button->fadeDistance = FADE_DISTANCE(775);
                }

                //Ensure all illusory wall AlphaAnimators turn fully opaque when at max opacity (prevent other transparent shapes drawing through them)
                {
                    //Delete custom HitAnimators that were used as a temporary fix for this bug
                    reasset_map_objects_delete(walledCity, reasset_base_id(0xBE03003));
                    reasset_map_objects_delete(walledCity, reasset_base_id(0xBE03004));

                    //Restore AlphaAnimators that had been deleted as a temporary fix for this bug
                    {
                        //Maze entry illusory wall (0x412e1)
                        {
                            AlphaAnimator_Setup_Dinomod alphaAnim = {
                                .base = {
                                    .objId = OBJ_AlphaAnimator,
                                    .actExclusions1 = 0,
                                    .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                                    .mapObjGroup = WC_ObjGroup8_Sun_Temple_Interior,
                                    .fadeDistance = 50,
                                },
                                COORDS_SETUP(-1208.816, -1107.007, -6275.149),
                                .gamebitActivate = BIT_WC_Sun_Temple_Illusory_Wall_Switch_Pressed,
                                .gamebitActivated = BIT_WC_Sun_Temple_Illusory_Wall_Switch_Pressed,
                                .initialOpacity = 0xFF,
                                .goalOpacity = 0,
                                .animatorID = 1,
                                .fadeSpeed = 1,
                                .mode = AlphaAnimator_MODE_0_Basic_Fade_and_Set_Gamebit,
                                .playSound = TRUE,
                                .removeCollisionWhenHidden = TRUE,
                                .soundID = SOUND_9FB_Illusory_Wall_Revealed,

                                //@recomp: set custom flags
                                .opaqueAtMaxOpacity = TRUE
                            };
                            reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &alphaAnim, sizeof(alphaAnim));
                        }

                        //Last maze illusory wall (0x4148e)
                        {
                            AlphaAnimator_Setup_Dinomod alphaAnim = {
                                .base = {
                                    .objId = OBJ_AlphaAnimator,
                                    .actExclusions1 = 0,
                                    .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                                    .mapObjGroup = WC_ObjGroup8_Sun_Temple_Interior,
                                    .fadeDistance = 50,
                                },

                                COORDS_SETUP(-1784.581, -1085.147, -5737.937),
                                .gamebitActivate = BIT_WC_Sun_Temple_Maze_Illusory_Wall_4_Hidden,
                                .gamebitActivated = NO_GAMEBIT,
                                .initialOpacity = 0xFF,
                                .goalOpacity = 0,
                                .animatorID = 4,
                                .fadeSpeed = 2,
                                .mode = AlphaAnimator_MODE_2_Toggleable_Fade,
                                .playSound = TRUE,
                                .removeCollisionWhenHidden = TRUE,
                                .soundID = SOUND_9FB_Illusory_Wall_Revealed,
                                
                                //@recomp: set custom flags
                                .opaqueAtMaxOpacity = TRUE,
                                // .noSoundOnReverse = TRUE,
                                .soundIDReverse = SOUND_7AF_Switch_Reset_Swoosh
                            };
                            reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &alphaAnim, sizeof(alphaAnim));
                        }
                    }

                    //Edit all Sun Maze AlphaAnimators so they use the custom opaque-at-full-opacity flag
                    {
                        u32 alphaAnimatorUIDs[] = {
                            // 0x412e1,
                            0x4148b,
                            0x4148c,
                            0x4148d,
                            // 0x4148e
                        };
                        for (u32 i = 0; i < ARRAYCOUNT(alphaAnimatorUIDs); i++) {
                            AlphaAnimator_Setup_Dinomod* alphaAnim = GET_MAPS_OBJECT(walledCity, alphaAnimatorUIDs[i]);
                            alphaAnim->opaqueAtMaxOpacity = TRUE;
                            alphaAnim->soundIDReverse = SOUND_7AF_Switch_Reset_Swoosh;

                            //Restore playing a sound when vanishing (this was moved to sfxPlayers previously, as a temporary bug fix)
                            alphaAnim->playSound = TRUE;
                            alphaAnim->soundID = SOUND_9FB_Illusory_Wall_Revealed;
                        }
                    }
                    
                    //Delete custom sfxPlayers that were used as a temporary fix for the AlphaAnimator DLL's sound-on-load bug
                    {
                        u32 customSfxPlayers[] = {
                            0xBE03008,
                            0xBE03009,
                            0xBE0300A,
                            0xBE0300B,
                            0xBE0300C
                        };

                        for (u32 i = 0; i < ARRAYCOUNT(customSfxPlayers); i++) {
                            reasset_map_objects_delete(walledCity, reasset_base_id(customSfxPlayers[i]));
                        }
                    }
                }

                //Set the "Maze Completed" gamebit as you pass through the exit doorway
                {
                    Trigger_Setup* plane = GET_MAPS_OBJECT(walledCity, 0x410f0);
                    plane->commands[4].condition = CMD_COND_IN | CMD_COND_RE_ENTER;
                    plane->commands[4].id = TRG_CMD_BITS;
                    plane->commands[4].paramCombined = TRG_GAMEBIT(BIT_WC_Sun_Temple_Maze_Solved, TRUE);
                }

                //Fade distances
                {
                    //Increase the last maze button's fade distance slightly, so it doesn't pop in
                    {
                        ObjSetup* button = GET_MAPS_OBJECT(walledCity, 0x414b7);
                        button->fadeFlags = OBJSETUP_FADE_CAMERA;
                        button->fadeDistance = FADE_DISTANCE(615);
                    }

                    //Increase the Sun Temple Maze Door's fade distance, so it doesn't vanish during the maze intro cutscene
                    {
                        ObjSetup* mazeDoor = GET_MAPS_OBJECT(walledCity, 0x41492);
                        mazeDoor->fadeFlags = OBJSETUP_FADE_CAMERA;
                        mazeDoor->fadeDistance = FADE_DISTANCE(955);
                    }

                    //Increase the Sun Temple Portal Spell door's fade distance, so you don't see the sky through it
                    {
                        ObjSetup* portalDoor = GET_MAPS_OBJECT(walledCity, 0x41494);
                        portalDoor->fadeFlags = OBJSETUP_FADE_CAMERA;
                        portalDoor->fadeDistance = FADE_DISTANCE(1100);
                    }
                }

                //Lock the main maze button after the maze is completed
                {
                    UseObj_Setup* button = GET_MAPS_OBJECT(walledCity, 0x41525);
                    button->gamebitEnabled = BIT_WC_Sun_Temple_Maze_Solved;
                    button->flags |= WCUseObj_FLAG_10_No_Targetting_When_Locked | WCUseObj_CUSTOMFLAG_2_Invert_GamebitUnlocked;

                    //Align this button's rotation exactly too (it was off by 1)
                    button->yaw = DEGREES_TO_ANGLE8(180);
                }
            }

            //Moon Temple Entrance Door (align exactly)
            {
                ObjSetup* moonEntrance = GET_MAPS_OBJECT(walledCity, 0x4133d);
                moonEntrance->x = 3008;
                moonEntrance->y = -1002;
                moonEntrance->z = -4057;

                MODELS_REPLACE_BASE(941, models_wcmoondoor);
            }

            //Moon Temple Lift
            {
                //Align exactly
                {
                    ObjSetup* moonLift = GET_MAPS_OBJECT(walledCity, 0x413a7);
                    moonLift->x = 3008;
                    moonLift->y = -1002;
                    moonLift->z = -4057;

                    MODELS_REPLACE_BASE(958, models_wcmoontemplelift);
                }

                //Add HITS lines so you can step out of the small pit (just in case)
                {
                    #define STEP (TrackLine_SETTINGB_Nonsolid | HITS_Clamber_Up)
                    #define TEMPLE_STEP_ANIMATORID 101

                    TrackLine lines[] = {
                        { HITS_A(488, -1012, 371), HITS_B(407, -1012, 371), .heightA = 12, .heightB = 12, .settingsA = 0, .settingsB = STEP, .animatorID = 111 },
                        { HITS_A(407, -1011, 420), HITS_B(488, -1011, 420), .heightA = 10, .heightB = 10, .settingsA = 0, .settingsB = STEP, .animatorID = TEMPLE_STEP_ANIMATORID },
                    };

                    for (u32 i = 0; i < ARRAYCOUNT(lines); i++) {
                        reasset_hits_set(wcTrkblk, reasset_base_id(629 - wcBlocksBase), reasset_base_id(8 + i), REASSET_BASE_NAMESPACE, &lines[i]);
                    }

                    //Add a HitAnimator for the line leading into the temple
                    {
                        HitAnimator_Setup hitA = {
                            .base = {
                                .objId = OBJ_HitAnimator,
                                .actExclusions1 = 0,
                                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                .fadeFlags = OBJSETUP_FADE_CAMERA,
                                .mapObjGroup = WC_ObjGroup7_Moon_Temple_Exterior,
                                .fadeDistance = 200,
                            },
                            COORDS_SETUP(3008, -1011, -4060),
                            .gamebitActivate = BIT_WC_Moon_Temple_Opened,
                            .mode = HITANIMATOR_MODE_HITS_ON,
                            .hitsAnimatorID = TEMPLE_STEP_ANIMATORID
                        };
                        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
                    }
                }

                //Add collision reinforcing the temple entrance 
                //(avoiding bug where the lift could clip you through it when running at the door's edges)
                {
                    #define TEMPLE_ENTRANCE_ANIMATORID 64

                    TrackLine line = { 
                        HITS_A(405, -1002, 438), 
                        HITS_B(490, -1002, 438), 
                        .heightA = 100, .heightB = 100, 
                        .settingsA = 0, .settingsB = HITS_1, 
                        .animatorID = TEMPLE_ENTRANCE_ANIMATORID 
                    };
                    reasset_hits_set(wcTrkblk, reasset_base_id(629 - wcBlocksBase), 
                    reasset_base_id(10), REASSET_BASE_NAMESPACE, &line);

                    //Add a HitAnimator for the line
                    {
                        HitAnimator_Setup hitA = {
                            .base = {
                                .objId = OBJ_HitAnimator,
                                .actExclusions1 = 0,
                                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                .fadeFlags = OBJSETUP_FADE_CAMERA,
                                .mapObjGroup = WC_ObjGroup7_Moon_Temple_Exterior,
                                .fadeDistance = 200,
                            },
                            COORDS_SETUP(3008, -983, -4042),
                            .gamebitActivate = BIT_WC_Moon_Temple_Opened,
                            .mode = HITANIMATOR_MODE_HITS_OFF,
                            .hitsAnimatorID = TEMPLE_ENTRANCE_ANIMATORID
                        };
                        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
                    }

                    //Add a HitAnimator for the door
                    {
                        HitAnimator_Setup hitA = {
                            .base = {
                                .objId = OBJ_HitAnimator,
                                .actExclusions1 = 0,
                                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                                .fadeFlags = OBJSETUP_FADE_CAMERA,
                                .mapObjGroup = WC_ObjGroup7_Moon_Temple_Exterior,
                                .fadeDistance = 200,
                            },
                            COORDS_SETUP(3008, -976.612, -4035.050),
                            .gamebitActivate = BIT_WC_Moon_Temple_Opened,
                            .mode = HITANIMATOR_MODE_SHAPE_OFF,
                            .blocksAnimatorID = TEMPLE_ENTRANCE_ANIMATORID
                        };
                        reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
                    }
                }
            }

            //Moon Temple Floor Tiles
            {
                //Align tiles exactly
                {
                    ObjSetupTweak tiles[] = {
                        { .uID = 0x415ff, VEC3F(3019, -1232, -3403) },
                        { .uID = 0x41600, VEC3F(3019, -1232, -3350) },
                        { .uID = 0x41601, VEC3F(3019, -1232, -3297) },
                        { .uID = 0x41602, VEC3F(3019, -1232, -3244) },

                        {.uID = 0x415fb, VEC3F(2966, -1232, -3403) },
                        {.uID = 0x415fc, VEC3F(2966, -1232, -3350) },
                        {.uID = 0x415fd, VEC3F(2966, -1232, -3297) },
                        {.uID = 0x415fe, VEC3F(2966, -1232, -3244) },

                        { .uID = 0x415f7, VEC3F(2913, -1232, -3403) },
                        { .uID = 0x415f8, VEC3F(2913, -1232, -3350) },
                        { .uID = 0x415fa, VEC3F(2913, -1232, -3297) },
                        { .uID = 0x415f9, VEC3F(2913, -1232, -3244) },

                        { .uID = 0x415f3, VEC3F(2835, -1232, -3403) },
                        { .uID = 0x415f4, VEC3F(2835, -1232, -3350) },
                        { .uID = 0x415f5, VEC3F(2835, -1232, -3297) },
                        { .uID = 0x415f6, VEC3F(2835, -1232, -3244) },

                        { .uID = 0x415ee, VEC3F(2782, -1232, -3403) },
                        { .uID = 0x415ef, VEC3F(2782, -1232, -3350) },
                        { .uID = 0x415f0, VEC3F(2782, -1232, -3297) },
                        { .uID = 0x415f1, VEC3F(2782, -1232, -3244) },

                        { .uID = 0x415ea, VEC3F(2704, -1232, -3403) },
                        { .uID = 0x415eb, VEC3F(2704, -1232, -3350) },
                        { .uID = 0x415ec, VEC3F(2704, -1232, -3297) },
                        { .uID = 0x415ed, VEC3F(2704, -1232, -3244) }
                    };

                    for (u32 i = 0; i < ARRAYCOUNT(tiles); i++) {
                        ObjSetup* tile = GET_MAPS_OBJECT(walledCity, tiles[i].uID);
                        tile->x = tiles[i].coords.x;
                        tile->y = tiles[i].coords.y;
                        tile->z = tiles[i].coords.z;
                    }
                }

                //Tweak floor tile's vertex positions very slightly (shift by 1 in negative X/Z), so the gaps are evenly divisible
                {
                    MODELS_REPLACE_BASE(974, models_wcfloortile);
                }

                //Move the last laser very slightly further down the hall, to match adjusted position of nearby vertices
                {
                    ObjSetup* laser = GET_MAPS_OBJECT(walledCity, 0x41615);
                    laser->x = 3057.990;
                }

                //Move the last two jump/grab HITS lines very slightly further down the hall, to match adjusted position of nearby vertices
                {
                    for (u32 i = 0; i < 2; i++) {
                        TrackLine* line = reasset_hits_get(wcTrkblk, reasset_base_id(628 - wcBlocksBase), 
                        reasset_base_id(16 + i));
                        line->Ax = 485;
                        line->Bx = 485;
                    }
                }

                //Fix a bug where you could see the skylight hall's semi-transparent light beams through the illusory wall 
                {
                    AlphaAnimator_Setup_Dinomod* alphaAnim = GET_MAPS_OBJECT(walledCity, 0x41688);
                    alphaAnim->mode = AlphaAnimator_MODE_0_Basic_Fade_and_Set_Gamebit;
                    alphaAnim->playSound = TRUE;
                    alphaAnim->opaqueAtMaxOpacity = TRUE;
                    alphaAnim->initialOpacity = 0xFF;
                    alphaAnim->goalOpacity = 0;
                    alphaAnim->fadeSpeed = 1;
                }

                //Wall Switch edits
                {
                    UseObj_Setup* wallSwitch = GET_MAPS_OBJECT(walledCity, 0x4168b);
                    //Increase the wall button's draw distance, so you can see it from the skylight hall
                    wallSwitch->base.fadeDistance = FADE_DISTANCE(1200);

                    //Lock the switch after the challenge is finished
                    wallSwitch->gamebitEnabled = BIT_WC_Moon_Temple_Hazards_Deactivated;
                    wallSwitch->flags |= WCUseObj_FLAG_10_No_Targetting_When_Locked | WCUseObj_CUSTOMFLAG_2_Invert_GamebitUnlocked;
                }
            }

            //Moon Temple: Skylight Hall
            {
                //Add HITS lines so you can step out of the small pit
                {
                    #define STEP (TrackLine_SETTINGB_Nonsolid | HITS_Clamber_Up)

                    TrackLine lines[] = {
                        { HITS_A(471, -1295, 538), HITS_B(471, -1295, 602), .heightA = 12, .heightB = 12, .settingsA = 0, .settingsB = STEP, .animatorID = 99 },
                        { HITS_A(471, -1295, 602), HITS_B(535, -1295, 602), .heightA = 12, .heightB = 12, .settingsA = 0, .settingsB = STEP, .animatorID = 99 },
                        { HITS_A(535, -1295, 602), HITS_B(535, -1295, 538), .heightA = 12, .heightB = 12, .settingsA = 0, .settingsB = STEP, .animatorID = 99 },
                        { HITS_A(535, -1295, 538), HITS_B(471, -1295, 538), .heightA = 12, .heightB = 12, .settingsA = 0, .settingsB = STEP, .animatorID = 99 },
                    };

                    for (u32 i = 0; i < ARRAYCOUNT(lines); i++) {
                        reasset_hits_set(wcTrkblk, reasset_base_id(633 - wcBlocksBase), reasset_auto_id(2 + i), REASSET_BASE_NAMESPACE, &lines[i]);
                    }
                }

                //Add subtle animation to the light beams
                {
                    TexScroll_Setup scroll = { 
                        .base = {
                            .objId = OBJ_texscroll,
                            .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                            .mapObjGroup = WC_ObjGroup9_Moon_Temple_Interior,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .fadeDistance = FADE_DISTANCE(BLOCKS_GRID_UNIT/2),
                        },
                        COORDS_SETUP(3703, -1127, -3270),
                        .textureIndex = 58,
                        .uSpeedA = 2,
                        .gamebitActivate = NO_GAMEBIT
                    };
                    reasset_map_objects_set(walledCity, 
                        reasset_auto_id(dinomodNs), &scroll, sizeof(TexScroll_Setup)
                    );
                }

                //Increase the Moon Temple Hall Door's fade distance, so it can always be seen in the hall outside it
                {
                    ObjSetup* moonDoor = GET_MAPS_OBJECT(walledCity, 0x4165A);
                    moonDoor->fadeFlags = OBJSETUP_FADE_CAMERA;
                    moonDoor->fadeDistance = FADE_DISTANCE(675);
                }

                //Increase the Moon Temple Portal Door's fade distance, so it can always be seen in the hall outside it
                {
                    ObjSetup* portalDoor = GET_MAPS_OBJECT(walledCity, 0x41642);
                    portalDoor->fadeFlags = OBJSETUP_FADE_CAMERA;
                    portalDoor->fadeDistance = FADE_DISTANCE(1085);
                }

                //Adjust cameraActions as you back out of the hall, so the camera doesn't get stuck above the exit
                {
                    Trigger_Setup* plane = GET_MAPS_OBJECT(walledCity, 0x41766);
                    plane->commands[1].paramCombined = 0x3d; //Camera pushes in close to player
                }
            }
        }

        //Central Temple - Shrine Transporter Chamber
        {
            //Fix a bug where the Shrine Transporter Chamber would appear to be raised if the block reloaded after the XYZAnimator initially animated it
            {
                XYZAnimator_Setup* xyzAnim = GET_MAPS_OBJECT(walledCity, 0x000417b5);
                xyzAnim->options = XYZAnimator_OPTION_Reanimate_on_Block_Reload;
            }

            //Remove HITS around Central Temple's Krazoa Shrine transporter when risen (fixing a bug where you'd climb over them on your way into the transporter)
            {
                #define TRANSPORTER_CHAMBER_HITS_ANIMATOR 0x54
                #define TRANSPORTER_CHAMBER_HITS_LINE_BASE 32

                //Add animatorID to relevant lines
                {
                    TrackLine* line;
                    ReAssetID blockIDCentralTempleMiddle = reasset_base_id(610 - wcBlocksBase);

                    for (u32 i = 0; i < 4; i++) {
                        line = reasset_hits_get(wcTrkblk, blockIDCentralTempleMiddle, 
                        reasset_base_id(TRANSPORTER_CHAMBER_HITS_LINE_BASE + i));

                        line->animatorID = TRANSPORTER_CHAMBER_HITS_ANIMATOR;
                    }
                }
            
                //Add HitAnimator for removing these lines
                {
                    HitAnimator_Setup hitA = {
                        .base = {
                            .objId = OBJ_HitAnimator,
                            .actExclusions1 = 0,
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = 200,
                            .fadeDistance = 200,
                            .x = 959.000,
                            .y = -413.000,
                            .z = -4799.000
                        },
                        .gamebitActivate = BIT_WC_Transporter_Chamber_Opened,
                        .mode = HITANIMATOR_MODE_HITS_OFF,
                        .hitsAnimatorID = TRANSPORTER_CHAMBER_HITS_ANIMATOR
                    };
                    reasset_map_objects_set(walledCity, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
                }
            }

            //Fix a bug where the edges of the Transporter pad were just high enough to warp you backwards awkwardly
            {
                TrackLine* line;
                ReAssetID blockIDCentralTempleMiddle = reasset_base_id(610 - wcBlocksBase);

                for (u32 i = 0; i < 8; i++) {
                    line = reasset_hits_get(wcTrkblk, blockIDCentralTempleMiddle, 
                    reasset_base_id(10 + i));

                    //Give the Transporter pad "hop" lines solidity, to prevent the back-warping
                    line->settingsB &= ~TrackLine_SETTINGB_Nonsolid;

                    //Ensure they're all at the same height too (one wasn't and it wouldn't activate as a result!)
                    line->Ay = line->By = -490;
                }
            }

            //Add a TriggerPlane that starts Walled City's music when leaving the transporter chamber (after returning from the Shrine)
            {
                Trigger_Setup plane = {
                    .base = {
                        .objId = OBJ_TriggerPlane,
                        .actExclusions1 = MAP_ACT(1),
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = FADE_DISTANCE(320),
                        .fadeDistance = FADE_DISTANCE(320),
                    },
                    COORDS_SETUP(961, -490, -4909),
                    .rotationY = TRIGGER_YAW(0),
                    .rotationX = DEGREES_TO_ANGLE8(0),
                    .sizeX = TRIGGER_SCALE(0.57),
                    .sizeY = 0x10,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = BIT_WC_Transporter_Chamber_Opened,
                    .bitFlagID = NO_GAMEBIT
                };
                ENTER_PLAY_MUSIC(0x80, &plane, 0);
                reasset_map_objects_set(walledCity, 
                    reasset_auto_id(dinomodNs), &plane, sizeof(plane));
            }

            //Add a TriggerPlane that loads/unloads the Objects inside the Transporter chamber
            {
                Trigger_Setup plane = {
                    .base = {
                        .objId = OBJ_TriggerPlane,
                        .actExclusions1 = MAP_ACT(1),
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = FADE_DISTANCE(640),
                        .fadeDistance = FADE_DISTANCE(640),
                    },
                    COORDS_SETUP(959, -545, -4799),
                    .rotationY = TRIGGER_YAW(0),
                    .rotationX = DEGREES_TO_ANGLE8(90),
                    .sizeX = TRIGGER_SCALE(2.8),
                    .sizeY = 0x10,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = BIT_WC_Transporter_Chamber_Opened,
                    .bitFlagID = NO_GAMEBIT
                };
                DIRECTIONAL_OBJGROUP_TOGGLE(WC_OBJGROUP_Shrine_Transporter_Chamber, &plane, 0, 1);
                reasset_map_objects_set(walledCity, 
                    reasset_auto_id(dinomodNs), &plane, sizeof(plane));
            }

            //Move the crate into the Shrine Transporter Chamber objGroup, 
            //so its LockIcon doesn't show up before the chamber's raised
            {
                ObjSetup* crate = GET_MAPS_OBJECT(walledCity, 0x00041124);
                crate->loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                crate->mapObjGroup = WC_OBJGROUP_Shrine_Transporter_Chamber;
                
                //Increase fade distance too (it used to be small enough to fade out during the warp sequence!)
                crate->fadeFlags = OBJSETUP_FADE_CAMERA;
                crate->fadeDistance = FADE_DISTANCE(305);
            }
        }
    }

    //Outskirts
    {
        //BLOCKS (Basic cleanup pass, tidying up broken UVs and some of the more serious gaps in meshes/collision)
        {
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 623, block623); //1
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 624, block624); //2
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 626, block626); //3
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 631, block631); //4
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 632, block632); //5
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 627, block627); //6
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 620, block620); //7
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 621, block621); //8
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 613, block613); //9
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 605, block605); //10
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 604, block604); //11
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 596, block596); //12
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 595, block595); //13
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 593, block593); //14
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 588, block588); //15
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 587, block587); //16
            BLOCKS_REPLACE_BASE(wcTrkblk, wcBlocksBase, 592, block592); //17
        }
    }

    //Edit objectGroup toggle TriggerPlanes to be directionally specific
    {
        Trigger_Setup* plane;

        //Approach route
        {
            plane = GET_MAPS_OBJECT(walledCity, 0x40beb); //90-degree bend after Queen EarthWalker's gateway
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup5_Central_Temple, plane, 0, 4);
            EMPTY_TRIGGER_COMMAND(plane, 0); //Don't load the central temple's objects until the player's a lot closer
        }

        //Central temple
        {
            plane = GET_MAPS_OBJECT(walledCity, 0x40dad); //Sun beacon temple entrance
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup0_Sun_Beacon_Tunnel, plane, 2, 5);

            plane = GET_MAPS_OBJECT(walledCity, 0x40dae); //Sun beacon tunnel exit
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup0_Sun_Beacon_Tunnel, plane, 2, 5);

            plane = GET_MAPS_OBJECT(walledCity, 0x4104c); //Moon beacon temple entrance
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup1_Moon_Beacon_Tunnel, plane, 2, 5);

            plane = GET_MAPS_OBJECT(walledCity, 0x4104f); //Moon beacon tunnel exit
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup1_Moon_Beacon_Tunnel, plane, 2, 5);

            plane = GET_MAPS_OBJECT(walledCity, 0x41052); //Boss lobby tunnel entrance (outdoors)
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup4_Boss_Lobby, plane, 2, 3);
            DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_OBJGROUP_Moon_Passageway_Door, plane, 4, 5);
            DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_OBJGROUP_Sun_Passageway_Door, plane, 6, 7);

            plane = GET_MAPS_OBJECT(walledCity, 0x41053); //Boss lobby entrance (indoors)
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup5_Central_Temple, plane, 2, 3); //TODO: does this mess up the post-boss sequence? KTrex enables ObjGroup 5 on defeat, so it should be okay?    
        }

        //Sun temple route
        {
            plane = GET_MAPS_OBJECT(walledCity, 0x41312); //Sun pushblocks approach
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup2_Sun_Pushblock_Puzzle, plane, 0, 5);
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup6_Sun_Temple_Exterior, plane, 6, 7);

            plane = GET_MAPS_OBJECT(walledCity, 0x41311); //Sun temple approach
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup2_Sun_Pushblock_Puzzle, plane, 0, 5);

            plane = GET_MAPS_OBJECT(walledCity, 0x41775); //Sun temple entry
            DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_ObjGroup6_Sun_Temple_Exterior, plane, 0, 1);
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup8_Sun_Temple_Interior, plane, 6, 7);
        }

        //Moon temple route
        {
            plane = GET_MAPS_OBJECT(walledCity, 0x4130e); //Moon pushblocks approach
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup3_Moon_Pushblock_Puzzle, plane, 0, 5);
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup7_Moon_Temple_Exterior, plane, 6, 7);

            plane = GET_MAPS_OBJECT(walledCity, 0x4130f); //Moon temple approach
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup3_Moon_Pushblock_Puzzle, plane, 0, 6);

            plane = GET_MAPS_OBJECT(walledCity, 0x41604); //Moon temple entry
            DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(WC_ObjGroup7_Moon_Temple_Exterior, plane, 6, 7);
            DIRECTIONAL_OBJGROUP_TOGGLE(WC_ObjGroup9_Moon_Temple_Interior, plane, 2, 3);
        }
    }

    // Fix curves down in the moonstone/sunstone holder room
    {
        CurveSetup* curve;

        curve = GET_MAPS_OBJECT(walledCity, 0x40F39);
        curve->base_type24.linkWalkGroups[1] = 132; // missing walk group link (lets tricky leave the room)

        curve = GET_MAPS_OBJECT(walledCity, 0x40F3A);
        curve->unk3 = 0;
        curve->base_type24.linkWalkGroups[0] = 132;
        // i'm not totally sure why this needs to be zero, but tricky can't enter the room otherwise. it really should
        // be 1 i think but something about the route logic doesn't like that this is a dead-end.
        curve->unk1B = 0;

        // shrink walk group so tricky doesn't get stuck in mid-air on the boss room entrance
        curve = GET_MAPS_OBJECT(walledCity, 0x410BB);
        curve->base_type26.unk7 = -1;
        curve->type26.unk31 = -1;
    }
}

static void walled_city_resolve(void) {
    ReAssetID walledCity = reasset_base_id(MAP_WALLED_CITY);

    ReAssetResolveMap curveResolveMap = reasset_map_objects_get_curve_resolve_map();
    s32 customCurve1UID = reasset_resolve_map_lookup(curveResolveMap, shCustomCurve1ID);

    // Link vanilla curves to custom curves in SH -> WC connection area
    {
        CurveSetup* curve;

        curve = reasset_map_objects_get(walledCity, reasset_base_id(0x40EE6), NULL);
        curve->links[0] = customCurve1UID;
    }
}

static void shrine_fxemit_modifications(void) {
    // Remove 'disable' gamebit 0x5 for some shrine FXEmits. Ensures they don't get disabled after picking up a CCgrub.
    // The other shrines don't have disable gamebits for their emitters.
    static s32 mapIDs[] = { MAP_SHRINE_DISCOVERY_FALLS, MAP_SHRINE_MOON_MOUNTAIN_PASS, MAP_SHRINE_DIAMOND_BAY };

    for (u32 i = 0; i < ARRAYCOUNT(mapIDs); i++) {
        ReAssetID mapID = reasset_base_id(mapIDs[i]);

        ReAssetIterator iterator = reasset_map_objects_create_iterator(mapID);
        ReAssetID id;
        while (reasset_iterator_next(iterator, &id)) {
            ObjSetup* setup = reasset_map_objects_get(mapID, id, NULL);
            if (setup->objId == OBJ_FXEmit) {
                FXEmit_Setup* fxemit = (FXEmit_Setup*)setup;
                if (fxemit->disableGamebit == 0x5) {
                    fxemit->disableGamebit = -1;
                }
            }
        }
        reasset_iterator_destroy(iterator);
    }
}

/** Adding HitAnimators and HITS line tags in WM's main room to toggle the ledge grab lines at WM_Platform's upper destination */
static void warlock_mountain_platform_additions(void) {
    //Repurposing these lift gamebits to keep track of the ledge grab HitAnimators
    #define LIFT_NEAR_TOP_GAMEBIT_KRYSTAL BIT_322
    #define LIFT_NEAR_TOP_GAMEBIT_SABRE   BIT_369

    ReAssetID warlockMountain = reasset_base_id(MAP_WARLOCK_MOUNTAIN);

    // Add two HitAnimators to the upper tier of Warlock Mountain's main chamber, 
    // for toggling the ledge grab lines at the lifts' upper destinations 
    for (s32 i = 0; i < 2; i++) {
        HitAnimator_Setup hitAnimator = {
            .base = {
                .objId = OBJ_HitAnimator,
                .actExclusions1 = 0,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 10,
                .fadeDistance = 10
            },
            .mode = HitAnimator_Mode_HITS | HitAnimator_Mode_Invert, //HITS line switched off when gamebit set
            .hitsAnimatorID = 8 //tag for the ledge grab line
        };

        switch (i) {
            case 0:
                //Krystal side
                hitAnimator.base.x = 1369.1f;
                hitAnimator.base.y = 472.0f;
                hitAnimator.base.z = 2692.4f;
                hitAnimator.gamebitActivate = LIFT_NEAR_TOP_GAMEBIT_KRYSTAL;
                break;
            case 1:
                //Sabre side
                hitAnimator.base.x = 1186.8f;
                hitAnimator.base.y = 472.0f;
                hitAnimator.base.z = 1793.0f;
                hitAnimator.gamebitActivate = LIFT_NEAR_TOP_GAMEBIT_SABRE;
                break;
        }

        reasset_map_objects_set(warlockMountain, reasset_auto_id(dinomodNs), &hitAnimator, sizeof(hitAnimator));
    }
}
static void warlock_mountain_platform_modifications(void) {
    ReAssetID wlTrkblk = reasset_base_id(15);

    // Modify the ledge grab HITS lines at the lifts' upper destinations, adding HitAnimator tags
    TrackLine* line;

    //Krystal's side
    line = reasset_hits_get(wlTrkblk, reasset_base_id(459 - 438), reasset_base_id(0));
    line->animatorID = 8;

    //Sabre's side
    line = reasset_hits_get(wlTrkblk, reasset_base_id(447 - 438), reasset_base_id(0));
    line->animatorID = 8;
}

static void warlock_mountain_modifications(void) {
    ReAssetID wm = reasset_base_id(MAP_WARLOCK_MOUNTAIN);
    ReAssetID wmTrkblk = reasset_base_id(15);
    int wmBlocksBase = 438;

    // Clear triggered bit field from dinomod WL_seqpoint for spirit 7. This bit won't get set anyway due
    // to the seq warp changing the map before WL_seqpoint gets a chance to set it. We've changed the bit
    // for this anyway for recomp.
    {
        WL_seqpoint_Setup* spirit7Seqpoint = reasset_map_objects_get(wm, reasset_base_id(0x45661), NULL);
        spirit7Seqpoint->triggeredBit = NO_GAMEBIT;
    }

    //Ensure that the Warp Crystal draws above nearby wall torches when collected 
    //(The modgfx flames will still draw over them though, but at least this is an improvement!)
    {
        ReAssetID objectIndex;

        reasset_object_indices_get(
            reasset_base_id(OBJ_WL_WallTorch), 
            &objectIndex
        );

        //Remove forced transparent draw order from the torch model, since it's opaque anyway
        ObjDef* torch = reasset_objects_get(objectIndex, NULL);
        torch->flags &= ~OBJDEF_FORCE_TRANSPARENT_DRAW_ORDER;
    }

    // HITS Edits - Krystal Side 
    {
        //Randorn Hall Antechamber
        {
            TrackLine* line;
            ReAssetID blockIDRandornHallAntechamber = reasset_base_id(441 - wmBlocksBase);

            //Fix not being able to clamber up onto the ledge to the left of the big door
            {
                line = reasset_hits_get(wmTrkblk, blockIDRandornHallAntechamber, 
                    reasset_base_id(5));

                line->settingsB = HITS_Clamber_Up;
            }
        }
    }
}

static void dragon_rock_upper_modifications(void) {
    ReAssetID drTop = reasset_base_id(MAP_DRAGON_ROCK_TOP);

    // Remove static spawns of DR_EarthWarrior (they were leftover from testing, the one you save in DR lower remains)
    reasset_map_objects_delete(drTop, reasset_base_id(0x338CB));
    reasset_map_objects_delete(drTop, reasset_base_id(0x33984));
    reasset_map_objects_delete(drTop, reasset_base_id(0x406A1));

    // Only enable callpads after the Earth Warrior has been brought to the surface (normally they are always enabled)
    Generic_Setup* callpad;
    callpad = reasset_map_objects_get(drTop, reasset_base_id(0x4033C), NULL);
    callpad->bitB = 0x656;
    callpad = reasset_map_objects_get(drTop, reasset_base_id(0x4059C), NULL);
    callpad->bitB = 0x656;

    // Change partfx ID of emitters on the pressure pad dig spots to something that actually exists
    // TODO: the chosen partfx here is arbitrary, there's likely a better one to pick
    {
        FXEmit_Setup* fxemit;

        fxemit = reasset_map_objects_get(drTop, reasset_base_id(0x353AC), NULL);
        fxemit->id = 0x6DC;
        fxemit = reasset_map_objects_get(drTop, reasset_base_id(0x40497), NULL);
        fxemit->id = 0x6DC;
        fxemit = reasset_map_objects_get(drTop, reasset_base_id(0x404B2), NULL);
        fxemit->id = 0x6DC;
    }

    // Walk group fixes
    {
        CurveSetup* curve;

        curve = GET_MAPS_OBJECT(drTop, 0x409C3); // entrance from wg
        curve->unk1A = 16;
        curve = GET_MAPS_OBJECT(drTop, 0x409D8); // before hill to laser cannon
        curve->unk1A = 28;
        curve = GET_MAPS_OBJECT(drTop, 0x409DA); // on hill with laser cannon
        curve->unk1A = 12;
        curve = GET_MAPS_OBJECT(drTop, 0x409E1); // before first breakable wall to the cloudrunner area
        curve->unk1A = 10;
        curve = GET_MAPS_OBJECT(drTop, 0x409FE); // in tunnel from cloudrunner area to dr bottom
        curve->unk1A = 9;
    }
}

static void dragon_rock_bottom_modifications(void) {
    ReAssetID drBot = reasset_base_id(MAP_DRAGON_ROCK_BOTTOM);

    // Increase barrel load distance so it doesn't despawn before the pressure pads, otherwise the pad will go back
    // up and the player will be unable to activate all three at the same time. Note that this is really only an issue
    // for the pad by the lake with the turrent in the middle. The other pads have load distances similar to the barrel
    // and despawn fast enough to not have a chance to go back up.
    {
        ObjSetup* cfBarrel = reasset_map_objects_get(drBot, reasset_base_id(0x34AD3), NULL);
        cfBarrel->loadDistance = 127;
    }

    // Walk group fixes
    {
        CurveSetup* curve;

        curve = GET_MAPS_OBJECT(drBot, 0x40A14); // in tunnel to main dr bottom area
        curve->unk1A = 32;
        curve = GET_MAPS_OBJECT(drBot, 0x40A04); // in earthwarrior room
        curve->unk1A = 20;
        curve = GET_MAPS_OBJECT(drBot, 0x40A06); // in earthwarrior room
        curve->unk1A = 26;
    }
}

/** Change the fade settings of the GP_ShrinePillar so they're visible across Golden Plains 
  * (they're fairly low-poly, should be grand even on N64!) */
static void golden_plains_modifications(void) {
    ReAssetID mapID = reasset_base_id(MAP_GOLDEN_PLAINS);

    ReAssetIterator iterator = reasset_map_objects_create_iterator(mapID);
    ReAssetID id;
    while (reasset_iterator_next(iterator, &id)) {
        ObjSetup* setup = reasset_map_objects_get(mapID, id, NULL);
        if (setup->objId == OBJ_GP_PillarDoor || setup->objId == OBJ_GP_ShrinePillar) {
            setup->fadeFlags = OBJSETUP_FADE_MANUAL;
        }
    }
    reasset_iterator_destroy(iterator);
}

/** Makes sure collectables have objectIDs for the animObj that should appear when they're collected */
static void collectables_animobj_patch(void) {
    typedef struct {
        u32 objIndexID; //the collectable object
        u32 animObjID;  //the objectID of the animObj to show during the item collection cutscene
    } Object_AnimObj_Pair;

    Object_AnimObj_Pair collectables[] = {
        {OBJ_SC_golden_nugge, OBJ_CCgolden_nugget}, //Shiny Nugget (SwapStone Circle)
        {OBJ_CCgoldnuggetPic, OBJ_CCgolden_nugget}  //Shiny Nugget (Cape Claw)
    };

    ReAssetID objectIndex;
    ObjDef* objDef;
    CollectableDef* collectable;

    for (u32 i = 0; i < ARRAYCOUNT(collectables); i++) {
        reasset_object_indices_get(
            reasset_base_id(collectables[i].objIndexID), 
            &objectIndex
        );

        objDef = reasset_objects_get(objectIndex, NULL);
        if (!objDef) {
            recomp_eprintf("[ASSETS.C] Couldn't find objDef for objIndex %x\n", collectables[i].objIndexID);
            continue;
        }

        if ((u32)objDef->collectableDef == 0) {
            recomp_eprintf("[ASSETS.C] Couldn't find collectableDef for %s\n", objDef->name);
            continue;
        }

        collectable = (CollectableDef*)((u32)objDef + (u32)objDef->collectableDef);
        collectable->seqObjectID = collectables[i].animObjID;
        // recomp_printf("Patched %s!\n", objDef->name);
    } 
}

static void cape_claw_modifications(void) {
    ReAssetID capeClaw = reasset_base_id(MAP_CAPE_CLAW);

    // Causes Cape Claw's Shiny Nugget to increment the same gamebit used by SwapStone Circle's Shiny Nuggets
    {
        Collectable_Setup* gold = (Collectable_Setup*)reasset_map_objects_get(capeClaw, 
                reasset_base_id(0x42DFD), NULL);
        if (gold->base.objId == OBJ_CCgoldnuggetPic) {
            gold->gamebitCount = BIT_627;
        }
    }

    // Stop creating spray particles after Kyte pulls lever (gamebit moved to ObjSetup to make patch more reusable)
    {
        u32 waterFallSprays[] = {0x42E2C, 0x42E2D, 0x42E2E};

        for (u8 i = 0, end = ARRAYCOUNT(waterFallSprays); i < end; i ++) {
            WaterFallSpray_Setup* spray = (WaterFallSpray_Setup*)reasset_map_objects_get(capeClaw, 
                    reasset_base_id(waterFallSprays[i]), NULL);
            if (spray->base.objId == OBJ_WaterFallSpray) {
                spray->gamebit = BIT_144;
            }
        }
    }

    // Change CC riverflow between the fruit tree and the golden nugget cave (along the shore) to ignore logs. This
    // riverflow is great for stopping the player from leaving the shore but makes it unnecessarily difficult to get
    // to the golden nugget cave with the log.
    {
        Riverflow_Setup* riverflow = reasset_map_objects_get(capeClaw, reasset_base_id(0x300A9), NULL);
        riverflow->flags = 0xFE; // ignore log but not player
    }

    // Edit outer CC riverflows to prevent the player from leaving the area
    {
        Riverflow_Setup* riverflow;

        // Shift the one close to the golden nugget cave a little closer
        riverflow = reasset_map_objects_get(capeClaw, reasset_base_id(0x300AC), NULL);
        riverflow->base.x = 1804.66f;
        riverflow->base.z = 2110.17f;

        // Crank up the size of the one closer to the hightop
        riverflow = reasset_map_objects_get(capeClaw, reasset_base_id(0x304ED), NULL);
        riverflow->range = 200;

        // New riverflow to fill in a gap
        Riverflow_Setup newRiverflow = {
            .base = {
                .objId = OBJ_DFriverflow,
                .actExclusions1 = 0xF8,
                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .mapObjGroup = 1,
                .fadeDistance = 0,
                .x = 1370.0f,
                .y = -277.0f,
                .z = 1960.0f
            },
            .yaw = 0,
            .range = 0xFF,
            .flags = 0xFF,
            .toggleGamebit = -1
        };

        reasset_map_objects_set(capeClaw, reasset_auto_id(dinomodNs), &newRiverflow, sizeof(newRiverflow));
    }
}

/** (CURRENTLY UNUSED) Adds jetbike fuel refills around Golden Plains, only showing up in Act 3 */
PRAGMA_IGNORE_PUSH("-Wunused")
static void golden_plains_fuel_additions(void) {
    ReAssetID mapID = reasset_base_id(MAP_GOLDEN_PLAINS);

    typedef struct {
    /*00*/ ObjSetup base;
    /*18*/ u8 _unk18;
    /*19*/ u8 _unk19;
    /*1A*/ s16 unk1A;
    /*1C*/ u8 _unk1C;
    /*1D*/ u8 _unk1D;
    /*1E*/ s16 gamebit;
    } CRFuelTank_Setup;

    typedef struct {
        Vec3f coords;
    } CustomFuel;

    CustomFuel fuelData[20] = {
        {VEC3F(3638.878, 278.484, 2340.379)},
        {VEC3F(4026.011, 427.872, 1896.975)},
        {VEC3F(4305.506, 450.573, 1843.973)},
        {VEC3F(4555.718, 442.071, 1663.649)},
        {VEC3F(4683.737, 335.360, 2100.510)},
        {VEC3F(4756.052, 316.182, 766.135)},
        {VEC3F(4507.222, 295.304, 598.087)},
        {VEC3F(3078.822, 304.259, 357.186)},
        {VEC3F(2208.539, 310.000, 588.102)},
        {VEC3F(2275.768, 257.000, 1167.243)},
        {VEC3F(2678.663, 246.000, 1656.635)},
        {VEC3F(2935.286, 190.358, 2138.605)},
        {VEC3F(3249.799, 321.815, 2329.280)},
        {VEC3F(2738.000, 362.000, 1538.000)},
        {VEC3F(2586.000, 388.000, 1065.000)},
        {VEC3F(2604.000, 365.000, 640.000)},
        {VEC3F(2391.022, 310.655, 2007.850)},
        {VEC3F(2391.022, 310.655, 2007.850)},
        {VEC3F(2086.857, 120.619, 2888.839)},
        {VEC3F(2681.164, 212.499, 2171.146)},
    };

    //Insert the new objects
    for (u32 i = 0; i < ARRAYCOUNT(fuelData); i++) {
        CRFuelTank_Setup fuel = {
            .base = {
                .objId = OBJ_CRFuelTank,
                .actExclusions1 = ~MAP_ACT(3),
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 140,
                .fadeDistance = 140,
                .x = fuelData[i].coords.x,
                .y = fuelData[i].coords.y,
                .z = fuelData[i].coords.z
            },
            .unk1A = 0x12C,
            .gamebit = NO_GAMEBIT
        };
        reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &fuel, sizeof(fuel));
    }
}
PRAGMA_IGNORE_POP()

#define BOULDER_BIT DINOMOD_BIT_920_SH_BoulderBlownUp
#define RIVER_BIT DINOMOD_BIT_921_SH_RiverUnblocked
#define VINES_BIT DINOMOD_BIT_922_SH_Well_LilyPondVinesUnblocked
#define BOULDER_SEQ_BIT DINOMOD_BIT_92C_SH_River_Seq_Has_Played

static void swapstone_hollow_additions(void) {
    ReAssetID mapID = reasset_base_id(MAP_SWAPSTONE_HOLLOW);
    ReAssetID shTrkblk = reasset_base_id(12);
    int sHollowBlocksBase = 345;

    //Add a SHseqobject to play an unused cutscene when Sabre leaves the shop (found by jeebs2kx)
    {
        SeqObj_Setup objSeq = {
            .base = {
                .objId = OBJ_SHseqobject,
                .actExclusions1 = 0,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 50,
                .fadeDistance = 50,
                .x = 2529.7,
                .y = -636,
                .z = 1413.7
            },
            .gamebitPlay = BIT_SP_Exiting_Shop,
            .gamebitHasPlayed = NO_GAMEBIT,
            .yaw = 0,
            .playbackOptions = 8,
            .seqIndex = 9,
            .replayActorMask = 1,
            .warpID = 0
        };
        reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &objSeq, sizeof(objSeq));
    }

    //Add a TriggerTime object as well, to make sure the "Exiting Shop" gamebit unsets while near the SwapStone
    {
        Trigger_Setup tTime = {
            .base = {
                .objId = OBJ_TriggerTime,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 50,
                .fadeDistance = 50,
                .x = 2529.7,
                .y = -616,
                .z = 1413.7
            },
            .commands = {
                {
                    .condition = CMD_COND_IN,
                    .id = TRG_CMD_BITS,
                    .paramCombined = TRG_GAMEBIT(BIT_SP_Exiting_Shop, FALSE)
                },
            },
            .timerDuration = 60,
            .bitFlagID = NO_GAMEBIT
        };

        reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &tTime, sizeof(tTime));
    }

    //Add SHBoulders blocking the waterfall near Rocky 
    //(One for each side of the opening, to give the illusion that you're seeing the back of the boulder)
    {
        SHboulder_Setup boulders[2] = {
            {COORDS_SETUP(2410.9, -654.8, 956.3), .scale = 146, .yaw = DEGREES_TO_ANGLE8(34.3f), .pitch = DEGREES_TO_ANGLE8(0.9f), .invincible = FALSE, .debris = FALSE}, //Inner side (Rocky's pond)
            {COORDS_SETUP(2383.0, -642.7, 922.0), .scale = 141, .yaw = DEGREES_TO_ANGLE8(21.0f), .pitch = 0,                       .invincible = TRUE,  .debris = TRUE},  //Outer side
        };

        for (u32 i = 0; i < ARRAYCOUNT(boulders); i++) {
            SHboulder_Setup* boulder = &boulders[i];
            boulder->base.objId = OBJ_SHboulder;
            boulder->base.actExclusions1 = ~MAP_ACT(1);
            boulder->base.loadFlags = OBJSETUP_LOAD_MAIN;
            boulder->base.fadeFlags = OBJSETUP_FADE_CAMERA;
            boulder->base.loadDistance = 170;
            boulder->base.fadeDistance = 170;
            boulder->gamebitGone = BOULDER_BIT;
            reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), boulder, sizeof(SHboulder_Setup));
        }
    }

    //Add HITS lines around the SHboulder near Rocky, to help stabilise player collision around it
    {
        ReAssetID blockIDRockyWaterfall = reasset_base_id(351 - sHollowBlocksBase);
        #define BOULDER_HITS_ANIMATOR 0xB0

        Vec3f points[] = {
            VEC3F(531, -691, 296),
            VEC3F(518, -691, 328),
            VEC3F(491, -691, 347),
            VEC3F(459, -691, 349)
        };

        for (u32 i = 0, count = ARRAYCOUNT(points); i < count - 1; i++) {
            TrackLine line = {
                .Ax = points[i].x,
                .Ay = points[i].y,
                .Az = points[i].z,

                .Bx = points[(i + 1) % count].x,
                .By = points[(i + 1) % count].y,
                .Bz = points[(i + 1) % count].z,

                .heightA = 60,
                .heightB = 60,

                .settingsA = 0,
                .settingsB = HITS_1,

                .animatorID = BOULDER_HITS_ANIMATOR,
            };
            reasset_hits_set(shTrkblk, blockIDRockyWaterfall, reasset_auto_id(40 + i), REASSET_BASE_NAMESPACE, &line);
        }
    
        //Add HitAnimator for removing these lines
        {
            HitAnimator_Setup hitA = {
                .base = {
                    .objId = OBJ_HitAnimator,
                    .actExclusions1 = 0, //NOTE: HITS line needs controlling regardless of current Act
                    .loadFlags = OBJSETUP_LOAD_MAIN,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .loadDistance = 30,
                    .fadeDistance = 30,
                    .x = 2418.481,
                    .y = -618.471,
                    .z = 967.463
                },
                .gamebitActivate = BOULDER_BIT,
                .mode = HITANIMATOR_MODE_HITS_OFF,
                .hitsAnimatorID = BOULDER_HITS_ANIMATOR
            };
            reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
        }
    }

    //Add an ObjectGroup (#21) for the reflection pool cave
    {
        #define OBJGROUP_REFLECTION_POOL 21

        //Add two TriggerPlanes for loading/unloading the group (two to cover different approach routes)
        {
            Trigger_Setup groupPlanes[] = {
                {COORDS_SETUP(2690.560, -628,     1920),     .rotationY = TRIGGER_YAW(180), .sizeX = TRIGGER_SCALE(0.521)},
                {COORDS_SETUP(2939.537, -636.972, 2104.399), .rotationY = TRIGGER_YAW(83),  .sizeX = TRIGGER_SCALE(0.521)},
            };

            for (int i = 0, end = ARRAYCOUNT(groupPlanes); i < end; i++) {
                Trigger_Setup* plane = &groupPlanes[i];
                plane->base.objId = OBJ_TriggerPlane,
                plane->base.loadFlags = OBJSETUP_LOAD_MAIN,
                plane->base.fadeFlags = OBJSETUP_FADE_MAIN,
                plane->base.loadDistance = 0x40,
                plane->base.fadeDistance = 0x40,

                DIRECTIONAL_OBJGROUP_TOGGLE(OBJGROUP_REFLECTION_POOL, plane, 0, 1);

                plane->sizeY = 0x10;
                plane->sizeZ = 0x10;
                plane->conditionBitFlagIDs[0] = NO_GAMEBIT;
                plane->bitFlagID = NO_GAMEBIT;

                reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), plane, sizeof(Trigger_Setup));
            }
        }

        //Add SHbarrelcreator for blowing up the boulder after Tricky learns Flame
        {
            SHBarrelcreator_Setup barrel = {
                .base = {
                    .objId = OBJ_SHbarrelcreator,
                    .actExclusions1 = ~MAP_ACT(1),
                    .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .mapObjGroup = OBJGROUP_REFLECTION_POOL,
                    .fadeDistance = 140,
                    .x = 2244.0f,
                    .y = -676.0f,
                    .z = 2299.0f
                },
                .searchDistance = 0xFF,
                .gamebitStop = BOULDER_BIT,
                .yaw = (-13000) >> 8
            };
            reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &barrel, sizeof(barrel));
        }

        //Add a SharpClaw guarding the barrel
        {
            Baddie_Setup sharpClaw = {
                .base = {
                    .objId = OBJ_ClubSharpClaw,
                    .quarterSize = sizeof(Baddie_Setup)/4,
                    .actExclusions1 = ~MAP_ACT(1),
                    .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .mapObjGroup = OBJGROUP_REFLECTION_POOL,
                    .fadeDistance = 140,
                    .x = 2370.327f,
                    .y = -674.900f,
                    .z = 2259.521f,
                    .uID = 0 //set by reasset
                },
                .unk18 = -1,
                .unk1A = -1,
                .unk1C = -1,
                .unk22 = 1,
                .initialWeaponID = 3,
                .unk29 = 14,
                .unk2C = 72,
                .unk2E = -1,
                .unk2F = 1,
                .unk30 = -1,
                .quarterHitpoints = 6
            };
            reasset_map_objects_set(mapID, reasset_id(dinomodNs, UID_SH_BurrowsSharpClaw), &sharpClaw, sizeof(sharpClaw));
        }
    }

    //Add HITS lines to help pen the SharpClaw in
    {
        ReAssetID blockIDReflectionPool = reasset_base_id(358 - sHollowBlocksBase);

        Vec3f points[] = {
            VEC3F(415, -680, 331),
            VEC3F(437, -680, 376),
            VEC3F(480, -680, 379),
            VEC3F(519, -680, 319),
            VEC3F(500, -680, 278),
            VEC3F(443, -680, 304),
        };
        for (int i = 0, count = ARRAYCOUNT(points); i < count; i++) {
            TrackLine line = {
                .Ax = points[i].x,
                .Ay = points[i].y,
                .Az = points[i].z,

                .Bx = points[(i + 1) % count].x,
                .By = points[(i + 1) % count].y,
                .Bz = points[(i + 1) % count].z,

                .heightA = 80,
                .heightB = 80,

                .settingsA = 0xb,
                .settingsB = HITS_1,
            };
            reasset_hits_set(shTrkblk, blockIDReflectionPool, reasset_auto_id(14 + i), REASSET_BASE_NAMESPACE, &line);
        }
    }    

    //Add a SHseqobject to play a custom sequence
    {
        SeqObj_Setup objSeq = {
            .base = {
                .objId = OBJ_SHseqobject,
                .actExclusions1 = 0,
                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                .fadeFlags = OBJSETUP_FADE_MAIN,
                .mapObjGroup = 0,
                .fadeDistance = 0xFF,
                .x = 2432,
                .y = -532,
                .z = 888
            },
            .gamebitPlay = BOULDER_BIT,
            .gamebitHasPlayed = BOULDER_SEQ_BIT,
            .yaw = 0,
            .playbackOptions = SEQOBJ_OPTIONS_AutoHasPlayed_Set_After_Sequence, //wait until end of sequence to set gamebit
            .seqIndex = 10,
            .replayActorMask = 1,
            .warpID = 0
        };
        reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &objSeq, sizeof(objSeq));
    }

    //Add HitAnimators for removing tangible parts of the water
    {
        HitAnimator_Config hitAnimatorData[] = {
            {VEC3F(2369.237, -620,  737.118),   RIVER_BIT, 1, FALSE, TRUE, TRUE}, //block351 (waterfall near Rocky)
            {VEC3F(2119.723, -620,  477.954),   RIVER_BIT, 1, FALSE, TRUE, TRUE}, //block347 (river bend with log dockpoint)
            {VEC3F(1588.987, -620,  436.598),   RIVER_BIT, 1, FALSE, TRUE, TRUE}, //block360 (river section beside 4 White Mushrooms)
            {VEC3F(1158.884, -620,  538.609),   RIVER_BIT, 1, FALSE, TRUE, TRUE}, //block346 (river crossing, Queen EarthWalker side)
            {VEC3F(903.856,  -620,  789.503),   RIVER_BIT, 1, FALSE, TRUE, TRUE}, //block349 (river crossing, well side)
            {VEC3F(590.928,  -620,  965.955),   RIVER_BIT, 1, FALSE, TRUE, TRUE}, //block989 (Diamond Bay waterfall basin 1) (upper river)
            {VEC3F(285.865,  -1000, 994.401),   RIVER_BIT, 3, FALSE, TRUE, TRUE}, //                                         (rapids)
            {VEC3F(557.214,  -825,  1013.432),  RIVER_BIT, 1, TRUE, FALSE, TRUE}, //                                         (ledge-grab HITS line)
            {VEC3F(180.215,  -1000, 1625.786),  RIVER_BIT, 3, FALSE, TRUE, TRUE}, //block995 (Diamond Bay river bend)
            {VEC3F(-263.215, -1000, 1740.963),  RIVER_BIT, 3, FALSE, TRUE, TRUE}, //block994 (Diamond Bay waterfall basin 2) (water)
        };

        for (u32 i = 0; i < ARRAYCOUNT(hitAnimatorData); i++) {
            HitAnimator_Config* data = &hitAnimatorData[i];
            HitAnimator_Setup hitA = {
                .base = {
                    .objId = OBJ_HitAnimator,
                    .actExclusions1 = (data->isBlocksAnimator == FALSE) ? 0 : ~MAP_ACT(1), //NOTE: HITS line needs controlling regardless of current Act
                    .loadFlags = OBJSETUP_LOAD_LEVEL,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .loadDistance = 140,
                    .fadeDistance = 140,
                    .x = data->coords.x,
                    .y = data->coords.y,
                    .z = data->coords.z
                },
                .gamebitActivate = data->gamebit,
                .mode = hitAnimator_configureModeFlags(
                    data->removeWhenSet, data->isBlocksAnimator, data->affectVisibility),
                .hitsAnimatorID =   (data->isBlocksAnimator == FALSE) * data->animatorID,
                .blocksAnimatorID = (data->isBlocksAnimator == TRUE)  * data->animatorID
            };
            reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
        }
    }

    //Add VisAnimators for removing intangible parts of the water
    {
        typedef struct {
            Vec3f coords;
            s16 gamebit;
            u8 animatorID;
            u8 removeWhenSet;
        } VisAnimators;

        VisAnimators visAnimatorData[] = {
            {VEC3F(2371.953, -620,  765.635),  RIVER_BIT, 2, FALSE},  //block351 (waterfall near Rocky)
            {VEC3F(501.871,  -620,  981.222),  RIVER_BIT, 2, FALSE},  //block989 (Diamond Bay waterfall basin 1) (waterfall)
            {VEC3F(261.545,  -1000, 995.373),  RIVER_BIT, 4, FALSE},  //                                         (rapids foam)
            {VEC3F(163.287,  -1000, 1638.482), RIVER_BIT, 4, FALSE},  //block995 (Diamond Bay river bend)        (rapids foam)
            {VEC3F(-230.137, -1000, 1740.963), RIVER_BIT, 2, FALSE},  //block994 (Diamond Bay waterfall basin 2) (waterfall)
            {VEC3F(-287.761, -1000, 1740.963), RIVER_BIT, 4, FALSE},  //block994 (Diamond Bay waterfall basin 2) (rapids foam)
        };

        //Insert the new objects
        for (u32 i = 0; i < ARRAYCOUNT(visAnimatorData); i++) {
            VisAnimators* data = &visAnimatorData[i];
            VisAnimator_Setup visA = {
                .base = {
                    .objId = OBJ_VisAnimator,
                    .actExclusions1 = ~MAP_ACT(1),
                    .loadFlags = OBJSETUP_LOAD_LEVEL,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .loadDistance = 140,
                    .fadeDistance = 140,
                    .x = data->coords.x,
                    .y = data->coords.y,
                    .z = data->coords.z
                },
                .animatorID1 = data->animatorID,
                .gamebitID = data->gamebit,
                .initialVisibility = data->removeWhenSet
            };

            reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &visA, sizeof(visA));
        }
    }

    //Add TexScrolls for the waterfall leading down to Diamond Bay
    {
        TexScroll_Setup texScrollData[] = {
            {.base.x = 563.975, .base.y = -671.187, .base.z = 961.741, .textureIndex = 30, RIVER_BIT, 0, 3, 0,  7, 31}, //block989 (Diamond Bay waterfall basin 1) (upper river)
            {.base.x = 501.871, .base.y = -671.187, .base.z = 981.222, .textureIndex = 37, RIVER_BIT, 0, 0, 0, -7, -1}, //block989 (Diamond Bay waterfall basin 1) (waterfall top)
            {.base.x = 483.437, .base.y = -638.000, .base.z = 981.222, .textureIndex = 45, RIVER_BIT, 0, 0, 0, -7, -1}, //block989 (Diamond Bay waterfall basin 1) (waterfall main)
        };

        //Insert the new objects
        for (u32 i = 0; i < ARRAYCOUNT(texScrollData); i++) {
            TexScroll_Setup* scroll = &texScrollData[i];
            scroll->base.objId = OBJ_texscroll2;
            scroll->base.actExclusions1 = ~MAP_ACT(1);
            scroll->base.loadFlags = OBJSETUP_LOAD_LEVEL;
            scroll->base.fadeFlags = OBJSETUP_FADE_CAMERA;
            scroll->base.loadDistance = 140;
            scroll->base.fadeDistance = 140;
            reasset_map_objects_set(mapID, 
                reasset_auto_id(dinomodNs), scroll, sizeof(TexScroll_Setup)
            );
        }
    }

    //Add WaveAnimators to the waterfall basin (in a special objectGroup just for the sequence)
    {
        typedef struct {
        /*00*/ ObjSetup base;
        /*18*/ s16 unk18;
        /*1A*/ s16 gamebitActivate;
        /*1C*/ u8 frequencyZ;
        /*1D*/ u8 frequencyX;
        /*1E*/ u8 amplitude;
        /*1F*/ s8 verticalOffset;
        /*20*/ u8 animatorID;
        /*21*/ u8 period; //Always set to 60?
        /*22*/ u8 unk22;  //Always set to 6?
        /*23*/ u8 vertexColourEffect; //0: lava, 1: water, 2: orange
        } WaveAnimator_Setup;

        WaveAnimator_Setup waveAnimatorData[] = {
            {COORDS_SETUP(321.844, -1002.904, 1052.198), .frequencyX = 0, .frequencyZ = 1, .animatorID = 3},
            {COORDS_SETUP(321.844, -1002.904, 1052.198), .frequencyX = 0, .frequencyZ = 1, .animatorID = 4},
        };

        for (int i = 0, end = ARRAYCOUNT(waveAnimatorData); i < end; i++) {
            WaveAnimator_Setup* wAnim = &waveAnimatorData[i];
            wAnim->base.objId = OBJ_WaveAnimator;
            wAnim->base.actExclusions1 = 0;
            wAnim->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
            wAnim->base.fadeFlags = OBJSETUP_FADE_CAMERA;
            wAnim->base.mapObjGroup = 20;
            wAnim->base.fadeDistance = 140;
            wAnim->amplitude = 3;
            wAnim->verticalOffset = -12,
            wAnim->period = 35;
            wAnim->unk22 = 6;
            wAnim->vertexColourEffect = 1; //water
            reasset_map_objects_set(mapID, 
                reasset_auto_id(dinomodNs), wAnim, sizeof(WaveAnimator_Setup)
            );
        }
    }

    {
        // Add a distract node next to the sleeping log trader thorntail so that tricky
        // can correctly use distract to wake them up. The distract option is vanilla but
        // tricky won't actually use distract without a node like this present.
        // Note: Not sure what a lot of these fields do, this was copied from warlock mountain.
        CurveSetup distractNode = {
            .objId = OBJ_curve,
            .unk3 = 9,
            .pos = {
                .x = 2705.53f,
                .y = -622.83f,
                .z = 1807.94f
            },
            .unk18 = 0,
            .curveType = 0x24,
            .unk1A = 0x3,
            .unk1B = 0,
            .links = {-1, -1, -1, -1},
            .unk2C = 0,
            .unk2D = 0,
            .unk2E = 0x40,
            .unk2F = -1,
            .type24.activeBit = NO_GAMEBIT,
            .type24.usedBit = BIT_14 // disable after woken up
        };

        reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &distractNode, sizeof(distractNode));
    }

    //Revert the SHboulder blocking Willow Grove back to being a ThornTail (it used be one in older patches) to avoid confusion,
    //since the player might try carrying a barrel to it and be confused about why it can't be destroyed
    //TODO: config for this? 
    {
        //Add a ThornTail (a custom sleeping one)
        {
            typedef struct {
            /*00*/ ObjSetup base;
            /*18*/ u8 thornTailIndex;
            /*19*/ u8 yaw;          //@recomp: custom param
            /*1A*/ s16 gamebitAway; //@recomp: ThornTail doesn't show up when set
            } SHthorntail_Setup;

            SHthorntail_Setup thornTail = {
                .base = {
                    .objId = OBJ_SHthorntail,
                    .actExclusions1 = ~MAP_ACT(1),
                    .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .mapObjGroup = 9,
                    .fadeDistance = 100,
                    .x = 3145.765625, 
                    .y = -789,
                    .z = -188.720
                },
                .thornTailIndex = 4,    //Custom ThornTail
                .yaw = DEGREES_TO_ANGLE8(180),
                .gamebitAway = BIT_1E6, //Willow Grove open, maybe the ThornTail wandered off to explore it?
            };
            reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &thornTail, sizeof(thornTail));
        }
    }
}

static void swapstone_hollow_modifications(void) {
    ReAssetID sHollow = reasset_base_id(MAP_SWAPSTONE_HOLLOW);
    ReAssetID shTrkblk = reasset_base_id(12);
    int sHollowBlocksBase = 345;

    //Add extra sequences to SHseqobject
    {
        ReAssetID objects_shseqobject_id = reasset_base_id(561); //OBJ_SHseqobject
        reasset_objects_set(objects_shseqobject_id, REASSET_BASE_NAMESPACE, objects_shseqobject, objects_shseqobject_end - objects_shseqobject);
    }

    //BLOCKS edits 
    {
        //Tag Blocks shapes with animatorIDs, so they can be removed with HitAnimators)
        BLOCKS_REPLACE_BASE(shTrkblk, sHollowBlocksBase, 351, block351);
        BLOCKS_REPLACE_BASE(shTrkblk, sHollowBlocksBase, 358, block358); //Add light source

        //Fix colour discontinuity where SH and WC meet, small vertex alignment fixes, optimise stairs
        BLOCKS_REPLACE_BASE(shTrkblk, sHollowBlocksBase, 362, block362); 
    }

    //Revert changes to SHboulder's DLL usage
    {
        ReAssetID objects_shboulder_id = reasset_base_id(583); //OBJ_SHboulder
        reasset_objects_set(objects_shboulder_id, REASSET_BASE_NAMESPACE, objects_shboulder, objects_shboulder_end - objects_shboulder);
    }

    //Delete the SHboulder blocking Willow Grove (reverting to a ThornTail like in older patches, 
    //to avoid confusion where players might carry the explosive barrel over to it)
    //TODO: config for this, choosing between boulder/ThornTail/something else?
    {
        ReAssetID shBoulderWillowGrove = reasset_base_id(0x307F3);
        reasset_map_objects_delete(sHollow, shBoulderWillowGrove);
    }

    // Move river sfx TriggerPoints into obj group 11
    {
        ObjSetup* triggerPoint;
        
        triggerPoint = reasset_map_objects_get(sHollow, reasset_base_id(0x31CDD), NULL);
        triggerPoint->loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
        triggerPoint->mapObjGroup = 11;
        
        triggerPoint = reasset_map_objects_get(sHollow, reasset_base_id(0x31CCA), NULL);
        triggerPoint->loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
        triggerPoint->mapObjGroup = 11;
    }

    // Move dockpoint into obj group 12
    {
        ObjSetup* dockpoint = reasset_map_objects_get(sHollow, reasset_base_id(0x42BAA), NULL);
        dockpoint->loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
        dockpoint->mapObjGroup = 12;
    }

    // Edit trigger plane at the start of the DB side of the river to enable the DB
    // river object group that contains river flows etc.
    {
        Trigger_Setup* plane = reasset_map_objects_get(sHollow, reasset_base_id(0x18EB), NULL);
        DIRECTIONAL_WORLD_OBJGROUP_TOGGLE(0, MAP_DIAMOND_BAY, plane, 1, 2);
    }

    //Add a HITS line so you dangle off SwapStone Hollow's waterfall when attempting to run off it
    {
        ReAssetID dbTrkblk = reasset_base_id(48);
        TrackLine line = {
            HITS_A(538, -825, 308),
            HITS_B(575, -825, 434),

            .heightA = 40,
            .heightB = 40,

            .settingsA = 0xe,
            .settingsB = TrackLine_SETTINGB_Nonsolid | HITS_Precipice,

            .animatorID = 1,
        };
        reasset_hits_set(dbTrkblk, reasset_base_id(989 - 974), reasset_auto_id(13), REASSET_BASE_NAMESPACE, &line);
    }

    // Edit SHplantspore leading to the SwapStone to only become enabled after saving the queen EarthWalker
    // (in vanilla, this enables after the Thorntail by the well moves. it's just looking for the wrong Thorntail basically)
    {
        Generic_Setup* plantSpore = reasset_map_objects_get(sHollow, reasset_base_id(0x34DF5), NULL);
        plantSpore->bitB = BIT_SH_Move_Thorntail_Blocking_Swapstone; // 0x8D4
    }

    // Edit TriggerCylinder around Rocky, so it unsets the "Exiting the Shop" gamebit
    {
        Trigger_Setup* cylinder = GET_MAPS_OBJECT(sHollow, 0xbe040a9);
        cylinder->commands[1].id = TRG_CMD_BITS;
        cylinder->commands[1].condition = (CMD_COND_IN | CMD_COND_OUT | CMD_COND_RE_ENTER | CMD_COND_RE_EXIT);
        cylinder->commands[1].paramCombined = TRG_GAMEBIT(BIT_SP_Exiting_Shop, FALSE);
    }

    // Edit TriggerPlane approaching Rocky, so it unsets the "Exiting the Shop" gamebit too (just in case)
    {
        Trigger_Setup* plane = GET_MAPS_OBJECT(sHollow, 0x34732);
        plane->commands[7].id = TRG_CMD_BITS;
        plane->commands[7].condition = (CMD_COND_IN | CMD_COND_OUT | CMD_COND_RE_ENTER | CMD_COND_RE_EXIT);
        plane->commands[7].paramCombined = TRG_GAMEBIT(BIT_SP_Exiting_Shop, FALSE);
    }

    // Edit TriggerPlane just inside the gateway to Walled City, so 
    // the river crossing area's objects are loaded when approaching from Walled City
    {
        Trigger_Setup* plane = GET_MAPS_OBJECT(sHollow, 0x40B75);
        DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(6, plane, 1, 2);
    }

    //Handle unloading/loading Tricky at the tree hollow entrance to SwapStone Hollow Well
    {
        //Unload Tricky when entering/exiting SwapStone Hollow Well from the surface
        {
            Trigger_Setup* plane = GET_MAPS_OBJECT(sHollow, 0x000019A7);
            BIDIRECTIONAL_SIDEKICK_UNLOAD(plane, 2);
        }

        //Edit the SideLoad near the tree stump, so it can reload Tricky after previously loading him 
        {
            SideLoad_Setup_Dinomod* sideload = GET_MAPS_OBJECT(sHollow, 0x00030DF9);
            sideload->options = SideLoad_OPTION_Repeatable;
        }
    }

    // Remove sidekick unload trigger command on the way to WC
    {
        Trigger_Setup* trigger = GET_MAPS_OBJECT(sHollow, 0x32464A);
        bzero(&trigger->commands[0], sizeof(trigger->commands[0]));
    }

    // Walk group fixes
    {
        CurveSetup* curve;

        curve = GET_MAPS_OBJECT(sHollow, 0x407F1); // by the thorntail next to the hollow
        curve->unk1A = 16;
        curve = GET_MAPS_OBJECT(sHollow, 0x407FE); // big long region next to the river
        curve->unk1A = 12;
        curve = GET_MAPS_OBJECT(sHollow, 0x4080E); // in river (needs patch for when river is drained)
        curve->unk1A = 19;
        curve = GET_MAPS_OBJECT(sHollow, 0x4080D); // in river (needs patch for when river is drained)
        curve->unk1A = 20;
        curve = GET_MAPS_OBJECT(sHollow, 0x4080C); // in river (needs patch for when river is drained)
        curve->unk1A = 20;
        curve = GET_MAPS_OBJECT(sHollow, 0x4080B); // in river (needs patch for when river is drained)
        curve->unk1A = 18;
    }

    // New curves on the connection to WC
    {
        u8 trickyCurveData[0x34]; // sizeof tricky curve
        CurveSetup* curve = (CurveSetup*)trickyCurveData;

        bzero(trickyCurveData, sizeof(trickyCurveData));
        curve->objId = OBJ_curve;
        curve->unk3 = 0;
        curve->base_type24.linkWalkGroups[0] = 189;
        curve->base_type24.linkWalkGroups[1] = 188;
        curve->pos.x = 322.42f;
        curve->pos.y = -733.0f;
        curve->pos.z = -635.25f;
        curve->curveType = 0x24;
        curve->unk1B = 0x1;
        curve->links[0] = UID_SH_CustomCurve2;
        curve->links[1] = 0x40EE6;
        curve->links[2] = -1;
        curve->links[3] = -1;
        curve->unk2C = -128;
        curve->unk2E = 64;
        curve->unk2F = -1;
        curve->type24.activeBit = NO_GAMEBIT;
        curve->type24.usedBit = NO_GAMEBIT;
        reasset_map_objects_set(sHollow, shCustomCurve1ID, trickyCurveData, sizeof(trickyCurveData));

        bzero(trickyCurveData, sizeof(trickyCurveData));
        curve->objId = OBJ_curve;
        curve->unk3 = 0;
        curve->base_type24.linkWalkGroups[0] = 190;
        curve->base_type24.linkWalkGroups[1] = 189;
        curve->pos.x = 322.42f;
        curve->pos.y = -733.0f;
        curve->pos.z = -337.89f;
        curve->curveType = 0x24;
        curve->unk1B = 0x1;
        curve->links[0] = UID_SH_CustomCurve3;
        curve->links[1] = UID_SH_CustomCurve1;
        curve->links[2] = -1;
        curve->links[3] = -1;
        curve->unk2C = -128;
        curve->unk2E = 64;
        curve->unk2F = -1;
        curve->type24.activeBit = NO_GAMEBIT;
        curve->type24.usedBit = NO_GAMEBIT;
        reasset_map_objects_set(sHollow, shCustomCurve2ID, trickyCurveData, sizeof(trickyCurveData));

        bzero(trickyCurveData, sizeof(trickyCurveData));
        curve->objId = OBJ_curve;
        curve->unk3 = 0;
        curve->base_type24.linkWalkGroups[0] = 191;
        curve->base_type24.linkWalkGroups[1] = 190;
        curve->pos.x = 322.42f;
        curve->pos.y = -835.0f;
        curve->pos.z = -187.81f;
        curve->curveType = 0x24;
        curve->unk1B = 0x1;
        curve->links[0] = UID_SH_CustomCurve4;
        curve->links[1] = UID_SH_CustomCurve2;
        curve->links[2] = -1;
        curve->links[3] = -1;
        curve->unk2C = -128;
        curve->unk2E = 64;
        curve->unk2F = -1;
        curve->type24.activeBit = BIT_DFP_Place_Spellstone_One; // only enable after the queen moves
        curve->type24.usedBit = NO_GAMEBIT;
        reasset_map_objects_set(sHollow, shCustomCurve3ID, trickyCurveData, sizeof(trickyCurveData));

        bzero(trickyCurveData, sizeof(trickyCurveData));
        curve->objId = OBJ_curve;
        curve->unk3 = 0;
        curve->base_type24.linkWalkGroups[0] = 191;
        curve->base_type24.linkWalkGroups[1] = 69;
        curve->base_type24.linkWalkGroups[2] = 69;
        curve->pos.x = 322.42f;
        curve->pos.y = -835.0f;
        curve->pos.z = 82.30f;
        curve->curveType = 0x24;
        curve->unk1B = 0x6;
        curve->links[0] = UID_SH_CustomCurve3;
        curve->links[1] = 0x3311B;
        curve->links[2] = 0x41441;
        curve->links[3] = -1;
        curve->unk2C = -128;
        curve->unk2E = 64;
        curve->unk2F = -1;
        curve->type24.activeBit = NO_GAMEBIT;
        curve->type24.usedBit = NO_GAMEBIT;
        reasset_map_objects_set(sHollow, shCustomCurve4ID, trickyCurveData, sizeof(trickyCurveData));
    }

    // New walk groups on the connection to WC
    {
        u8 walkGroupCurveData[0x44]; // sizeof walk group curve
        CurveSetup* curve = (CurveSetup*)walkGroupCurveData;

        bzero(walkGroupCurveData, sizeof(walkGroupCurveData));
        curve->objId = OBJ_curve;
        curve->unk3 = 189; // unused walk group across both SH and WC
        curve->base_type26.unk4 = 9;
        curve->base_type26.unk5 = 26;
        curve->base_type26.unk6 = -10;
        curve->base_type26.unk7 = 26;
        curve->pos.x = 322.42f;
        curve->pos.y = -733.0f;
        curve->pos.z = -496.26f;
        curve->unk18 = 5;
        curve->unk1A = 5;
        curve->curveType = 0x26;
        curve->links[0] = -1;
        curve->links[1] = -1;
        curve->links[2] = -1;
        curve->links[3] = -1;
        curve->type26.unk30 = -9;
        curve->type26.unk31 = -24;
        curve->type26.unk32 = 9;
        curve->type26.unk33 = -24;
        reasset_map_objects_set(sHollow, reasset_auto_id(dinomodNs), walkGroupCurveData, sizeof(walkGroupCurveData));

        bzero(walkGroupCurveData, sizeof(walkGroupCurveData));
        curve->objId = OBJ_curve;
        curve->unk3 = 190; // unused walk group across both SH and WC
        curve->base_type26.unk4 = 9;
        curve->base_type26.unk5 = 13;
        curve->base_type26.unk6 = -10;
        curve->base_type26.unk7 = 13;
        curve->pos.x = 322.42f;
        curve->pos.y = -785.0f;
        curve->pos.z = -265.75f;
        curve->unk18 = 32;
        curve->unk1A = 32;
        curve->curveType = 0x26;
        curve->links[0] = -1;
        curve->links[1] = -1;
        curve->links[2] = -1;
        curve->links[3] = -1;
        curve->type26.unk30 = -10;
        curve->type26.unk31 = -12;
        curve->type26.unk32 = 9;
        curve->type26.unk33 = -12;
        reasset_map_objects_set(sHollow, reasset_auto_id(dinomodNs), walkGroupCurveData, sizeof(walkGroupCurveData));

        bzero(walkGroupCurveData, sizeof(walkGroupCurveData));
        curve->objId = OBJ_curve;
        curve->unk3 = 191; // unused walk group across both SH and WC
        curve->base_type26.unk4 = 9;
        curve->base_type26.unk5 = 26;
        curve->base_type26.unk6 = -10;
        curve->base_type26.unk7 = 26;
        curve->pos.x = 322.42f;
        curve->pos.y = -835.0f;
        curve->pos.z = -67.10f;
        curve->unk18 = 5;
        curve->unk1A = 5;
        curve->curveType = 0x26;
        curve->links[0] = -1;
        curve->links[1] = -1;
        curve->links[2] = -1;
        curve->links[3] = -1;
        curve->type26.unk30 = -10;
        curve->type26.unk31 = -20;
        curve->type26.unk32 = 9;
        curve->type26.unk33 = -20;
        reasset_map_objects_set(sHollow, reasset_auto_id(dinomodNs), walkGroupCurveData, sizeof(walkGroupCurveData));
    }
}

static void swapstone_hollow_resolve(void) {
    ReAssetID sHollow = reasset_base_id(MAP_SWAPSTONE_HOLLOW);

    ReAssetResolveMap curveResolveMap = reasset_map_objects_get_curve_resolve_map();
    s32 customCurve4UID = reasset_resolve_map_lookup(curveResolveMap, shCustomCurve4ID);

    // Link vanilla curves to custom curves in SH -> WC connection area
    {
        CurveSetup* curve;

        curve = reasset_map_objects_get(sHollow, reasset_base_id(0x3311B), NULL);
        curve->links[3] = customCurve4UID;
        curve->base_type24.linkWalkGroups[3] = 69;
        curve = reasset_map_objects_get(sHollow, reasset_base_id(0x41441), NULL);
        curve->links[2] = customCurve4UID;
        curve->base_type24.linkWalkGroups[2] = 69;
    }
}

static void swapstone_hollow_well_additions(void) {
    ReAssetID mapID = reasset_base_id(MAP_SWAPSTONE_HOLLOW_2);

    /*  Add SHVine blocking the route to SnowHorn Wastes' river
        (Intended to be burnt away by Tricky from the SnowHorn Wastes side after 
        he learns Flame, so he can be brought down into the well to dig up MoonSeeds.) */
    {
        typedef struct {
            ObjSetup base;
            s8 yaw;
            s8 roll;  //@recomp: repurposing unused field
            u8 scale; //@recomp: repurposing unused field
            s16 flameDistance;
            s16 gamebitBurnt;
        } SHvines_Setup;

        typedef struct {
            Vec3f coords;
            u8 yaw;
            u8 roll;
            u8 scale;
            s16 flameDistance;
        } SHvines_Config;

        SHvines_Config vines[] = {
            // {VEC3F(983.343, -1129.392, 545.166),  DEGREES_TO_ANGLE8(356.640), DEGREES_TO_ANGLE8(9.581),  295/2,  0},   //Lily pond side (replaced with Blocks edit for visual improvements)
            {VEC3F(975.102, -1129.448, 670.665), DEGREES_TO_ANGLE8(182),     DEGREES_TO_ANGLE8(359),    149,    150}, //Stalactite cave
        };

        for (int i = 0, end = ARRAYCOUNT(vines); i < end; i++) {
            SHvines_Setup vine = {
                .base = {
                    .objId = OBJ_SHvines,
                    .actExclusions1 = 0,
                    .loadFlags = OBJSETUP_LOAD_MAIN,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .loadDistance = 255, //Needs to be visible from quite far away due to the long approach from the ice floe river
                    .fadeDistance = 255,
                    .x = vines[i].coords.x,
                    .y = vines[i].coords.y,
                    .z = vines[i].coords.z
                },
                .yaw = vines[i].yaw,
                .roll = vines[i].roll,
                .scale = vines[i].scale,
                .flameDistance = vines[i].flameDistance,
                .gamebitBurnt = VINES_BIT
            };
            reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &vine, sizeof(vine));
        }
    }

    //Add HitAnimator for the lily pond's HITS lines blocking the river route between SwapStone Hollow Well and SnowHorn Wastes
    {
        HitAnimator_Setup hitA = {
            .base = {
                .objId = OBJ_HitAnimator,
                .actExclusions1 = 0,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 100,
                .fadeDistance = 100,
                .x = 979.246,
                .y = -1041.493,
                .z = 609.779
            },
            .gamebitActivate = VINES_BIT,
            .mode = HITANIMATOR_MODE_HITS_OFF,
            .hitsAnimatorID = 1,
        };
        reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
    }

    // Add HitAnimator for burning away the vines on the lily pond side of the blockade
    // (This side needed to be part of the BLOCKS model, because of transparency sorting issues between Objects/Blocks)
    {
        HitAnimator_Setup hitA = {
            .base = {
                .objId = OBJ_HitAnimator,
                .actExclusions1 = 0,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 100,
                .fadeDistance = 100,
                .x = 979.246,
                .y = -1049.981,
                .z = 609.779
            },
            .gamebitActivate = VINES_BIT,
            .mode = HITANIMATOR_MODE_SHAPE_OFF,
            .blocksAnimatorID = 3,
        };
        reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
    }

    // Add GroundAnimators for the dig spots in the stalactite cave
    // (Just placeholders for now since there's no way for Tricky to navigate to them, but they do work!)
    {
        GroundAnimator_Setup groundAnimators[] = {
            {COORDS_SETUP( 981, -1121, 902),  .gamebitDug = DINOMOD_BIT_926_SH_Well_Stalactite_Cave_Tricky_Dug_1, .animatorID = 50},
            {COORDS_SETUP(1129, -1121, 1122), .gamebitDug = DINOMOD_BIT_927_SH_Well_Stalactite_Cave_Tricky_Dug_2, .animatorID = 51},
            {COORDS_SETUP( 747, -1121, 986),  .gamebitDug = DINOMOD_BIT_928_SH_Well_Stalactite_Cave_Tricky_Dug_3, .animatorID = 52}
        };

        // TODO: patch the GroundAnimators so they don't do anything/don't show Find until a gamebit is set
        // Use `DINOMOD_BIT_923_SH_Well_Stalactite_Cave_Cracked_Ground_1`, 2, 3
        for (int i = 0, end = ARRAYCOUNT(groundAnimators); i < end; i++) {
            GroundAnimator_Setup* groundA = &groundAnimators[i]; 
            groundA->base.objId = OBJ_GroundAnimator;
            groundA->base.actExclusions1 = 0;
            groundA->base.loadFlags = OBJSETUP_LOAD_MAIN;
            groundA->base.fadeFlags = OBJSETUP_FADE_CAMERA;
            groundA->base.loadDistance = 140;
            groundA->base.fadeDistance = 140;
            groundA->digDepthMax = 16;
            groundA->soundIndex = 0;
            groundA->findCommandRadius = 75;
            groundA->falloffRadius = 29;
            groundA->collectableDepth = 10;
            reasset_map_objects_set(mapID, reasset_auto_id(dinomodNs), groundA, sizeof(GroundAnimator_Setup));
        }
    }
}

static void swapstone_hollow_well_modifications(void) {
    ReAssetID shWellTrkblk = reasset_base_id(19);
    u32 shWellBlocksBase = 579;

    //SwapStone Hollow Well: Fix mesh holes, fog issues (on dig spot decals), vines, stalactite animatorIDs, UVs
    BLOCKS_REPLACE_BASE(shWellTrkblk, shWellBlocksBase, 579, block579);
    BLOCKS_REPLACE_BASE(shWellTrkblk, shWellBlocksBase, 580, block580);
    BLOCKS_REPLACE_BASE(shWellTrkblk, shWellBlocksBase, 581, block581);
    BLOCKS_REPLACE_BASE(shWellTrkblk, shWellBlocksBase, 582, block582);
    BLOCKS_REPLACE_BASE(shWellTrkblk, shWellBlocksBase, 583, block583);

    //HITS edits
    {
        /* Reinstate Rare's HITS line (now edited to be controlled by HitAnimator), blocking you from 
           taking the well's exit onto the Garunda Te area earlier than you're intended to.

           (You're not supposed to reach Garunda Te until after learning Distract, and the ice floe 
           river route from SnowHorn Wastes into SwapStone Hollow Well isn't supposed to be unblocked
           until Tricky learns Flame.) */
        {
            ReAssetID blockIDLilyPondVines = reasset_base_id(580 - shWellBlocksBase);
            TrackLine line = {
                HITS_A(247, -1125, 575),
                HITS_B(460, -1109, 579),

                .heightUnified = 56,
                .settingsA = TrackLine_SETTINGA_Unified_Height | 0xe,
                .settingsB = HITS_1,
                .animatorID = 1,
            };
            reasset_hits_set(shWellTrkblk, blockIDLilyPondVines, reasset_base_id(32), REASSET_BASE_NAMESPACE, &line);
        }

        //Add an equivalent HITS line at the opposite side of the vines, so the collision's more stable at that side too
        {
            ReAssetID blockIDLilyPondVines = reasset_base_id(580 - shWellBlocksBase);
            TrackLine line = {
                HITS_A(454, -1127, 640),
                HITS_B(238, -1127, 640),

                .heightUnified = 56,
                .settingsA = TrackLine_SETTINGA_Unified_Height | 0xe,
                .settingsB = HITS_1,
                .animatorID = 1,
            };
            reasset_hits_set(shWellTrkblk, blockIDLilyPondVines, reasset_auto_id(33), REASSET_BASE_NAMESPACE, &line);
        }

        // Allow ledge-grabs on two lines near the top of the climbable vines in the lily pond cave
        // (they were set up just as invisible walls, probably by mistake)
        {
            ReAssetID blockIDLilyPondClimb = reasset_base_id(579 - shWellBlocksBase);
            
            TrackLine* line;

            //Line 50
            ReAssetID hitsVineTopEdge1 = reasset_base_id(50);
            line = reasset_hits_get(shWellTrkblk, blockIDLilyPondClimb, hitsVineTopEdge1);
            line->settingsA = 0;
            line->settingsB = TrackLine_SETTINGB_Nonsolid | HITS_Precipice;
            
            //Line 51
            ReAssetID hitsVineTopEdge2 = reasset_base_id(51);
            line = reasset_hits_get(shWellTrkblk, blockIDLilyPondClimb, hitsVineTopEdge2);
            line->settingsA = 0;
            line->settingsB = TrackLine_SETTINGB_Nonsolid | HITS_Precipice;
        }

        //Add HITS lines so you can jump from the central island in the stalactite cave
        {
            ReAssetID blockIDStalactiteCave = reasset_base_id(582 - shWellBlocksBase);

            Vec3f points[] = {
                VEC3F(344, -1127, 325),
                VEC3F(376, -1127, 306),
                VEC3F(396, -1127, 262),
                VEC3F(376, -1127, 223),
                VEC3F(334, -1127, 200),
                VEC3F(301, -1127, 208),
                VEC3F(283, -1127, 256),
                VEC3F(296, -1127, 294)
            };
            for (int i = 0, count = ARRAYCOUNT(points); i < count; i++) {
                TrackLine line = {
                    .Ax = points[i].x,
                    .Ay = points[i].y,
                    .Az = points[i].z,

                    .Bx = points[(i + 1) % count].x,
                    .By = points[(i + 1) % count].y,
                    .Bz = points[(i + 1) % count].z,

                    .heightA = 40,
                    .heightB = 40,

                    .settingsA = 0,
                    .settingsB = TrackLine_SETTINGB_Nonsolid | HITS_Jump_or_Precipice
                };
                reasset_hits_set(shWellTrkblk, blockIDStalactiteCave, reasset_auto_id(127 + i), REASSET_BASE_NAMESPACE, &line);
            }
        }
    }

}

static void cc_lightfoot_patch(void) {
    // Change CClightfoot model from chief to normal red-colored LightFoot
    ObjDef* ccLightfootObjDef = reasset_objects_get(reasset_base_id(430), NULL);
    u32* ccLightfootModelList = (u32*)((u8*)ccLightfootObjDef + (u32)ccLightfootObjDef->pModelList);
    ccLightfootModelList[0] = 0x00CB;
}

/** Fix DIM and Galadon related music actions. Original patch by nuggs. */
static void music_actions_patch(void) {
    // Galadon
    MusicAction* action103 = reasset_music_actions_get(reasset_base_id(103 - 1));
    action103->seqID = 60;
    MusicAction* action104 = reasset_music_actions_get(reasset_base_id(104 - 1));
    action104->seqID = 60;
    MusicAction* action106 = reasset_music_actions_get(reasset_base_id(106 - 1));
    action106->seqID = 60;
    MusicAction* action108 = reasset_music_actions_get(reasset_base_id(108 - 1));
    action108->seqID = 60;
    
    // DIM
    MusicAction* action109 = reasset_music_actions_get(reasset_base_id(109 - 1));
    action109->seqID = 66;
    MusicAction* action110 = reasset_music_actions_get(reasset_base_id(110 - 1));
    action110->seqID = 66;
    MusicAction* action111 = reasset_music_actions_get(reasset_base_id(111 - 1));
    action111->seqID = 66;
    MusicAction* action135 = reasset_music_actions_get(reasset_base_id(135 - 1));
    action135->seqID = 66;
    MusicAction* action136 = reasset_music_actions_get(reasset_base_id(136 - 1));
    action136->seqID = 66;
    MusicAction* action138 = reasset_music_actions_get(reasset_base_id(138 - 1));
    action138->seqID = 66;
    MusicAction* action140 = reasset_music_actions_get(reasset_base_id(140 - 1));
    action140->seqID = 66;
}

/* Various small edits to the music tracks' MIDI data */
static void music_patch(void) {
    u8* bin;
    u32* tab;
    u32 audioBinSize;
    u32 audioTabSize;
    ALSeqFile* midiTable;
    ALSeqData* midis;
    // u16 midiCount;

    //Get AUDIO.bin, .tab
    {
        audioBinSize = reasset_fst_get_file_size(AUDIO_BIN);
        audioTabSize = reasset_fst_get_file_size(AUDIO_TAB);
        
        bin = recomp_alloc(audioBinSize);
        tab = recomp_alloc(audioTabSize);

        reasset_fst_read_from_file(AUDIO_BIN, bin, 0, audioBinSize);
        reasset_fst_read_from_file(AUDIO_TAB, tab, 0, audioTabSize);
    }

    //Get music offsets
    {   
        midiTable = (ALSeqFile*)(bin + tab[1]);
        // midiCount = midiTable->seqCount;
        midis = midiTable->seqArray;
    }
    
    //Optionally patch SnowHorn Wastes' MIDI
    if (configs_GetSnowHornWastesHarp()) {
        #define SNOWHORN_WASTES_MUSICID 0x3A

        //Get a pointer to the music's MIDI data
        u32 songOffset = tab[1] + (u32)midis[SNOWHORN_WASTES_MUSICID].offset;
        u32 songLength = midis[SNOWHORN_WASTES_MUSICID].len;
        u8* song = bin + songOffset;
        u32* channelOffsets = (u32*)song;

        //Get channel 7: Low Snare roll (changed to harp in SFA), then Bianzhong afterwards
        u8* channel7 = song + channelOffsets[7];
        
        //Change Low Snare to Harp
        channel7[9] = 83;

        //Bring the harp part up an octave so it's in the same register as in SFA 
        //(having to do this suggests this isn't just an instrumentID mixup, and the roll may have just been
        // an intentional composition difference at this point. But the option to update it is here anyway!)
        for (u32 i = 0; i < 34; i++) {
            channel7[0x1B + i*4] += 12; //12 semitones per octave
        }

        //Increase the harp's base volume, so it isn't too quiet
        channel7[0x11] = 0x7F;

        //Increase the harp's reverb, so it doesn't sound too tinny
        channel7[0x17] = 80;
    }

    //Discovery Falls
    {
        #define DISCOVERY_FALLS_MUSICID 0x3F

        //Get a pointer to the music's MIDI data
        u32 songOffset = tab[1] + (u32)midis[DISCOVERY_FALLS_MUSICID].offset;
        u8* song = bin + songOffset;
        u32* channelOffsets = (u32*)song;

        //Fixes an issue where channel 5 of Discovery Falls (Triangle -> Choir Ahhs -> Triangle) plays for 1 bar less
        //than the rest of the main outdoor piece's channels before looping, which caused it to gradually desync and 
        //create a more and more noticeable "round" effect each time the music loops.
        {
            u8* channel5 = song + channelOffsets[5];

            u8 patch[] = {
                0x95, //Note events

                //One full bar of the triangle part
                //(so the pattern can be replayed with 1 repeat instead of 2, 
                //freeing some space for an extra bar at the end)
                0x48, 0x30, 0x44, 0x56,                             //C6
                0x48, 0x30, 0x44, 0x60,                             //C6 
                0x30, 0x30, 0x81, 0x24, 0x81, 0x40,          //C5
                0x48, 0x30, 0x44, 0x60,                         //C6 
                0x48, 0x30, 0x44, 0x60,                         //C6 
                0x30, 0x30, 0x82, 0x04, 0x82, 0x20,         //C5
                0x48, 0x30, 0x81, 0x24, 0x81, 0x40,   //C6 
                0x30, 0x30, 0x44, 0x60,                               //C5
                0x48, 0x30, 0x44, 0x60,                         //C6
                0x48, 0x30, 0x44, 0x60,                         //C6 
                0x30, 0x30, 0x81, 0x24, 0x81, 0x4A,         //C5
                
                //Repeat Codes
                0xFE, 0x00, 0x34, 0x34,     //Bar 2 (After the Choir Ahhs)
                0xFE, 0x00, 0x38, 0x34,     //Bar 3 
                0xFE, 0x00, 0x3C, 0x34,     //Bar 4 
                0xFE, 0x00, 0x40, 0x34,     //Bar 5 
                0xFE, 0x00, 0x44, 0x34,     //Bar 6 
                0xFE, 0x00, 0x48, 0x34,     //Bar 7 
                0xFE, 0x00, 0x4C, 0x34,     //Bar 8 
                0xFE, 0x00, 0x50, 0x34,     //Bar 9 
                0xFE, 0x00, 0x54, 0x34,     //Bar 10 
                0xFE, 0x00, 0x58, 0x34,     //Bar 11
                0xFE, 0x00, 0x5C, 0x34,     //Bar 12
                0xFE, 0x00, 0x60, 0x34,    //Bar 13
                0xFE, 0x00, 0x64, 0x34, //Bar 14
                0xFE, 0x00, 0x68, 0x32, //Bar 15 (New! Fixes the desync on loops)

                //Shorter timeOffset of 192 before the loop (which is why we read 2 fewer bytes in the last repeat above)
                0x81, 0x40, //Should ensure it's still properly synced after the loop

                //Loop End
                0xFF, 0x2D, 0xFF, 0xFF, 0x00, 0x00, 0x01, 0x34, 0x00, 
            
                //Channel End (Unused since it loops forever, but here for consistency)
                0xFF, 0x2F,

                //Padding
                0x0 
            };

            for (u32 i = 0; i < ARRAYCOUNT(patch); i++) {
                song[0xD6F + i] = patch[i];
            }
        }
    }

    //Update AUDIO.bin
    reasset_fst_set(AUDIO_BIN, bin, audioBinSize);

    recomp_free(bin);
    recomp_free(tab);
}

static void darkice_mines_modifications(void) {
    ReAssetID dim1MapID = reasset_base_id(MAP_DARK_ICE_MINES_1);
    ReAssetID dim2MapID = reasset_base_id(MAP_DARK_ICE_MINES_2);
    ReAssetID dim1Trkblk = reasset_base_id(26);
    ReAssetID dim2Trkblk = reasset_base_id(34);
    u32 dim1BlocksBase = 711;
    u32 dim2BlocksBase = 829;

    //BLOCKS edits
    {
        //Fix the river crossing area's invisible rock climbing decal setup (it was being drawn in the wrong order and getting erased by the underlay)
        BLOCKS_REPLACE_BASE(dim1Trkblk, dim1BlocksBase, 718, block718);
        
        //Avoid camera popping through the wall while climbing ladder near Famished SnowHorn
        BLOCKS_REPLACE_BASE(dim1Trkblk, dim1BlocksBase, 722, block722);

        //Adjust the invisible terrain around the cannon silo, so Sabre doesn't stand in midair above it while it's closed
        BLOCKS_REPLACE_BASE(dim1Trkblk, dim1BlocksBase, 724, block724);

        //Fix a seam in the mountain walls, just beside the SnowHorn platform in the cannon/tents area
        BLOCKS_REPLACE_BASE(dim1Trkblk, dim1BlocksBase, 725, block725);
    }

    //Enclose the ladder near the Famished SnowHorn in a TriggerCylinder,
    //So CamClimb doesn't pop out of bounds during the climb
    {
        Trigger_Setup cylinder = {
            .base = {
                .objId = OBJ_TriggerCylinder,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = FADE_DISTANCE(320),
                .fadeDistance = FADE_DISTANCE(320),
            },
            COORDS_SETUP(1177, -1268, 31),
            .sizeX = 30,
            .sizeY = 64 * 2,
            .sizeZ = 0x10,
            .conditionBitFlagIDs[0] = NO_GAMEBIT,
            .bitFlagID = NO_GAMEBIT
        };
        ENTER_GAMEBIT(DINOMOD_BIT_96C_CamClimb_Closer, TRUE, &cylinder, 0); //Use closer CamClimb
        EXIT_GAMEBIT(DINOMOD_BIT_96C_CamClimb_Closer, FALSE, &cylinder, 1); //Use regular CamClimb
        ENTER_GAMEBIT(DINOMOD_BIT_96E_CamClimb_Skip_Ease, TRUE, &cylinder, 2); //Use no CamClimb ease
        EXIT_GAMEBIT(DINOMOD_BIT_96E_CamClimb_Skip_Ease, FALSE, &cylinder, 3); //Use regular CamClimb ease
        reasset_map_objects_set(dim1MapID, 
            reasset_auto_id(dinomodNs), &cylinder, sizeof(cylinder));
    }

    //CannonClaw & Tents Area
    {
        //Fix the cannon silo's broken HitAnimator setups
        {
            #define GAMEBIT_DIM1_CannonClaw_Retreated_into_Silo 0x157

            HitAnimator_Setup* siloFlatHitAnim = reasset_map_objects_get(dim1MapID, reasset_base_id(0x1D2D), NULL);
            siloFlatHitAnim->gamebitActivate = GAMEBIT_DIM1_CannonClaw_Retreated_into_Silo;
            siloFlatHitAnim->mode = HITANIMATOR_MODE_SHAPE_OFF;

            HitAnimator_Setup* siloRaisedHitAnim = reasset_map_objects_get(dim1MapID, reasset_base_id(0x1D2E), NULL);
            siloRaisedHitAnim->gamebitActivate = GAMEBIT_DIM1_CannonClaw_Retreated_into_Silo;
            siloRaisedHitAnim->mode = HITANIMATOR_MODE_SHAPE_ON;
        }

        //Fix DIMCannonCover1's objSeq handling 
        //(there was a bug where it was starting off in its closed position when the CannonClaw has already appeared)
        {
            SeqDoor_Setup* cannonCover = reasset_map_objects_get(dim1MapID, reasset_base_id(0x17F4), NULL);
            cannonCover->gamebitRestoreState = NO_GAMEBIT;
        }

        //Delete a DIMExplosion (causes random explosion sound when approaching tent area)
        {
            //Maybe they placed this here temporarily to help debug the mistake in DIMCannonBall's DIMExplosion-creating code?
            ReAssetID dimExplosion = reasset_base_id(0x1DA4);
            reasset_map_objects_delete(dim1MapID, dimExplosion);
        }

        //Edit DIMTent's burnt model, adding draw modes for handling opacity
        {
            ReAssetID models_dimtent_burnt_ID = reasset_base_id(886);
            reasset_models_set(models_dimtent_burnt_ID, REASSET_BASE_NAMESPACE, models_dimtent_burnt, models_dimtent_burnt_end - models_dimtent_burnt);
        }

        //Reference DIMTent's unused burnt tent model in its Objects file
        {
            ReAssetID objects_dimtent_ID = reasset_base_id(320); //OBJ_DIMTent
            reasset_objects_set(objects_dimtent_ID, REASSET_BASE_NAMESPACE, objects_dimtent, objects_dimtent_end - objects_dimtent);
        }
    }

    //DarkIce Mines 2 (the mine itself)
    {
        //HITS
        {
            //Allow the player to let go at the bottom the rock climb HITS line, in the room with the Red Mushrooms/crates/door key
            TrackLine* line = reasset_hits_get(dim2Trkblk, reasset_base_id(848 - dim2BlocksBase), reasset_base_id(6));
            line->settingsA &= ~(Wall_Climb_No_Letting_Go | Wall_Climb_Stop_at_Bottom | Wall_Climb_Stop_at_Top);
        }
    }

    // Walk group fixes
    {
        CurveSetup* curve;

        curve = GET_MAPS_OBJECT(dim1MapID, 0x41D66); // on the boulder path to the alpine root
        curve->unk1A = 7;
        curve = GET_MAPS_OBJECT(dim1MapID, 0x41D68); // on the boulder path to the alpine root
        curve->unk1A = 7;
    }
}

/** 
  * Adds new HUD textures into tex0/textable:
  * - Leftover kiosk icons for DIM's Gold Key (unedited) and Silver Key (adapted for N64) 
  * - Leftover kiosk redesign of the Firefly Lantern icon (adapted for N64)
  * - Leftover DP-style kiosk portrait of Fox (adapted for N64)
  * - Custom icons for the Energy Egg (based on Nick Southam's PointBack minigame egg icons)
  *
  * (TODO: include these edits directly in tex0.xdelta, textable.xdelta)
  */
static void cmdmenu_icons_patch(void) {
    //TEX0 (TODO: append to the folder's end)
    ReAssetID tex0_kiosk_fox_ID = reasset_auto_id(dinomodNs);
    reasset_textures_set(TEX_BANK_0, tex0_kiosk_fox_ID, 1, tex0_kiosk_fox, tex0_kiosk_fox_end - tex0_kiosk_fox);

    ReAssetID tex0_kiosk_gold_key_ID    = reasset_auto_id(dinomodNs);
    ReAssetID tex0_kiosk_silver_key_ID  = reasset_auto_id(dinomodNs);
    ReAssetID tex0_kiosk_firefly_ID     = reasset_auto_id(dinomodNs);
    // ReAssetID tex0_kiosk_replay_disk_ID = reasset_auto_id(dinomodNs);
    reasset_textures_set(TEX_BANK_0, tex0_kiosk_gold_key_ID,    1, tex0_kiosk_gold_key,     tex0_kiosk_gold_key_end - tex0_kiosk_gold_key);
    reasset_textures_set(TEX_BANK_0, tex0_kiosk_silver_key_ID,  1, tex0_kiosk_silver_key,   tex0_kiosk_silver_key_end - tex0_kiosk_silver_key);
    reasset_textures_set(TEX_BANK_0, tex0_kiosk_firefly_ID,     1, tex0_kiosk_firefly,      tex0_kiosk_firefly_end - tex0_kiosk_firefly);
    // reasset_textures_set(TEX_BANK_0, tex0_kiosk_replay_disk_ID, 1, tex0_kiosk_replay_disk,  tex0_kiosk_replay_disk_end - tex0_kiosk_replay_disk);
    
    ReAssetID tex0_energy_egg_ID = reasset_auto_id(dinomodNs);
    ReAssetID tex0_energy_egg_moldy_ID = reasset_auto_id(dinomodNs);
    reasset_textures_set(TEX_BANK_0, tex0_energy_egg_ID,       1, tex0_custom_energy_egg,       tex0_custom_energy_egg_end - tex0_custom_energy_egg);
    reasset_textures_set(TEX_BANK_0, tex0_energy_egg_moldy_ID, 1, tex0_custom_energy_egg_moldy, tex0_custom_energy_egg_moldy_end - tex0_custom_energy_egg_moldy);

    //TEXTABLE (reference new tex0 icons)
    reasset_texture_table_set(reasset_base_id(TEXTABLE_25C_Kiosk_Gold_Key_Icon),    TEX_BANK_0, tex0_kiosk_gold_key_ID);
    reasset_texture_table_set(reasset_base_id(TEXTABLE_25D_Kiosk_Silver_Key_Icon),  TEX_BANK_0, tex0_kiosk_silver_key_ID);
    reasset_texture_table_set(reasset_base_id(TEXTABLE_25E_Kiosk_Firefly_Icon),     TEX_BANK_0, tex0_kiosk_firefly_ID);
    // reasset_texture_table_set(reasset_base_id(TEXTABLE_25F_Kiosk_Replay_Disk_Icon), TEX_BANK_0, tex0_kiosk_replay_disk_ID);
    reasset_texture_table_set(reasset_base_id(TEXTABLE_260_Energy_Egg_Icon),        TEX_BANK_0, tex0_energy_egg_ID);
    reasset_texture_table_set(reasset_base_id(TEXTABLE_261_Energy_Egg_Moldy_Icon),  TEX_BANK_0, tex0_energy_egg_moldy_ID);

    reasset_texture_table_set(reasset_base_id(TEXTABLE_266_Kiosk_Fox_Icon),         TEX_BANK_0, tex0_kiosk_fox_ID);
}

/* Adds a reconstructed Purple Mushroom model, and appends it to the `SHrocketmushroom` Object's model list. */
static void purple_mushroom_patch(void) {
    //Add new model for Purple Mushroom (recreated by using the leftover Purple Mushroom textures, and copying the vertex colours from "SHmushroombit"'s model pieces)
    {
        ReAssetID models_purple_mushroom_ID = reasset_base_id(0x24B); //TODO: append to Models instead of replacing this
        reasset_models_set(models_purple_mushroom_ID, REASSET_BASE_NAMESPACE, models_purple_mushroom, models_purple_mushroom_end - models_purple_mushroom);
        reasset_models_set_modanims(models_purple_mushroom_ID, modanim_purple_mushroom, modanim_purple_mushroom_end - modanim_purple_mushroom);
        reasset_models_set_amap(models_purple_mushroom_ID, amap_purple_mushroom, amap_purple_mushroom_end - amap_purple_mushroom);
    }

    //Reference the Purple Mushroom model in the `SHrocketmushroom` Object, so it can optionally be shown
    {
        ReAssetID objects_purple_mushroom_ID = reasset_base_id(571); //OBJ_SHrocketmushroom
        reasset_objects_set(objects_purple_mushroom_ID, REASSET_BASE_NAMESPACE, objects_purple_mushroom, objects_purple_mushroom_end - objects_purple_mushroom);
    }
}

//Revert changes to VampireBat object, allowing lock-on
static void vampire_bat_patch(void) {
    ReAssetID objects_vampirebat_id = reasset_base_id(53); //OBJ_VampireBat
    reasset_objects_set(objects_vampirebat_id, REASSET_BASE_NAMESPACE, objects_vampirebat, objects_vampirebat_end - objects_vampirebat);
}

//Add a seqJoint to BWLog, used for visually flipping it when mounting it "backwards"
static void bwlog_patch(void) {
    ReAssetID objects_bwlog_id = reasset_base_id(242); //OBJ_BWLog
    reasset_objects_set(objects_bwlog_id, REASSET_BASE_NAMESPACE, objects_bwlog, objects_bwlog_end - objects_bwlog);
}

//Add extra objSeqs to WarpPoint
static void warp_point_patch(void) {
    ReAssetID objects_warppoint_id = reasset_base_id(1124); //OBJ_WarpPoint
    reasset_objects_set(objects_warppoint_id, REASSET_BASE_NAMESPACE, objects_warppoint, objects_warppoint_end - objects_warppoint);
}

static void diamond_bay_additions(void) {
    ReAssetID db = reasset_base_id(MAP_DIAMOND_BAY);

    // Add fall reset EffectBox to the start of the DB river to prevent players from accessing
    // DB and VFP earlier than intended. Disables itself after the SH river is unblocked.
    {
        EffectBox_Setup riverFallResetBox = {
            .base = {
                .objId = OBJ_EffectBox,
                .loadFlags = OBJSETUP_LOAD_LEVEL,
                .fadeFlags = OBJSETUP_FADE_MANUAL,
                .loadDistance = 0xFF,
                .fadeDistance = 0xFF,
                .x = 1141.85f,
                .y = -956.03f,
                .z = -1551.03f
            },
            .yaw = (19832 / 256), // yaw
            .roll = 0, // pitch
            .halfWidth = 200, // x radius
            .halfHeight = 30, // y radius
            .halfLength = 100, // z radius
            .effect = EffectBox_EFFECT_Fall_Reset,
            .gamebitDisableValue = 1,
            .gamebitEnable = RIVER_BIT, // disable when the SwapStone Hollow river is unblocked
            .target = EffectBox_TARGET_Player
        };

        reasset_map_objects_set(db, reasset_auto_id(dinomodNs), &riverFallResetBox, sizeof(riverFallResetBox));
    }

    // Add dangerous water trigger at the start of the DB river to prevent players from going
    // this way without a log. The fall reset trigger only applies when the river is dry, so
    // we need something to stop players from fixing the river but not getting the DIM SpellStone.
    {
        Trigger_Setup drownArea = {
            .base = {
                .objId = OBJ_TriggerArea,
                .loadFlags = OBJSETUP_LOAD_LEVEL,
                .fadeFlags = OBJSETUP_FADE_MANUAL,
                .loadDistance = 0xFF,
                .fadeDistance = 0xFF,
                .x = 957.0f,
                .y = -1095.0f,
                .z = -1461.0f
            },
            .commands = {
                {
                    .condition = CMD_COND_IN | CMD_COND_RE_ENTER,
                    .id = TRG_CMD_HAZARD,
                    .param1 = 9, // dangerous water
                    .param2 = 0
                },
                {
                    .condition = CMD_COND_OUT | CMD_COND_RE_EXIT,
                    .id = TRG_CMD_HAZARD,
                    .param1 = 10, // safe water
                    .param2 = 0
                }
            },
            .sizeX = 255,
            .sizeY = 16,
            .sizeZ = 170,
            .rotationY = 0,
            .rotationX = 0,
            .conditionBitFlagIDs[0] = NO_GAMEBIT,
            .bitFlagID = NO_GAMEBIT
        };

        reasset_map_objects_set(db, reasset_auto_id(dinomodNs), &drownArea, sizeof(drownArea));
    }

    // Add another drown trigger after the second drop in the river (the deep spot where the vines can knock you down into)
    {
        Trigger_Setup drownArea = {
            .base = {
                .objId = OBJ_TriggerArea,
                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                .fadeFlags = OBJSETUP_FADE_MANUAL,
                .mapObjGroup = 0,
                .fadeDistance = 0xFF,
                .x = 354.0f,
                .y = -1440.0f,
                .z = -813.0f
            },
            .commands = {
                {
                    .condition = CMD_COND_IN | CMD_COND_RE_ENTER,
                    .id = TRG_CMD_HAZARD,
                    .param1 = 9, // dangerous water
                    .param2 = 0
                },
                {
                    .condition = CMD_COND_OUT | CMD_COND_RE_EXIT,
                    .id = TRG_CMD_HAZARD,
                    .param1 = 10, // safe water
                    .param2 = 0
                }
            },
            .sizeX = 255,
            .sizeY = 16,
            .sizeZ = 255,
            .rotationY = (12680 >> 8),
            .rotationX = 0,
            .conditionBitFlagIDs[0] = NO_GAMEBIT,
            .bitFlagID = NO_GAMEBIT
        };

        reasset_map_objects_set(db, reasset_auto_id(dinomodNs), &drownArea, sizeof(drownArea));
    }

    //Add HitAnimator for the top of SwapStone Hollow's waterfall
    //(There's one in SH's map too, but having a copy in Diamond Bay's objects seems to 
    // help this behave reliably, with this spot being on the boundary between two maps)
    {
        //block989 (Diamond Bay waterfall basin 1) (ledge-grab HITS line)
        HitAnimator_Setup hitA = {
            .base = {
                .objId = OBJ_HitAnimator,
                .actExclusions1 = 0, //NOTE: HITS line needs controlling regardless of current Act
                .loadFlags = OBJSETUP_LOAD_LEVEL,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 140,
                .fadeDistance = 140
            },
            COORDS_SETUP(1197.214,  -813,  -1546.568),
            .gamebitActivate = RIVER_BIT,
            .mode = HITANIMATOR_MODE_HITS_OFF,
            .hitsAnimatorID = 1
        };

        reasset_map_objects_set(db, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
    }

}

static void diamond_bay_modifications(void) {
    ReAssetID db = reasset_base_id(MAP_DIAMOND_BAY);
    ReAssetID dbTrkblk = reasset_base_id(48);
    int dbTrkblkBase = 974;

    //Diamond Bay river: BLOCKS edits
    {
        //Adjust animatorIDs for toggling river, plus seam fixes at the SH connection
        BLOCKS_REPLACE_BASE(dbTrkblk, dbTrkblkBase, 989, block989); //Waterfall basin 1 (dropping down from SwapStone Hollow)
        BLOCKS_REPLACE_BASE(dbTrkblk, dbTrkblkBase, 995, block995); //River bend 1 (near SwapStone Hollow)
        BLOCKS_REPLACE_BASE(dbTrkblk, dbTrkblkBase, 994, block994); //Waterfall basin 2 (second drop along river, approaching where rocks fall)
    }

    // Delete the dockpoints at the start of the DB river
    {
        ReAssetID riverDockpoint1 = reasset_base_id(0x41F04);
        ReAssetID riverDockpoint2 = reasset_base_id(0x30006);

        reasset_map_objects_delete(db, riverDockpoint1);
        reasset_map_objects_delete(db, riverDockpoint2);
    }

    // Increase the size of the trigger plane at the start of the DB river that
    // sets tricky's goal point and sets up some envfx. In vanilla, it's very easy to miss it.
    {
        Trigger_Setup* plane = reasset_map_objects_get(db, reasset_base_id(0x41EF0), NULL);
        plane->sizeX = 34; // scale 0.75 -> 2.125
        plane->base.loadDistance = 48; // increase load dist to compensate
    }

    // Add a gamebit to the SideLoad at the start of the DB river
    // (stops Tricky from warping down there when river's missing)
    {
        SideLoad_Setup* sideLoad = reasset_map_objects_get(db, reasset_base_id(0x42B6F), NULL);
        sideLoad->gamebitUnlocked = RIVER_BIT;
    }

    // Add a gamebit to the WaterFallSpray at the start of the DB river
    {
        WaterFallSpray_Setup_Dinomod* spray = reasset_map_objects_get(db, reasset_base_id(0x4205B), NULL);
        spray->gamebit = RIVER_BIT;
        spray->invertGamebit = TRUE;
    }

    // Walk group fixes
    {
        CurveSetup* curve;

        curve = GET_MAPS_OBJECT(db, 0x40A81); // on path to vfp
        curve->unk1A = 14;
        curve = GET_MAPS_OBJECT(db, 0x420BF); // on path to vfp
        curve->unk1A = 15;
        curve = GET_MAPS_OBJECT(db, 0x420C0); // on path to vfp
        curve->unk1A = 20;
    }
}

static void swapstone_circle_modifications(void) {
    ReAssetID swapStoneCircle = reasset_base_id(MAP_SWAPSTONE_CIRCLE);
    ReAssetID scTrkblk = reasset_base_id(21);
    int scBlocksBase = 637;

    //BLOCKS
    {
        BLOCKS_REPLACE_BASE(scTrkblk, scBlocksBase, 651, block651); //Fix UV issue just outside Discovery Falls
    }

    //Crawl to Discovery Falls
    {
        //Adjust endpoint, so there isn't a big pop in your position when starting a crawl back to SwapStone Circle
        CurveSetup* dfCrawlEnd = GET_MAPS_OBJECT(swapStoneCircle, 0x34350);
        dfCrawlEnd->pos.x = -12.309;
        dfCrawlEnd->pos.y = 166.362;
        dfCrawlEnd->pos.z = 2665.677;
        dfCrawlEnd->unk2C = DEGREES_TO_ANGLE8(284.8);
    }

    //Add texscrolls so Discovery Falls' initial area's water isn't static while crawling in
    {
        TexScroll_Setup texScrollData[] = {
            { COORDS_SETUP(-162.777, 160.360, 2949.891), .textureIndex = 36,   .blendTextureIndex = 0x14, .uSpeedB = -1, .vSpeedB = -1, .uSpeedA = 0, .vSpeedA = -3 }, //water (use lower falls' water texture)
            { COORDS_SETUP(-149.724, 163.000, 2635.210), .textureIndex = 1,    .blendTextureIndex = 3,    .uSpeedB =  0, .vSpeedB =  0, .uSpeedA = 0, .vSpeedA =  5 }, //waterfall
            { COORDS_SETUP(-146.172, 261.784, 2613.801), .textureIndex = 0x17, .blendTextureIndex = 0x14, .uSpeedB = -1, .vSpeedB = -1, .uSpeedA = 0, .vSpeedA = -5 }, //foam
        };

        for (u32 i = 0; i < ARRAYCOUNT(texScrollData); i++) {
            TexScroll_Setup* scroll = &texScrollData[i];
            scroll->base.objId = OBJ_texscroll2;
            scroll->base.loadFlags = OBJSETUP_LOAD_MAIN;
            scroll->base.fadeFlags = OBJSETUP_FADE_CAMERA;
            scroll->base.loadDistance = FADE_DISTANCE(640);
            scroll->base.fadeDistance = 32;
            scroll->gamebitActivate = NO_GAMEBIT;
            reasset_map_objects_set(swapStoneCircle, 
                reasset_auto_id(dinomodNs), scroll, sizeof(TexScroll_Setup)
            );
        }
    }

    //Fix unnecessary hidden polygons in the LightFoot Chief's model data
    //(There was a buggy extra triangle inside his jaw that was being drawn 10 times)
    {
        //Commented out for now, because the hidden polygons are kind of an entertaining obscure detail, 
        //plus they no longer cause problems anyway with the stale object shadow DL bug fixed!
        //MODELS_REPLACE_BASE(202, models_lightfoot_chief);
    }
}

static void discovery_falls_modifications(void) {
    ReAssetID discoveryFalls = reasset_base_id(MAP_DISCOVERY_FALLS);
    ReAssetID dfTrkblk = reasset_base_id(11);
    int dfBlocksBase = 319;

    //BLOCKS
    {
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 336, block336); //Entrance route - near SC: Fix UVs at base of cliff to the left of crawl point, fix gap in water, use clamped cliff textures and fix seams between them
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 340, block340); //Entrance route - corner: Fix missing 0 vertex alpha on water blend (at T-junction with WaterBaddie), minor UV cleanups, use clamped cliff textures
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 339, block339); //Lower Falls entrance: Fix hovering dockpoint, use clamped cliff textures
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 338, block338); //Lower Falls cliff-face: Fix broken decals on edges of climbable section and archway, clamped cliff textures
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 335, block335); //Lower Falls - west: fix up shore under toxic cave entrance, riverbed UV fixes, extend wooden poles, fix floating dockpoint, clamped cliff textures
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 333, block333); //Lower Falls - foodbag cave interior: fix z-fighting at the back of the ladder, align ladder with climb animation, minor UV fixes at the entrance
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 334, block334); //Lower Falls - foodbag cave entrance: minor UV fixes, use clamped cliff textures, colour discontinuity fix just inside cave
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 331, block331); //Middle Falls - cradle station 1: use clamped cliff textures, widescreen fix for turbine activation sequence
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 325, block325); //Middle Falls - cradle station 2: use clamped cliff textures, fix sudden skinniness in rope
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 329, block329); //Middle Falls - cradle station 3 and turbine: use clamped cliff textures, widescreen fix for turbine activation sequence, fix floating dockpoint
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 344, block344); //Middle Falls - mole cave entrance: fix camera clipping through wall when climbing up ladder, small UV fixes, align ladder with climb animation, add blend into the mole cave
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 330, block330); //Middle Falls - corner: fix issue where the rope got skinnier midway, minor UV fixes, use clamped cliff textures
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 326, block326); //Middle Falls - mole cave interior: align ladder with climb animation, minor UV fixes at entrance
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 332, block332); //Middle Falls - toxic cave interior: add missing animatorID to one of the crack shapes, hide dev shape, match ground UVs with section near ladder, fix UV seam to the left when facing podium
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 328, block328); //Upper Falls: use clamped cliff textures, fix gap in water, fix floating walkway supports and dockpoint, UV fixes
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 324, block324); //Upper Falls - rapids: use clamped cliff textures, minor UV fixes, add LOD for shrine area
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 327, block327); //Upper Falls - stalactite cave: UV fixes on floor, UV fixes on walls of climbable area, fix a section of the entrance arch being included in torches' vertex colour animation
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 322, block322); //Upper Falls - demolition cave: UV fixes, darken wall cracks slightly, optimise floor triangles
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 319, block319); //Upper Falls - whirlpool cave: UV fixes, transparency order fixes
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 320, block320); //Shrine area exit: move reverse side of destructible whirlpool cave wall here, use clamped cliff textures, add LODs for whirlpool cave and climb
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 321, block321); //Shrine exterior: fix gaps between vertices, orthagonalise shrine facade, improve oddly unstable collision, fix warped ground UVs, use clamped cliff textures, add LODs for interior, door, and rapids
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 343, block343); //Shrine interior: minor UV fixes
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 323, block323); //Shrine area exit climb to Upper Falls: minor UV fixes, add decal to indicate rock climb, use clamped cliff textures
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 341, block341); //BWC exit (corner): reduce UV warping, use clamped cliff textures
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 342, block342); //BWC exit: clean up some UVs, extend dockpoint so it's not hovering in the water, clamped cliff textures
        BLOCKS_REPLACE_BASE(dfTrkblk, dfBlocksBase, 337, block337); //Tunnel to MMP: clean up UVs and improve detail, fix discontinuity with MMP's first block
    }

    //MODELS
    {
        MODELS_REPLACE_BASE(252, models_dfpodium); //Fix an issue where the recess vertex positions were asymmetrical, causing the switch to look off-centre
        MODELS_REPLACE_BASE(253, models_dfpodiumswitch); //Fix an issue where the widths were asymmetrical, causing the switch to look off-centre
    }

    //MAPS - VisGrid
    {
        VisGridCellROM* gridA1 = reasset_maps_get_grid_a1(discoveryFalls, NULL);
        VisGridCellROM* gridA2 = reasset_maps_get_grid_a2(discoveryFalls, NULL);

        //Shrine interior visible from the waterfall basin below the whirlpool cave
        {
            u32 cellIdx = VISGRID_CELL_IDX(discoveryFalls, 1, 0);
            VISGRID_SET_CELL_RANGE_PAIRED(2, &gridA1[cellIdx], &gridA2[cellIdx], 9, 9, 7, 7);
        }

        //Upper Falls visible from just outside the shrine
        //(so it doesn't suddenly disappear looking back at it from the end of the rapids)
        {
            u32 cellIdx = VISGRID_CELL_IDX(discoveryFalls, 2, 0);
            VISGRID_SET_CELL_RANGE_PAIRED(2, &gridA1[cellIdx], &gridA2[cellIdx], 6, 6, 8, 9);
        }
    }

    //Align the podium switches exactly with their podiums
    {
        Vec3f positionOffset;
        u32 podiumUIDPairs[4][2] = {
            {0x00001fb7, 0x00001fb8 }, //Foodbag cave
            {0x00002036, 0x00002038 }, //Toxic cave
            {0x00002152, 0x00002153 }, //Whirlpool cave
            {0x00002148, 0x00002149 }  //Mole cave
        };
        for (u32 i = 0; i < ARRAYCOUNT(podiumUIDPairs); i++) {
            Ctrl103_Setup* podium = GET_MAPS_OBJECT(discoveryFalls, podiumUIDPairs[i][0]);
            UseObj_Setup* podiumSwitch = GET_MAPS_OBJECT(discoveryFalls, podiumUIDPairs[i][1]);

            //Tweak the mole cave podium very slightly, so it's exactly aligned with the crawl camera
            if (i == 3) {
                podium->base.x = 775.393;
                podium->base.z = -804.238;
                podium->yaw = DEGREES_TO_ANGLE8(126.89);
            }

            podiumSwitch->yaw = podium->yaw; //One of the switches didn't have the same yaw as its podium
            
            positionOffset.x = 0;
            positionOffset.y = 17;
            positionOffset.z = 11.5;

            rotate_point_by_angle_2D(positionOffset.x, positionOffset.z, &positionOffset.x, &positionOffset.z, podium->yaw << 8);

            podiumSwitch->base.x = podium->base.x + positionOffset.x;
            podiumSwitch->base.y = podium->base.y + positionOffset.y;
            podiumSwitch->base.z = podium->base.z + positionOffset.z;
        }
    }

    //Add sounds to small/medium waterfalls and rapids (only the large lower falls had sounds originally)
    {
        SfxPlayer_Setup_Dinomod sfxPlayers[] = {
            //Approach
            { .soundID = SOUND_BC4_Waterfall_Small, COORDS_SETUP(1130.275, 163, 54),    .base.mapObjGroup = DF_ObjGroup1_Entrance_Magic_Plant_Basin, .fadeDuration = 180, .gamebit = NO_GAMEBIT },    //Entrance
            { .soundID = SOUND_BC4_Waterfall_Small, COORDS_SETUP(994.810,  96,  448),   .base.mapObjGroup = DF_ObjGroup1_Entrance_Magic_Plant_Basin, .fadeDuration = 180, .volume = VOLUME_PERCENT(80), .pitch = -4 }, //Entrance cascade
            { .soundID = SOUND_BC4_Waterfall_Small, COORDS_SETUP(1177.916, 247, 1138),  .base.mapObjGroup = DF_ObjGroup1_Entrance_Magic_Plant_Basin, .fadeDuration = 180, .volume = VOLUME_PERCENT(60), .pitch = 0 },  //Secluded waterfalls 1
            { .soundID = SOUND_BC4_Waterfall_Small, COORDS_SETUP(1081.721, 247, 1222),  .base.mapObjGroup = DF_ObjGroup1_Entrance_Magic_Plant_Basin, .fadeDuration = 180, .volume = VOLUME_PERCENT(60), .pitch = 2 },  //Secluded waterfalls 2
            { .soundID = SOUND_BC4_Waterfall_Small, COORDS_SETUP(1020.721, 183, 817.5), .base.mapObjGroup = DF_ObjGroup1_Entrance_Magic_Plant_Basin, .fadeDuration = 180, .volume = VOLUME_PERCENT(80), .pitch = -3 }, //Secluded waterfalls cascade 1
            { .soundID = SOUND_BC4_Waterfall_Small, COORDS_SETUP(1002.129, 96,  740),   .base.mapObjGroup = DF_ObjGroup1_Entrance_Magic_Plant_Basin, .fadeDuration = 180, .volume = VOLUME_PERCENT(80), .pitch = -7 }, //Secluded waterfalls cascade 2

            //Lower Falls
            { .soundID = SOUND_BC4_Waterfall_Small, COORDS_SETUP(745.306,  30,  760.75), .base.mapObjGroup = DF_ObjGroup2_Lower_Falls, .fadeDuration = 180, .volume = VOLUME_PERCENT(80), .pitch = -6 }, //Cascade to lower falls
            
            //Middle Falls
            { .soundID = SOUND_BC5_Waterfall_Medium, COORDS_SETUP(-1062.626, 391, -180.5),   .base.mapObjGroup = DF_ObjGroup14_Middle_and_Upper_Falls, .fadeDuration = 180, .volume = VOLUME_PERCENT(66), .pitch = -4, .halfRadius = 320/2 }, //Under turbine
            { .soundID = SOUND_BC5_Waterfall_Medium, COORDS_SETUP(-1017.616, 391, -534.851), .base.mapObjGroup = DF_ObjGroup14_Middle_and_Upper_Falls, .fadeDuration = 180, .volume = VOLUME_PERCENT(100), .pitch = -1, .halfRadius = 320/2 }, //Under upper rope platform
            
            //Upper Falls
            { .soundID = SOUND_BC6_Waterfall_Large, COORDS_SETUP(-1672.693, 514, -408.609), .base.loadDistance = FADE_DISTANCE(960), .fadeDuration = 180, .volume = VOLUME_PERCENT(25), .pitch = -2, .halfRadius = 640/4, .flags = SfxPlayer_CUSTOMFLAG_20_Double_Radius }, //Middle of upper falls
            { .soundID = SOUND_BC5_Waterfall_Medium, COORDS_SETUP(-1744.202, 490, -428.392), .base.loadDistance = FADE_DISTANCE(320), .fadeDuration = 60, .volume = VOLUME_PERCENT(100), .pitch = 2, .halfRadius = 320/2 }, //Stalactite cave entrance
            
            //Upper Falls Rapids
            { .soundID = SOUND_BC6_Waterfall_Large, COORDS_SETUP(-1039.484, 460, -1116), .base.loadDistance = FADE_DISTANCE(960), .fadeDuration = 180, .volume = VOLUME_PERCENT(50), .pitch = 2, .halfRadius = 640/4, .flags = SfxPlayer_CUSTOMFLAG_20_Double_Radius }, //Middle of rapids
            { .soundID = SOUND_BC6_Waterfall_Large, COORDS_SETUP(-918.864, 514, -1280), .base.loadDistance = FADE_DISTANCE(960), .fadeDuration = 180, .volume = VOLUME_PERCENT(100), .pitch = 6, .halfRadius = 640/4, .flags = SfxPlayer_CUSTOMFLAG_20_Double_Radius }, //Top of rapids waterfall
            { .soundID = SOUND_BC5_Waterfall_Medium, COORDS_SETUP(-923, 162, -1295),     .base.mapObjGroup = DF_ObjGroup3_Shrine_Exterior, .fadeDuration = 120, .volume = VOLUME_PERCENT(100), .pitch = -3, .halfRadius = 640/4, .flags = SfxPlayer_CUSTOMFLAG_20_Double_Radius  }, //Bottom of rapids waterfall
            
            //Stalactite Cave (not in an objGroup, since it's on the boundary between two objGroups)
            { .soundID = SOUND_BC4_Waterfall_Small, COORDS_SETUP(-2333, 503, -576), .base.loadDistance = FADE_DISTANCE(320), .fadeDuration = 120, .volume = VOLUME_PERCENT(70), .pitch = 0 }, //Cascade down to demolition cave
            
            //Whirlpool Cave
            { .soundID = SOUND_BC4_Waterfall_Small, COORDS_SETUP(-2384.841, 419.5, -1496.5), .base.mapObjGroup = DF_ObjGroup8_Whirlpool_Cave, .fadeDuration = 120, .volume = VOLUME_PERCENT(50), .pitch = 0 }, //Cascades into whirlpool cave
            
            //Shrine Exterior Area
            { .soundID = SOUND_BC4_Waterfall_Small, COORDS_SETUP(-1884, 151, -1683), .base.mapObjGroup = DF_ObjGroup3_Shrine_Exterior, .fadeDuration = 30, .volume = VOLUME_PERCENT(100), .pitch = 2, .gamebit = BIT_DF_Whirlpool_Cave_Wall_Demolition_Finished }, //Under whirlpool cave
        };

        for (u32 i = 0; i < ARRAYCOUNT(sfxPlayers); i++) {
            SfxPlayer_Setup_Dinomod* sfx = &sfxPlayers[i];
            sfx->base.objId = OBJ_sfxPlayer;

            if (sfx->halfRadius == 0) {
                sfx->halfRadius = 320/2;
            }

            if (sfx->base.mapObjGroup < 32) {
                sfx->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
            } else {
                sfx->base.loadFlags = OBJSETUP_LOAD_MAIN;
            }
            sfx->base.fadeDistance = FADE_DISTANCE(320);

            sfx->flags |= SfxPlayer_FLAG_1_Looping_Sound | 
                          SfxPlayer_FLAG_2_Play_if_Gamebit_Set | 
                          SfxPlayer_CUSTOMFLAG_40_Play_if_Gamebit_Set_on_Setup;
            if (sfx->fadeDuration > 0) {
                sfx->flags |= SfxPlayer_CUSTOMFLAG_10_Fade;
            }

            if (sfx->gamebit == 0) {
                sfx->gamebit = NO_GAMEBIT;
            }

            reasset_map_objects_set(discoveryFalls, 
                reasset_auto_id(dinomodNs), &sfxPlayers[i], sizeof(SfxPlayer_Setup));
        }
    }

    //Add dismount direction offsets to all the DFdockpoints
    {
        typedef struct {
            u32 uID;
            Vec2f dismountTarget; //In mapSpace
            Vec3f newPosition; //Optional, ignored if all 0
        } DFdockpoint_DismountAdjust;

        #define SAME_POSITION VEC3F(0, 0, 0)

        DFdockpoint_DismountAdjust dockpointAdjustments[] = {
            //Lower Falls
            { 0x00001f47, VEC2F(232.978, 1168.050), SAME_POSITION }, //First dockpoint, needed to get to HighTop
            { 0x00001f4e, VEC2F(-579.010, 378.428), SAME_POSITION }, //Shore near HighTop, leading up to rockface climb
            { 0x00001f4b, VEC2F(417.802, 1717.921), VEC3F(311.196, 0, 1739.530) }, //Near BWC (moved slightly too, since it was awkward to mount)
            
            //Middle Falls
            { 0x00001fab, VEC2F(-512.373, -35.345), SAME_POSITION }, //Just in front of the climb up to the middle falls, near the foodbag cave
            { 0x00001fac, VEC2F(302.188, -133.768), SAME_POSITION },  //Shore under Toxic Cave ladder
            { 0x0000203c, VEC2F(-789.138, -452.946), SAME_POSITION }, //Shore in front of turbine jetty

            //Upper Falls
            { 0x00002046, VEC2F(-1371.635, -614.792), SAME_POSITION }, //Shore before rapids, near where Kyte drags over and secures a rope
            { 0x00002047, VEC2F(-1479.705, -64.625), SAME_POSITION },  //Shore near turbine, between all the ledges and rocks
            
            //Shrine Exterior
            { 0x0000204a, VEC2F(-1009.111, -1837.673), SAME_POSITION }, //Just in front of the shrine
            { 0x000025f4, VEC2F(-1620.400, -1327.123), SAME_POSITION }, //Shore below the ladder up to the long exit climb
            
            //Tunnel to BWC
            { 0x00001f4d, VEC2F(-1187.813, 771.222), SAME_POSITION }, //Just before the archway into MMP
        };

        for (u32 i = 0; i < ARRAYCOUNT(dockpointAdjustments); i++) {
            DFdockpoint_DismountAdjust* adjust = &dockpointAdjustments[i];
            DFdockpoint_Setup* dockpoint = GET_MAPS_OBJECT(discoveryFalls, adjust->uID);
            if (adjust->newPosition.x || adjust->newPosition.y || adjust->newPosition.z) {
                dockpoint->base.x = adjust->newPosition.x;
                dockpoint->base.y = adjust->newPosition.y;
                dockpoint->base.z = adjust->newPosition.z;
            }
            dockpoint->dismountOffsetX = (adjust->dismountTarget.x - dockpoint->base.x) / 8;
            dockpoint->dismountOffsetZ = (adjust->dismountTarget.y - dockpoint->base.z) / 8;
        }
    }

    //Approach (from SwapStone Circle)
    {
        //Adjust initial save point/music activator
        {
            Trigger_Setup* plane = GET_MAPS_OBJECT(discoveryFalls, 0x000426cc);
            plane->base.y = 152; //Snap to ground level
            plane->sizeX = TRIGGER_SCALE(0.976); //Scale up (it used to be possible to miss the plane by hugging the wall)
        }

        //Add texscrolls to the waterfalls' foam
        {
            TexScroll_Setup texScrollData[] = {
                { COORDS_SETUP(1130.276, 163, 75.210) },
                { COORDS_SETUP(1000, 135, 697) },
            };

            for (u32 i = 0; i < ARRAYCOUNT(texScrollData); i++) {
                TexScroll_Setup* scroll = &texScrollData[i];
                scroll->base.objId = OBJ_texscroll2;
                scroll->base.loadFlags = OBJSETUP_LOAD_MAIN;
                scroll->base.fadeFlags = OBJSETUP_FADE_CAMERA;
                scroll->base.loadDistance = FADE_DISTANCE(640);
                scroll->base.fadeDistance = 32;
                scroll->textureIndex = 1;
                scroll->blendTextureIndex = 3;
                scroll->vSpeedA = 2;
                scroll->gamebitActivate = NO_GAMEBIT;
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), scroll, sizeof(TexScroll_Setup)
                );
            }
        }

        //Adjust TriggerPlane just as you enter the main Lower Falls
        {
            Trigger_Setup* plane = GET_MAPS_OBJECT(discoveryFalls, 0x00001e85);
            plane->sizeX = TRIGGER_SCALE(1.7f); //Increase size just in case you might pass over it when noclipping
            DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(DF_ObjGroup1_Entrance_Magic_Plant_Basin, plane, 4, 5);
        }

        //Add LOD for the small piece of the Lower Falls visible from the crawlspace
        {
            LODAnimator_Setup lod = {
                .base = {
                    .objId = OBJ_LODAnimator,
                    .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .mapObjGroup = DF_ObjGroup1_Entrance_Magic_Plant_Basin,
                    .fadeDistance = 50
                },
                COORDS_SETUP(877.578, 289.378, 546.314),
                .animatorID = 10,
                .gridOffsetZ = +1,
                .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load
            };
            reasset_map_objects_set(discoveryFalls, 
                reasset_auto_id(dinomodNs), &lod, sizeof(lod));
        }
    }

    //Kyte's rope fastening sequences
    {
        //Rope near BlackWater Canyon 
        {
            //Ensure its position is correctly restored on revisiting
            {
                //DFSequences object
                SeqObj_Setup* dfSeqObj = GET_MAPS_OBJECT(discoveryFalls, 0x1F63);
                dfSeqObj->gamebitHasPlayed = BIT_DF_Played_Seq_0016_Kyte_Secures_Rope_Near_BWC;
                dfSeqObj->replayStartTime = 0; //Don't replay (seq preempts nearly work as an approach for restoring the ropes' states,
                                            //except it briefly makes the rope's spring dynamics go haywire on load, because of the 
                                            //large position change.)

                //Rope grab TriggerPoint (switch the one near the loose rope end off if Kyte's sequence hasn't played yet)
                Trigger_Setup* ropeGrabPoint = GET_MAPS_OBJECT(discoveryFalls, 0x421e2);
                ropeGrabPoint->conditionBitFlagIDs[0] = dfSeqObj->gamebitHasPlayed;
            }

            //Play the sequence automatically if Kyte takes too long trying to reach her TriggerPlane
            {
                CurveSetup* findCurve = GET_MAPS_OBJECT(discoveryFalls, 0x40b58);
                findCurve->type22.usedBit = BIT_DF_Play_Seq_0016_Kyte_Secures_Rope_Near_BWC;

                FindKyteObject_Setup_Dinomod* kyteFind = GET_MAPS_OBJECT(discoveryFalls, 0x00032f04);
                kyteFind->flags |= FindKyteObject_FLAG_2_Set_Gamebit_After_Timeout;
                kyteFind->timerSeconds = 10;
            }
        }

        //Rope near upper falls 
        {
            //Ensure its position is correctly restored on revisiting
            {
                //DFSequences object
                SeqObj_Setup* dfSeqObj = GET_MAPS_OBJECT(discoveryFalls, 0x2569);
                dfSeqObj->gamebitHasPlayed = BIT_DF_Played_Seq_000F_Kyte_Secures_Rope_Upper_Falls;
                dfSeqObj->replayStartTime = 0; //Don't replay

                //Rope grab TriggerPoint (switch the one near the loose rope end off if Kyte's sequence hasn't played yet)
                Trigger_Setup* ropeGrabPoint = GET_MAPS_OBJECT(discoveryFalls, 0x421e0);
                ropeGrabPoint->conditionBitFlagIDs[0] = dfSeqObj->gamebitHasPlayed;
            }

            //Play the sequence automatically if Kyte takes too long trying to reach her TriggerPlane
            {
                CurveSetup* findCurve = GET_MAPS_OBJECT(discoveryFalls, 0x2567);
                findCurve->type22.usedBit = BIT_DF_Play_Seq_000F_Kyte_Secures_Rope_Upper_Falls;

                FindKyteObject_Setup_Dinomod* kyteFind = GET_MAPS_OBJECT(discoveryFalls, 0x00032f20);
                kyteFind->flags |= FindKyteObject_FLAG_2_Set_Gamebit_After_Timeout;
                kyteFind->timerSeconds = 10;
            }
        }

        //DFRopeNodes
        {
            typedef struct {
                ObjSetup base;
                u8 id;
            } DLL420_Setup;

            //Move Kyte's initial rope setups into their own objGroups
            {   
                //Rope near BWC
                {
                    u32 kyteRopeNodesBWC[] = {
                        0x00001f64, 
                        0x00001f6a
                    };
                    for (u32 i = 0; i < ARRAYCOUNT(kyteRopeNodesBWC); i++) {
                        ObjSetup* ropeNode = GET_MAPS_OBJECT(discoveryFalls, kyteRopeNodesBWC[i]);
                        ropeNode->loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                        ropeNode->mapObjGroup = DF_ObjGroup_Rope_BWC_Detached;
                    }
                }

                //Rope near Upper Falls
                {
                    u32 kyteRopeNodesUpperFalls[] = {
                        0x00002565, 
                        0x00002566
                    };
                    for (u32 i = 0; i < ARRAYCOUNT(kyteRopeNodesUpperFalls); i++) {
                        ObjSetup* ropeNode = GET_MAPS_OBJECT(discoveryFalls, kyteRopeNodesUpperFalls[i]);
                        ropeNode->loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                        ropeNode->mapObjGroup = DF_ObjGroup_Rope_Upper_Falls_Detached;
                    }
                }
            }

            //Add already-attached versions of the rope setups, in separate objGroups
            {
                //Rope near BWC
                {
                    DLL420_Setup ropeNodes[] = {
                        { COORDS_SETUP(-16.754, 323.967, 1383.605), .id = 13 },
                        { COORDS_SETUP(-323.211,  311.6, 1225.899), .id = 14 },
                    };

                    for (u32 i = 0; i < ARRAYCOUNT(ropeNodes); i++) {
                        ObjSetup* ropeNode = (ObjSetup*)&ropeNodes[i];
                        ropeNode->objId = OBJ_DFropenode;
                        ropeNode->loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                        ropeNode->fadeFlags = OBJSETUP_FADE_CAMERA;
                        ropeNode->mapObjGroup = DF_ObjGroup_Rope_BWC_Attached;
                        ropeNode->fadeDistance = 0xFF;
                        reasset_map_objects_set(discoveryFalls, 
                            reasset_auto_id(dinomodNs), ropeNode, sizeof(DLL420_Setup));
                    }
                }

                //Rope near Upper Falls
                {
                    DLL420_Setup ropeNodes[] = {
                        { COORDS_SETUP(-1169.473, 679.081, -610.168), .id = 15 },
                        { COORDS_SETUP(-917.637, 579.300, -103.565),  .id = 16 },
                    };

                    for (u32 i = 0; i < ARRAYCOUNT(ropeNodes); i++) {
                        ObjSetup* ropeNode = (ObjSetup*)&ropeNodes[i];
                        ropeNode->objId = OBJ_DFropenode;
                        ropeNode->loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                        ropeNode->fadeFlags = OBJSETUP_FADE_CAMERA;
                        ropeNode->mapObjGroup = DF_ObjGroup_Rope_Upper_Falls_Attached;
                        ropeNode->fadeDistance = 0x32;
                        reasset_map_objects_set(discoveryFalls, 
                            reasset_auto_id(dinomodNs), ropeNode, sizeof(DLL420_Setup));
                    }
                }
            }
        }
    }

    //Lower Falls
    {
        //Edit the TriggerPoint that activates the HighTop's cutscene so the player must be riding the log
        {
            Trigger_Setup* point = GET_MAPS_OBJECT(discoveryFalls, 0x00001e86);
            point->activatorObjType = OBJTYPE_Vehicle;
            point->commands[0].condition |= CMD_COND_CONTINUOUS;
            point->conditionBitFlagIDs[0] = CHECK_IF_GAMEBIT_UNSET | BIT_DF_Play_Seq_0168_Krystal_Meets_HighTop_Archaeologist;
        }

        //Cave under Lower Falls
        {
            //Add a TriggerCylinder bringing the camera closer (avoiding getting stuck at entrance)
            Trigger_Setup cylinder = {
                .base = {
                    .objId = OBJ_TriggerCylinder,
                    .loadFlags = OBJSETUP_LOAD_MAIN,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .loadDistance = 50,
                    .fadeDistance = 50,
                },
                COORDS_SETUP(350.751, 0, -128.523),
                .rotationY = TRIGGER_YAW(0),
                .rotationX = 0,
                .sizeX = 143,
                .sizeY = 64 * 2,
                .sizeZ = 0x10,
                .conditionBitFlagIDs[0] = NO_GAMEBIT,
                .bitFlagID = NO_GAMEBIT
            };
            ENTER_CAMERAACTION(0, 0x7D, &cylinder, 0); //Use CameraAction (closer camera with higher FOV)
            EXIT_CAMERAACTION(0, 1, &cylinder, 1); //Use default camera
            reasset_map_objects_set(discoveryFalls, 
                reasset_auto_id(dinomodNs), &cylinder, sizeof(cylinder));
        }

        //Foodbag Cave
        {
            //Move XYZAnimator out of ObjGroup
            //(since the raised ladder geometry starts flickering between its up/down state when the XYZAnimator unloads on the way out)
            //TODO: revisit this once XYZAnimator is decompiled and try to come up with a better fix that keeps it in its objGroup
            {
                ObjSetup* ladderAnimator = GET_MAPS_OBJECT(discoveryFalls, 0x00031b47);
                ladderAnimator->loadFlags = OBJSETUP_LOAD_MAIN;
                ladderAnimator->loadDistance = FADE_DISTANCE(640);
            }

            //Add a StaticCamera setup to the entrance (based on Rare's mostly finished camera setup for the ladder down to the mole cave)
            {
                #define CAM_ID_FOODBAG_CAVE_UPPER 103
                #define CAM_ID_FOODBAG_CAVE_LOWER 104

                StaticCamera_Setup staticCams[] = {
                    { COORDS_SETUP(-626.109, 406.964, 300), .cameraID = CAM_ID_FOODBAG_CAVE_UPPER, .fov = 80, .flags = CamStatic_LOOK_AT },
                    { COORDS_SETUP(-640.000, 325.000, 300), .cameraID = CAM_ID_FOODBAG_CAVE_LOWER, .fov = 70, .flags = CamStatic_LOOK_AT },
                };

                for (u32 i = 0; i < ARRAYCOUNT(staticCams); i++) {
                    StaticCamera_Setup* cam = &staticCams[i];
                    cam->base.objId = OBJ_StaticCamera;
                    cam->base.loadFlags = OBJSETUP_LOAD_MAIN;
                    cam->base.fadeFlags = OBJSETUP_FADE_CAMERA;
                    cam->base.loadDistance = FADE_DISTANCE(320);
                    cam->base.fadeDistance = 50;
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), cam, sizeof(StaticCamera_Setup));
                }
            }

            //Edit existing TriggerPlane to activate the upper camera
            {
                //Top of climb
                {
                    Trigger_Setup* plane = GET_MAPS_OBJECT(discoveryFalls, 0x30a4e);
                    ENTER_CAMERAACTION(1, CAM_ID_FOODBAG_CAVE_UPPER, plane, 2); //Use upper StaticCamera
                    EXIT_CAMERAACTION(0, 1, plane, 3); //Use CamNormal
                }
            }

            //Add TriggerPlanes activating the cameras
            {
                //Middle of climb
                {
                    Trigger_Setup plane = {
                        .base = {
                            .objId = OBJ_TriggerPlane,
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = 50,
                            .fadeDistance = 50,
                        },
                        COORDS_SETUP(-623.472, 295.388, 321),
                        .rotationY = TRIGGER_YAW(90),
                        .rotationX = DEGREES_TO_ANGLE8(270),
                        .sizeX = TRIGGER_SCALE(0.375),
                        .sizeY = 0x10,
                        .sizeZ = 0x10,
                        .conditionBitFlagIDs[0] = NO_GAMEBIT,
                        .bitFlagID = NO_GAMEBIT
                    };
                    ENTER_CAMERAACTION(1, CAM_ID_FOODBAG_CAVE_LOWER, &plane, 0); //Use lower StaticCamera
                    EXIT_CAMERAACTION(1, CAM_ID_FOODBAG_CAVE_UPPER, &plane, 1); //Use upper StaticCamera
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                }

                //Base of climb
                {
                    Trigger_Setup plane = {
                        .base = {
                            .objId = OBJ_TriggerPlane,
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = 50,
                            .fadeDistance = 50,
                        },
                        COORDS_SETUP(-623.472, 261.932, 321),
                        .rotationY = TRIGGER_YAW(90),
                        .rotationX = DEGREES_TO_ANGLE8(270),
                        .sizeX = TRIGGER_SCALE(0.375),
                        .sizeY = 0x10,
                        .sizeZ = 0x10,
                        .conditionBitFlagIDs[0] = NO_GAMEBIT,
                        .bitFlagID = NO_GAMEBIT
                    };
                    EXIT_CAMERAACTION(1, CAM_ID_FOODBAG_CAVE_LOWER, &plane, 0); //Use lower StaticCamera
                    ENTER_CAMERAACTION(0, 1, &plane, 1); //Use CamNormal
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                }
            }
        } 

        //Tunnel to MMP
        {
            //Move most tunnel objects into a new objGroup of their own (so the Lower Falls group can unload)
            {
                u32 tunnelUIDs[] = {
                    0x00041393, //TriggerPlane
                    0x00040b88, //DFLantern
                    0x00001f4d, //DFdockpoint
                    0x00034c03, //SmallCrate
                    0x00034c04, //SmallCrate
                    0x00034c05, //SmallCrate
                    0x00034017, //FXEmit (drips)
                    0x00034018, //FXEmit (drips)
                    0x00034019, //FXEmit (drips)
                    0x0003401a, //FXEmit (drips)
                    0x0003401c, //FXEmit (drips)
                };
                for (u32 i = 0; i < ARRAYCOUNT(tunnelUIDs); i++) {
                    ObjSetup* obj = GET_MAPS_OBJECT(discoveryFalls, tunnelUIDs[i]);
                    obj->loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                    obj->mapObjGroup = DF_ObjGroup_Tunnel_to_MMP;
                }
            }

            //Add a TriggerPlane at the entrance to the tunnel, loading/unloading the tunnel objGroup
            {
                Trigger_Setup plane = {
                    .base = {
                        .objId = OBJ_TriggerPlane,
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = 50,
                        .fadeDistance = 50,
                    },
                    COORDS_SETUP(-356.967, 0, 969.342),
                    .rotationY = TRIGGER_YAW(98),
                    .sizeX = TRIGGER_SCALE(1.38),
                    .sizeY = 0x10,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = NO_GAMEBIT,
                    .bitFlagID = NO_GAMEBIT
                };
                //Bring the camera closer (avoiding getting stuck at entrance)
                ENTER_CAMERAACTION(0, 0x3D, &plane, 0); //Use CameraAction (closer)
                EXIT_CAMERAACTION(0, 1, &plane, 1); //Use default camera

                //Load/unload tunnel objects
                DIRECTIONAL_OBJGROUP_TOGGLE(DF_ObjGroup_Tunnel_to_MMP, &plane, 2, 3);
                DIRECTIONAL_OBJGROUP_TOGGLE(DF_ObjGroup_MMP_Door, &plane, 4, 5);

                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &plane, sizeof(plane));
            }

            //Add a TriggerPlane, loading/unloading the main Lower Falls objGroup further in
            {
                Trigger_Setup plane = {
                    .base = {
                        .objId = OBJ_TriggerPlane,
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = 50,
                        .fadeDistance = 50,
                    },
                    COORDS_SETUP(-955.792, 0, 1013.321),
                    .rotationY = TRIGGER_YAW(29),
                    .sizeX = TRIGGER_SCALE(0.95),
                    .sizeY = 0x10,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = NO_GAMEBIT,
                    .bitFlagID = NO_GAMEBIT
                };
                DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(DF_ObjGroup2_Lower_Falls, &plane, 0, 1);

                //Release the close camera once in the wider part of the cave
                ENTER_CAMERAACTION(0, 1, &plane, 2); //Use default camera
                EXIT_CAMERAACTION(0, 0x3D, &plane, 3); //Use CameraAction (closer)

                //Use the remaining slots to clean up any objGroups that should already be off here, just in case
                ENTER_OBJGROUP_OFF(DF_ObjGroup1_Entrance_Magic_Plant_Basin, &plane, 4);
                ENTER_OBJGROUP_OFF(DF_ObjGroup3_Shrine_Exterior, &plane, 5);
                ENTER_OBJGROUP_OFF(DF_ObjGroup4_Toxic_Cave, &plane, 6);
                ENTER_OBJGROUP_OFF(DF_ObjGroup5_Mole_Cave, &plane, 7);

                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &plane, sizeof(plane));
            }

            //Fix the log disappearing as soon as you step into MMP
            {
                //Apply this to any dockpoints whose logs could be brought as far as the MMP entrance
                u32 dockpointUIDs[] = {
                    //Tunnel to BWC
                    0x00001f4d, //Just before the archway into MMP

                    //Lower Falls
                    0x00001f47, //First dockpoint, needed to get to HighTop
                    0x00001f4e, //Shore near HighTop, leading up to rockface climb
                    0x00001f4b, //Near BWC (moved slightly too, since it was awkward to mount)
                    
                    //Middle Falls
                    0x00001fab, //Just in front of the climb up to the middle falls, near the foodbag cave
                    0x00001fac,  //Shore under Toxic Cave ladder
                    0x0000203c, //Shore in front of turbine jetty

                    //Upper Falls
                    0x00002046, //Shore before rapids, near where Kyte drags over and secures a rope
                    0x00002047, //Shore near turbine, between all the ledges and rocks

                    //Shrine area's dockpoints can be ignored, since there should be no way to get the log out of that area
                };
                for (u32 i = 0; i < ARRAYCOUNT(dockpointUIDs); i++) {
                    DFdockpoint_Setup* dockpoint = GET_MAPS_OBJECT(discoveryFalls, dockpointUIDs[i]);
                    dockpoint->options = DFdockpoint_OPTION_1_Create_Log_Without_MapID;
                }
            }

            //Fix duplicate TriggerPlane near the dockpoint, which's rotated strangely and stops music early
            {
                //Delete duplicate
                reasset_map_objects_delete(discoveryFalls, reasset_base_id(0x00041394));
                
                //Add Kyte flight command to the nearby archway TriggerPlane (which had nearly all the same commands, except this one) 
                Trigger_Setup* plane = GET_MAPS_OBJECT(discoveryFalls, 0x00041393);
                ENTER_KYTE_FLIGHT_GROUP(0x9e, plane, 2);

                //Move the archway TriggerPlane fully inside the MMP door, so DF's music doesn't stop when standing in front of the door
                plane->base.x = -1262;
                plane->base.y = 4;
                plane->base.z = 964;
            }

            //Add the unused MMP door (optional)
            {
                //The door itself
                {
                    SeqDoor_Setup door = {
                        .base = {
                            .objId = OBJ_DFmoondoor,
                            .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .mapObjGroup = DF_ObjGroup_MMP_Door,
                            .fadeDistance = FADE_DISTANCE(640*2),
                        },
                        COORDS_SETUP(-1263, 4, 964),
                        .yaw = DEGREES_TO_ANGLE8(90),
                        .scale = 0x41,
                        .gamebitOpenA = NO_GAMEBIT,
                        .gamebitOpenB = NO_GAMEBIT,
                        .gamebitRestoreState = DINOMOD_BIT_972_DF_Open_Door_to_MMP,
                        .options = SeqDoor_OPTION_1_Delay_Play_Until_Gamebit_Set | 
                                            SeqDoor_OPTION_2_Unload_If_Already_Open | 
                                            SeqDoor_OPTION_4_Unload_At_End_of_Sequence
                    };
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &door, sizeof(door));
                }

                //Add a TriggerPlane, opening the door on approach (if its conditions for opening are met)
                {
                    Trigger_Setup plane = {
                        .base = {
                            .objId = OBJ_TriggerPlane,
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = 50,
                            .fadeDistance = 50,
                        },
                        COORDS_SETUP(-963.578, 0, 999.343),
                        .rotationY = TRIGGER_YAW(29),
                        .sizeX = TRIGGER_SCALE(0.95),
                        .sizeY = 0x10,
                        .sizeZ = 0x10,
                        .bitFlagID = NO_GAMEBIT,
                        .conditionBitFlagIDs[0] = BIT_ALWAYS_1
                    };
                    //Set a gamebit causing DFlevelcontrol to check if the door should open
                    ENTER_GAMEBIT(DINOMOD_BIT_974_DF_Query_Open_Door_to_MMP, TRUE, &plane, 0);

                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                }

                //Don't let Kyte fly through the door until it's open
                {
                    u32 kyteCurveUIDs[] = {
                        0x00042c5e,
                        0x00042c5f,
                    };
                    for (u32 i = 0; i < ARRAYCOUNT(kyteCurveUIDs); i++) {
                        CurveSetup* curve = GET_MAPS_OBJECT(
                            reasset_base_id(MAP_MOON_MOUNTAIN_PASS), 
                            kyteCurveUIDs[i]
                        );
                        curve->type22.activeBit = DINOMOD_BIT_975_DF_Kyte_Can_Fly_Through_Door_to_MMP;
                    }
                }
            }
        }

        //Climb to Middle Falls
        {
            Trigger_Setup* plane = GET_MAPS_OBJECT(discoveryFalls, 0x00040c31);
            DIRECTIONAL_OBJGROUP_TOGGLE(DF_ObjGroup7, plane, 3, 4);

            //Don't load objGroup7 when exiting foodbag cave (since it's an empty group being repurposed for Middle Falls)
            plane = GET_MAPS_OBJECT(discoveryFalls, 0x00030a8e);
            EMPTY_TRIGGER_COMMAND(plane, 2);
        }

        //Lower Falls' texscroll2s
        /* The Lower Falls and Middle Falls' texscroll2s scroll the water at different speeds (Middle Falls is -4, Lower Falls is -3)
           There's a slight problem with this: the two blocks that contain the Lower Falls' waterfalls scroll all of their water
           at the Lower Falls' slower speed (even the small section at the top of the waterfalls), and this speed difference creates a
           seam across all the water at the start of the Middle Falls. To fix this, the slower-moving water has been changed to use a
           different textureID (Rare kept a duplicate of the water texture, seemingly for situations like this) and the Lower Falls'
           texscroll2s are all updated to scroll that texture. A pair of texscroll2s have also been added at the top of the waterfalls,
           so the section of water there still scrolls (but at the same speed as the rest of the Middle Falls' water, avoiding the seam!)
        */
        {
            //Edit the Lower Falls' texscroll2s so they target tex1_399 (scrollTable36)
            {
                u32 waterScrollUIDs[] = {
                    0x00002de3, //Entrance route 1
                    0x00002de4, //Entrance route 2
                    0x00002dee, //Lower Falls (under foodbag cave)
                    0x00002def, //Lower Falls (under toxic cave)
                    0x00002de8, //Lower Falls (entrance)
                    0x00002dea, //Lower Falls (outside tunnel to MMP)
                    0x00002deb, //BWC exit (corner)
                    0x00002dec, //BWC exit
                };
                for (u32 i = 0; i < ARRAYCOUNT(waterScrollUIDs); i++) {
                    TexScroll2_Setup_Dinomod* scroll = GET_MAPS_OBJECT(discoveryFalls, waterScrollUIDs[i]);
                    scroll->textureIndex = 36; //Duplicate of water texture, for different scroll speed within a Block that already has scrolling water 
                    scroll->options |= BlockTexScrollAdd_REUSE_Match_by_Texture | BlockTexScrollAdd_REUSE_Match_by_SpeedsA;
                }
            }

            //Add texscroll2s for the top of the Lower Falls, using the Middle Falls' scroll speed
            {
                TexScroll2_Setup_Dinomod texScrollData[] = {
                    { COORDS_SETUP(316, 296, 76) },
                    { COORDS_SETUP(-309, 296, 38) },
                };

                for (u32 i = 0; i < ARRAYCOUNT(texScrollData); i++) {
                    TexScroll2_Setup_Dinomod* scroll = &texScrollData[i];
                    scroll->base.objId = OBJ_texscroll2;
                    scroll->base.loadFlags = OBJSETUP_LOAD_MAIN;
                    scroll->base.fadeFlags = OBJSETUP_FADE_CAMERA;
                    scroll->base.loadDistance = FADE_DISTANCE(1000);
                    scroll->base.fadeDistance = 32;
                    scroll->textureIndex = 0;
                    scroll->blendTextureIndex = 3;
                    scroll->vSpeedA = -4;
                    scroll->gamebitActivate = NO_GAMEBIT;
                    scroll->options |= BlockTexScrollAdd_REUSE_Match_by_Texture | BlockTexScrollAdd_REUSE_Match_by_SpeedsA;
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), scroll, sizeof(TexScroll2_Setup_Dinomod)
                    );
                }
            }

            //Edit the rest of the water texscrolls to match by Texture and scroll speed, helping avoid desyncs
            {
                u32 waterScrollUIDs[] = {
                    //Middle Falls
                    0x00002df0, //Under toxic cave
                    0x00002df1, //Corner with Scarab in basket
                    0x00002df2, //Under mole cave entrance
                    0x00002df3, //Under turbine

                    //Upper Falls
                    0x00002df4, //Outside stalactite cave
                    0x00002df5, //Outside Shrine area exit climb
                    0x00002df6, //Rapids

                    //Outside Shrine
                    0x00032f60, //Near shrine
                    0x00032f61, //Near exit climb

                    //Caves
                    0x00031e53, //Stalactite cave
                    0x00031e52, //Demolition cave
                    0x00031b3f, //Whirlpool cave

                    //Tunnel to MMP
                    0x00002ded, //Dockpoint
                };
                for (u32 i = 0; i < ARRAYCOUNT(waterScrollUIDs); i++) {
                    TexScroll2_Setup_Dinomod* scroll = GET_MAPS_OBJECT(discoveryFalls, waterScrollUIDs[i]);
                    scroll->options |= BlockTexScrollAdd_REUSE_Match_by_Texture | BlockTexScrollAdd_REUSE_Match_by_SpeedsA;
                }
            }
        }

        //LODs
        {
            //Add LOD for the BWC's exit, when viewed from Middle Falls
            {
                LODAnimator_Setup lod = {
                    .base = {
                        .objId = OBJ_LODAnimator,
                        .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .mapObjGroup = DF_ObjGroup14_Middle_and_Upper_Falls,
                        .fadeDistance = 50
                    },
                    COORDS_SETUP(-71, 127, 1281),
                    .animatorID = 10,
                    .gridOffsetX = +1,
                    .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load | 
                               LODAnimator_OPTION_4_Hide_LOD_on_Unload
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &lod, sizeof(lod));
            }

            //Add LOD for the beginning of the tunnel to MMP, when viewed from near HighTop
            {
                LODAnimator_Setup lod = {
                    .base = {
                        .objId = OBJ_LODAnimator,
                        .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .mapObjGroup = DF_ObjGroup2_Lower_Falls,
                        .fadeDistance = 50
                    },
                    COORDS_SETUP(-319.015, 38, 965),
                    .animatorID = 10,
                    .gridOffsetX = -1,
                    .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load | 
                               LODAnimator_OPTION_4_Hide_LOD_on_Unload
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &lod, sizeof(lod));
            }

            //Add LOD for the water near the HighTop, when viewed from the tunnel to MMP
            {
                LODAnimator_Setup lod = {
                    .base = {
                        .objId = OBJ_LODAnimator,
                        .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .mapObjGroup = DF_ObjGroup2_Lower_Falls,
                        .fadeDistance = 50
                    },
                    COORDS_SETUP(-222.447, 52, 697),
                    .animatorID = 11,
                    .gridOffsetZ = +1,
                    .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load | 
                               LODAnimator_OPTION_4_Hide_LOD_on_Unload
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &lod, sizeof(lod));
            }


            //Add LOD for Moon Mountain Pass, when viewed from the tunnel to MMP
            {
                LODAnimator_Setup lod = {
                    .base = {
                        .objId = OBJ_LODAnimator,
                        .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .mapObjGroup = DF_ObjGroup_Tunnel_to_MMP,
                        .fadeDistance = 50
                    },
                    COORDS_SETUP(-1243, 40, 964),
                    .animatorID = 10,
                    .gridOffsetX = -1,
                    .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load | 
                               LODAnimator_OPTION_4_Hide_LOD_on_Unload
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &lod, sizeof(lod));
            }
        }
    }

    //Middle Falls
    {
        //Toxic Cave
        {
            //Add a StaticCamera setup to the entrance (based on Rare's mostly finished camera setup for the ladder down to the mole cave)
            {
                #define CAM_ID_TOXIC_CAVE_UPPER 105
                #define CAM_ID_TOXIC_CAVE_LOWER 106

                StaticCamera_Setup_Dinomod staticCams[] = {
                    { COORDS_SETUP(580, 470, -248), .cameraID = CAM_ID_TOXIC_CAVE_UPPER, .fov = 80, .flags = CamStatic_LOOK_AT },
                    { COORDS_SETUP(587, 389, -245), .cameraID = CAM_ID_TOXIC_CAVE_LOWER, .fov = 70, .speedFactor = 0x60, .flags = CamStatic_LOOK_AT },
                };

                for (u32 i = 0; i < ARRAYCOUNT(staticCams); i++) {
                    StaticCamera_Setup_Dinomod* cam = &staticCams[i];
                    cam->base.objId = OBJ_StaticCamera;
                    cam->base.loadFlags = OBJSETUP_LOAD_MAIN;
                    cam->base.fadeFlags = OBJSETUP_FADE_CAMERA;
                    cam->base.loadDistance = FADE_DISTANCE(320);
                    cam->base.fadeDistance = 50;
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), cam, sizeof(StaticCamera_Setup_Dinomod));
                }
            }

            //Edit existing TriggerPlane to activate the upper camera
            {
                //Top of climb
                {
                    Trigger_Setup* plane = GET_MAPS_OBJECT(discoveryFalls, 0x30aca);
                    plane->base.x = 530.745; //Push away from ladder slightly
                    EXIT_CAMERAACTION(1, CAM_ID_TOXIC_CAVE_UPPER, plane, 1); //Use upper StaticCamera
                    ENTER_CAMERAACTION(0, 1, plane, 2); //Use CamNormal
                }
            }

            //Add Trigger Objects activating the cameras
            {
                //Base of climb
                {
                    Trigger_Setup plane = {
                        .base = {
                            .objId = OBJ_TriggerPlane,
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = 50,
                            .fadeDistance = 50,
                        },
                        COORDS_SETUP(578, 355, -228.25),
                        .rotationY = TRIGGER_YAW(90),
                        .rotationX = DEGREES_TO_ANGLE8(270),
                        .sizeX = TRIGGER_SCALE(0.375),
                        .sizeY = 0x10,
                        .sizeZ = 0x10,
                        .conditionBitFlagIDs[0] = NO_GAMEBIT,
                        .bitFlagID = NO_GAMEBIT
                    };
                    EXIT_CAMERAACTION(1, CAM_ID_TOXIC_CAVE_UPPER, &plane, 0); //Use upper StaticCamera
                    ENTER_CAMERAACTION(1, CAM_ID_TOXIC_CAVE_LOWER, &plane, 1); //Use lower StaticCamera
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                }

                //Enclose the ladder chute in a TriggerCylinder
                {
                    Trigger_Setup cylinder = {
                        .base = {
                            .objId = OBJ_TriggerCylinder,
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = FADE_DISTANCE(320),
                            .fadeDistance = FADE_DISTANCE(320),
                        },
                        COORDS_SETUP(543, 418, -228),
                        .sizeX = 30,
                        .sizeY = 64 * 2,
                        .sizeZ = 0x10,
                        .conditionBitFlagIDs[0] = NO_GAMEBIT,
                        .bitFlagID = NO_GAMEBIT
                    };
                    ENTER_GAMEBIT(DINOMOD_BIT_96C_CamClimb_Closer, TRUE, &cylinder, 0); //Use closer CamClimb
                    EXIT_GAMEBIT(DINOMOD_BIT_96C_CamClimb_Closer, FALSE, &cylinder, 1); //Use regular CamClimb
                    EXIT_CAMERAACTION(0, 1, &cylinder, 2); //Use CamNormal
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &cylinder, sizeof(cylinder));
                }
            }
        }

        //Turbine Lever
        {
            //Fix an issue where the lever was hovering in midair slightly away from its housing
            ObjSetup* lever = GET_MAPS_OBJECT(discoveryFalls, 0x0000250e);
            lever->fadeDistance = FADE_DISTANCE(480); //Increase fade distance so it's not semi-transparent during Kyte's rope fastening sequence
            lever->x = -1082.4;
            lever->z = -247.5;

            //Restore the lever's pose on revisit, via objSeq preempt
            SeqObj_Setup* turbineSeq = GET_MAPS_OBJECT(discoveryFalls, 0x0000252a);
            turbineSeq->replayStartTime = 980;
            turbineSeq->replayActorMask = 1 << 3;
            turbineSeq->playbackOptions |= SEQOBJ_OPTIONS_HasReplayActorMask;

            //Play the turbine activation sequence automatically if Kyte takes too long trying to reach her TriggerPlane
            {
                CurveSetup* findCurve = GET_MAPS_OBJECT(discoveryFalls, 0x32f1d);
                findCurve->type22.usedBit = BIT_DF_Play_Seq_002F_Kyte_Activates_Turbine;

                FindKyteObject_Setup_Dinomod* kyteFind = GET_MAPS_OBJECT(discoveryFalls, 0x00032f1a);
                kyteFind->flags |= FindKyteObject_FLAG_2_Set_Gamebit_After_Timeout | FindKyteObject_FLAG_4_Start_Timeout_When_Kyte_is_Nearby;
                kyteFind->timerSeconds = 3;
            }
        }

        //Add HitAnimators for Kyte's turbine sequence (enabling temporary widescreen fixes)
        {
            HitAnimator_Setup hitAnims[] = {
                { COORDS_SETUP(-814,    581, -105) },
                { COORDS_SETUP(250.136, 482, -547.34) }
            };

            for (u32 i = 0; i < ARRAYCOUNT(hitAnims); i++) {
                HitAnimator_Setup* hitAnim = &hitAnims[i];
                hitAnim->base.objId = OBJ_HitAnimator;
                hitAnim->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                hitAnim->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                hitAnim->base.fadeFlags = OBJSETUP_FADE_CAMERA,
                hitAnim->base.mapObjGroup = DF_ObjGroup_Turbine_Sequence_HitAnimators;
                hitAnim->base.fadeDistance = 50;
                hitAnim->gamebitActivate = DINOMOD_BIT_96B_DF_Turbine_Sequence_Active;
                hitAnim->mode = HITANIMATOR_MODE_SHAPE_ON;
                hitAnim->blocksAnimatorID = 10;
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), hitAnim, sizeof(HitAnimator_Setup));
            }
        }

        //Add texscrolls to the waterfalls' foam
        {
            TexScroll_Setup texScrollData[] = {
                { COORDS_SETUP(-1007, 300, -196), .base.mapObjGroup = DF_ObjGroup14_Middle_and_Upper_Falls }, //Under turbine
                { COORDS_SETUP(-1660.168, 514, -427.757), .base.mapObjGroup = DF_ObjGroup14_Middle_and_Upper_Falls }, //Stalactite cave entrance
            };

            for (u32 i = 0; i < ARRAYCOUNT(texScrollData); i++) {
                TexScroll_Setup* scroll = &texScrollData[i];
                scroll->base.objId = OBJ_texscroll2;
                scroll->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                scroll->base.fadeFlags = OBJSETUP_FADE_CAMERA;
                scroll->base.fadeDistance = 32;
                scroll->textureIndex = 1;
                scroll->blendTextureIndex = 3;
                scroll->vSpeedA = 2;
                scroll->gamebitActivate = NO_GAMEBIT;
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), scroll, sizeof(TexScroll_Setup)
                );
            }
        }

        //Adjust DFcradle's Projectile Switches
        {
            u32 cradleSwitchUIDs[] = {
            0x000020ae,
            0x000020af,
            0x000020b0,
            0x000020b1
            };
            for (u32 i = 0; i < ARRAYCOUNT(cradleSwitchUIDs); i++) {
                ProjectileTarget_Setup* reverseSwitch = GET_MAPS_OBJECT(discoveryFalls, cradleSwitchUIDs[i]);
                reverseSwitch->resetDelay = 15;
                reverseSwitch->settings |= Switch_FLAG_Resets_After_Delay;

                //Align the first switch with the rope, since it's just off from being aligned with it
                if (i == 0) {
                    reverseSwitch->base.x = 238.274f;
                    reverseSwitch->base.y = 438.849f;
                    reverseSwitch->base.z = -557.684f;
                    reverseSwitch->yaw = DEGREES_TO_ANGLE8(319);
                }
            }
        }

        //Adjust DFcradle's rope texScroll2s 
        //(So they always share the same blockTexScroller and can't end up with separate desynced ones)
        {
            u32 ropeScrollUIDs[] = {
                0x0003254b,
                0x0003254f,
                0x00032562,
                0x00032563
            };
            for (u32 i = 0; i < ARRAYCOUNT(ropeScrollUIDs); i++) {
                TexScroll2_Setup_Dinomod* ropeScroll = GET_MAPS_OBJECT(discoveryFalls, ropeScrollUIDs[i]);
                ropeScroll->options |= BlockTexScrollAdd_REUSE_Match_by_Texture;
            }
        }

        //Add LOD for the distant mole caves entrance
        {
            LODAnimator_Setup lod = {
                .base = {
                    .objId = OBJ_LODAnimator,
                    .loadFlags = OBJSETUP_LOAD_CAMERA,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .loadDistance = FADE_DISTANCE(1350),
                    .fadeDistance = 50
                },
                COORDS_SETUP(-590, 509, -657),
                .animatorID = 10,
                .gridOffsetX = +1,
                .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load
            };
            reasset_map_objects_set(discoveryFalls, 
                reasset_auto_id(dinomodNs), &lod, sizeof(lod));
        }
    }

    //Middle Falls - Mole Caves
    {
        //Ladder leading back outdoors
        {
            //Add a second StaticCamera at the base of the climb, to stop the camera clipping through the wall on the way up
            {
                StaticCamera_Setup staticCam = {
                    .base = {
                        .objId = OBJ_StaticCamera,
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = FADE_DISTANCE(640),
                        .fadeDistance = 50
                    },
                    COORDS_SETUP(42.109, 369.964, -956.889), 
                    .cameraID = 103, 
                    .fov = 70, 
                    .flags = CamStatic_LOOK_AT
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &staticCam, sizeof(StaticCamera_Setup));
            }

            //Add a TriggerPlane to base of ladder climb, to activate the bottom StaticCamera
            {
                Trigger_Setup plane = {
                    .base = {
                        .objId = OBJ_TriggerPlane,
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = 50,
                        .fadeDistance = 50,
                    },
                    COORDS_SETUP(29.001, 318.932, -956.258),
                    .rotationY = TRIGGER_YAW(90),
                    .rotationX = DEGREES_TO_ANGLE8(270),
                    .sizeX = TRIGGER_SCALE(0.375),
                    .sizeY = 0x10,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = NO_GAMEBIT,
                    .bitFlagID = NO_GAMEBIT
                };
                EXIT_CAMERAACTION(1, 103, &plane, 0); //Use bottom StaticCamera
                ENTER_CAMERAACTION(0, 1, &plane, 1); //Use regular camera
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &plane, sizeof(plane));
            }

            //Edit the TriggerPlane just above it too
            {
                Trigger_Setup* plane = GET_MAPS_OBJECT(discoveryFalls, 0x4273f);
                plane->base.y = 352.388; //Raise slightly, so the bottom StaticCamera will have fully finished interpolating in by the time the player climbs up to here
                EMPTY_TRIGGER_COMMAND(plane, 1); //Don't switch back to regular camera just yet
            }
        }

        //Upper cave (with SharpClaw guarding a hatch)
        {
            //Add a TriggerCylinder around the top of the hatch's ladder, 
            //to bring the camera a little closer to the player during the climb
            //(avoids camera clipping through the ground at the opposite side of the hatch hole)
            {
                Trigger_Setup cylinder = {
                    .base = {
                        .objId = OBJ_TriggerCylinder,
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = FADE_DISTANCE(320),
                        .fadeDistance = FADE_DISTANCE(320),
                    },
                    COORDS_SETUP(988, 188.000, -960),
                    .sizeX = 24,
                    .sizeY = 29 * 2,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = BIT_DF_Played_Seq_002C_Mole_Cave_Hatch_Opens, //Hatch must be open
                    .bitFlagID = NO_GAMEBIT
                };
                ENTER_GAMEBIT(DINOMOD_BIT_96C_CamClimb_Closer, TRUE, &cylinder, 0); //Use closer CamClimb
                EXIT_GAMEBIT(DINOMOD_BIT_96C_CamClimb_Closer, FALSE, &cylinder, 1); //Use regular CamClimb
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &cylinder, sizeof(cylinder));
            }
        }

        //Lower cave (home to DFMole!)
        {
            //Tweak the crawl curves' positions so they're exactly at ground height (so the camera avoids clipping into the wall during the crawl)
            //And align them exactly along crawlspace (to reduce jumps in camera angle after settling into the crawl curve from the initial HITS line angle)
            {
                ObjSetupTweak crawlNodeUIDs[] = {
                    //First cave (the one the mole digs automatically)
                    { .uID = 0x00030bd3, VEC3F(1069.700, -14, -959.5) }, //Out (End)
                    { .uID = 0x00030bd2, VEC3F(1122.800, -14, -959.5) }, //Out (Start)
                    { .uID = 0x00030bd1, VEC3F(1135.585, -14, -959.5) }, //In (End)
                    { .uID = 0x00030bd0, VEC3F(1082.088, -14, -959.5) }, //In (Start)

                    //Second cave
                    { .uID = 0x00030bce, VEC3F(1012.670, -14, -878.809) }, //Out (End)
                    { .uID = 0x00030bcd, VEC3F(1029.050, -14, -834.200) }, //Out (Start)
                    { .uID = 0x00030bcc, VEC3F(1033.539, -14, -821.972) }, //In (End)
                    { .uID = 0x00030bcb, VEC3F(1014.892, -14, -872.755) }, //In (Start)

                    //Third cave (with the Shrine podium switch)
                    { .uID = 0x00030b78, VEC3F(924.295, -14, -914.891) }, //Out (End)
                    { .uID = 0x00030b77, VEC3F(876.073, -14, -879.056) }, //Out (Start)
                    { .uID = 0x00030b73, VEC3F(861.364, -14, -868.126) }, //In (End) 
                    { .uID = 0x00030b72, VEC3F(911.424, -14, -905.327) }  //In (Start)
                };

                for (u32 i = 0; i < ARRAYCOUNT(crawlNodeUIDs); i++) {
                    CurveSetup* curve = GET_MAPS_OBJECT(discoveryFalls, crawlNodeUIDs[i].uID);
                    curve->pos.x = crawlNodeUIDs[i].coords.x;
                    curve->pos.y = crawlNodeUIDs[i].coords.y;
                    curve->pos.z = crawlNodeUIDs[i].coords.z;
                }
            }
        }
    }

    //Upper Falls
    {
        //Add a TriggerCylinder enclosing the short ladder up to the top of the shrine exit climb 
        //So CamClimb doesn't pop out of bounds during the initial ladder-mounting camera ease
        {
            Trigger_Setup cylinder = {
                .base = {
                    .objId = OBJ_TriggerCylinder,
                    .loadFlags = OBJSETUP_LOAD_MAIN,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .loadDistance = FADE_DISTANCE(160),
                    .fadeDistance = FADE_DISTANCE(160),
                },
                COORDS_SETUP(-1665, 582, -886),
                .sizeX = 22,
                .sizeY = 28 * 2,
                .sizeZ = 0x10,
                .conditionBitFlagIDs[0] = NO_GAMEBIT,
                .bitFlagID = NO_GAMEBIT
            };
            ENTER_GAMEBIT(DINOMOD_BIT_96C_CamClimb_Closer, TRUE, &cylinder, 0); //Use closer CamClimb
            EXIT_GAMEBIT(DINOMOD_BIT_96C_CamClimb_Closer, FALSE, &cylinder, 1); //Use regular CamClimb
            ENTER_GAMEBIT(DINOMOD_BIT_96E_CamClimb_Skip_Ease, TRUE, &cylinder, 2); //Use no CamClimb ease
            EXIT_GAMEBIT(DINOMOD_BIT_96E_CamClimb_Skip_Ease, FALSE, &cylinder, 3); //Use regular CamClimb ease
            reasset_map_objects_set(discoveryFalls, 
                reasset_auto_id(dinomodNs), &cylinder, sizeof(cylinder));
        }

        //Stalactite Cave 
        {
            //Add camera TriggerPlanes to the narrow entrance (to avoid the camera getting stuck)
            {
                //Entrance tunnel start (under waterfall)
                {
                    Trigger_Setup plane = {
                        .base = {
                            .objId = OBJ_TriggerPlane,
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = 50,
                            .fadeDistance = 50,
                        },
                        COORDS_SETUP(-1898.763, 520.000, -341.005),
                        .rotationY = TRIGGER_YAW(70),
                        .rotationX = 0,
                        .sizeX = TRIGGER_SCALE(0.5),
                        .sizeY = 0x10,
                        .sizeZ = 0x10,
                        .conditionBitFlagIDs[0] = NO_GAMEBIT,
                        .bitFlagID = NO_GAMEBIT
                    };
                    ENTER_CAMERAACTION(0, 0x7E, &plane, 0); //Use CameraAction (closer camera with higher FOV)
                    EXIT_CAMERAACTION(0, 1, &plane, 1); //Use default camera
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &plane, sizeof(plane));

                    plane.rotationY = TRIGGER_YAW(110);
                    plane.base.x = -1898.763;
                    plane.base.z = -457.527;
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                }

                //Entrance tunnel end (inside cave)
                {
                    Trigger_Setup plane = {
                        .base = {
                            .objId = OBJ_TriggerPlane,
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = 50,
                            .fadeDistance = 50,
                        },
                        COORDS_SETUP(-2078.836, 612.000, -225.221),
                        .rotationY = TRIGGER_YAW(135.5),
                        .rotationX = 0,
                        .sizeX = TRIGGER_SCALE(0.344),
                        .sizeY = 0x10,
                        .sizeZ = 0x10,
                        .conditionBitFlagIDs[0] = NO_GAMEBIT,
                        .bitFlagID = NO_GAMEBIT
                    };
                    ENTER_CAMERAACTION(0, 1, &plane, 0); //Use default camera
                    EXIT_CAMERAACTION(0, 0x7E, &plane, 1); //Use CameraAction (closer camera with higher FOV)
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                }
            }

            //Fix midair save point
            {
                Trigger_Setup* plane = GET_MAPS_OBJECT(discoveryFalls, 0x00030daa);
                plane->base.y = 544.235f;
            }

            //Add LOD for the entrance, when viewed from Middle Falls or the very end of the rapids
            {
                LODAnimator_Setup lod = {
                    .base = {
                        .objId = OBJ_LODAnimator,
                        .loadFlags = OBJSETUP_LOAD_CAMERA,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = FADE_DISTANCE(640),
                        .fadeDistance = 50
                    },
                    COORDS_SETUP(-1733, 560, -401),
                    .animatorID = 10,
                    .gridOffsetX = -1,
                    .options = LODAnimator_OPTION_1_Show_LOD_on_Unload
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &lod, sizeof(lod));
            }
        }

        //Demolition Caves
        {
            //Don't load the cutscene SharpClaw's DFbarrel when revisiting after the cutscene
            //(Since this barrel unloads when you enter the whirlpool cave, unlike the DFbarrelcreator's ones)
            {
                DFBarrel_Setup_Dinomod* seqBarrel = GET_MAPS_OBJECT(discoveryFalls, 0x00002115);
                
                //Remove from objGroup, since it can unload out of Krystal's hands if you carry it into the whirlpool cave
                seqBarrel->base.loadFlags = OBJSETUP_LOAD_MAIN; 
                seqBarrel->base.loadDistance = FADE_DISTANCE(640); //Far enough to stay loaded when it drifts to the distant side of the whirlpool

                //Don't appear on revisit
                seqBarrel->gamebitDisable = BIT_DF_Played_Seq_002E_Demolition_Cave_SharpClaw_Antics;
            }

            //Fix floating crate in one of the demolition cul-de-sacs
            {
                ObjSetup* bigCrate = GET_MAPS_OBJECT(discoveryFalls, 0x42e64);
                bigCrate->y = 435;
            }

            //Don't load `DF_ObjGroup11_Shrine_Door` on the way into the Whirlpool Cave (no need, due to LOD)
            //Unload command can stay though, because the Shrine Switch cutscene activates the door objGroup
            {
                Trigger_Setup* plane = GET_MAPS_OBJECT(discoveryFalls, 0x0004234d);
                EMPTY_TRIGGER_COMMAND(plane, 4); //Only remove load command, not unload
            }
        }
        
        //Whirlpool Cave
        {
            //Add HitAnimator for the water flowing below the whirlpool
            {
                HitAnimator_Setup hitAnimator = {
                    .base = {
                        .objId = OBJ_HitAnimator,
                        .actExclusions1 = 0,
                        .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .mapObjGroup = DF_ObjGroup9_Whirlpool_Cave_HitAnimator,
                        .fadeDistance = 32,
                    },
                    COORDS_SETUP(-2362, 407, -1511),
                    .mode = HITANIMATOR_MODE_SHAPE_ON,
                    .gamebitActivate = BIT_DF_Whirlpool_Cave_Wall_Demolition_Finished,
                    .blocksAnimatorID = 7
                };

                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &hitAnimator, sizeof(hitAnimator));
            }

            //Move last destructible wall's HitAnimator and DFdebris3 into Whirlpool Cave objGroup, 
            //to avoid unloading before the explosion finishes playing out (the unload TriggerPlane for their
            //default objGroup is positioned just beyond the wall, so they could vanish at soon as you stepped through)
            {
                u32 wallExplodeUIDs[] = {
                    0x00002c02, //HitAnimator
                    0x00002c0a  //DFdebris3
                };
                for (u32 i = 0; i < ARRAYCOUNT(wallExplodeUIDs); i++) {
                    ObjSetup* explodeWallSetup = GET_MAPS_OBJECT(discoveryFalls, wallExplodeUIDs[i]);
                    explodeWallSetup->mapObjGroup = DF_ObjGroup9_Whirlpool_Cave_HitAnimator;
                }
            }

            //Add DFdebris3 to the whirlpool wall, so it doesn't just instantly vanish
            {
                CFExplodeWall_CustomSetup dfDebris = {
                    .base = {
                        .objId = OBJ_DFdebris3,
                        .actExclusions1 = 0,
                        .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .mapObjGroup = DF_ObjGroup9_Whirlpool_Cave_HitAnimator,
                        .fadeDistance = 32,
                    },
                    COORDS_SETUP(-1988.434, 385, -1639.172),
                    .pieceCount = 4,
                    .yaw = DEGREES_TO_ANGLE16(4),
                    .displacementOrigin = VEC3F(20, -7, -15),
                    .explosionPower = 800,
                    .floorOffset = 0,
                    .acceleration = -1,
                    .lifetimeMax = 200,
                    .gamebitFinished = NO_GAMEBIT,
                    .gamebitExplode = BIT_DF_Whirlpool_Cave_Wall_Demolished,
                    .options = CFExplodeWall_CUSTOMOPTION_Use_Default_Explosion_Sound | 
                               CFExplodeWall_CUSTOMOPTION_Camera_Shake | 
                               CFExplodeWall_CUSTOMOPTION_No_Falloff_On_Piece_Sounds
                };

                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &dfDebris, sizeof(dfDebris));
            }

            //Add VisAnimator showing the whirlpool cave's inner water 
            {
                VisAnimator_Setup visAnimator = {
                    .base = {
                        .objId = OBJ_VisAnimator,
                        .actExclusions1 = 0,
                        .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .mapObjGroup = DF_ObjGroup8_Whirlpool_Cave,
                        .fadeDistance = 30,
                    },
                    COORDS_SETUP(-2014.160, 570, -1639.186),
                    .animatorID1 = 4,
                    .gamebitID = BIT_ALWAYS_0,
                    .initialVisibility = TRUE
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &visAnimator, sizeof(visAnimator));
            }

            //Add a TriggerPlane to manage objGroups, just in case the player clips out through the "window" of the cave
            {
                Trigger_Setup plane = {
                    .base = {
                        .objId = OBJ_TriggerPlane,
                        .loadFlags = OBJSETUP_LOAD_MAIN,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = 50,
                        .fadeDistance = 50,
                    },
                    COORDS_SETUP(-1927.434, 440, -1673.172),
                    .rotationY = TRIGGER_YAW(90),
                    .rotationX = 0,
                    .sizeX = TRIGGER_SCALE(0.85),
                    .sizeY = 0x10,
                    .sizeZ = 0x10,
                    .conditionBitFlagIDs[0] = NO_GAMEBIT,
                    .bitFlagID = NO_GAMEBIT
                };
                DIRECTIONAL_OBJGROUP_TOGGLE(DF_ObjGroup8_Whirlpool_Cave, &plane, 0, 1);
                DIRECTIONAL_OBJGROUP_TOGGLE(DF_ObjGroup9_Whirlpool_Cave_HitAnimator, &plane, 2, 3);
                DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(DF_ObjGroup3_Shrine_Exterior, &plane, 4, 5);
                DIRECTIONAL_OBJGROUP_TOGGLE_REVERSE(DF_ObjGroup11_Shrine_Door, &plane, 6, 7);
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &plane, sizeof(plane));
            }
        }

        //Shrine Waterfall Rapids
        {
            //Block texture scrollers
            {
                //Add TexScroll2 for the top of the waterfall
                //(the faces just inside the rapids' Block didn't have a local TexScroll2 of their own)
                {
                    TexScroll_Setup scroll = {
                        .base = {
                            .objId = OBJ_texscroll2,
                            .loadFlags = OBJSETUP_LOAD_CAMERA,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = FADE_DISTANCE(640 * 2),
                            .fadeDistance = FADE_DISTANCE(640)
                        },
                        COORDS_SETUP(-984.608, 538.485, -1084.027),
                        .textureIndex = 0x17,
                        .blendTextureIndex = -1,
                        .vSpeedA = -10
                    };
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &scroll, sizeof(scroll));
                }

                //Adjust the rapids waterfall's TexScroll2 so it loads from further away
                {
                    TexScroll_Setup* rapids = GET_MAPS_OBJECT(discoveryFalls, 0x0031e55);
                    rapids->base.loadFlags = OBJSETUP_LOAD_CAMERA;
                    rapids->base.loadDistance = FADE_DISTANCE(640 * 2);
                    rapids->blendTextureIndex = -1; //Clear reference to old water texture (from earlier art pass maybe?)
                }

                //Adjust the rapids waterfall's TexScroll2 so it loads from further away
                //(needs to be seen from as far as the Whirlpool Cave's "window")
                {
                    TexScroll_Setup* rapidsWaterfall = GET_MAPS_OBJECT(discoveryFalls, 0x00031e50);
                    rapidsWaterfall->base.loadFlags = OBJSETUP_LOAD_CAMERA;
                    rapidsWaterfall->base.loadDistance = FADE_DISTANCE(640 * 2);
                    rapidsWaterfall->blendTextureIndex = -1; //Clear reference to old water texture (from earlier art pass maybe?)
                }
            }

            //Add LOD for the distant shrine area
            {
                LODAnimator_Setup lod = {
                    .base = {
                        .objId = OBJ_LODAnimator,
                        .loadFlags = OBJSETUP_LOAD_CAMERA,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = FADE_DISTANCE(960),
                        .fadeDistance = 50
                    },
                    COORDS_SETUP(-1278, 562, -921),
                    .animatorID = 10,
                    .gridOffsetZ = -1,
                    .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &lod, sizeof(lod));
            }

            //Don't load/unload `DF_ObjGroup9_Whirlpool_Cave_HitAnimator` when passing over the top of the waterfall (no need)
            {
                Trigger_Setup* plane = GET_MAPS_OBJECT(discoveryFalls, 0x00030aa7);
                EMPTY_TRIGGER_COMMAND(plane, 2); 
                EMPTY_TRIGGER_COMMAND(plane, 3);
            }
        }

        //Tweak Kyte's out-of-bounds curves (it seems like Rare had yet to move them after updating the shape of the river bend)
        //Still a bit janky-looking because of the curve tangents, but at least she doesn't fly clean through the wall!
        //TODO: polish the curve tangents once they're better understood
        {
            ObjSetupTweak kyteCurvesOOB[] = {
                { .uID = 0x00032e7c, VEC3F(-985.725, 554.922, -1144.031) },
                { .uID = 0x00032e82, VEC3F(-978.070, 551.190, -1271.742) },
                { .uID = 0x00032e83, VEC3F(-922.070, 551.190, -1215.742) },
                { .uID = 0x00032e84, VEC3F(-866.070, 551.190, -1271.742) },
                { .uID = 0x00032e85, VEC3F(-922.070, 551.190, -1327.742) },
                { .uID = 0x00032e7d, VEC3F(-1043.291, 580.922, -1115.812) },
            };

            for (u32 i = 0; i < ARRAYCOUNT(kyteCurvesOOB); i++) {
                CurveSetup* curve = GET_MAPS_OBJECT(discoveryFalls, kyteCurvesOOB[i].uID);
                curve->pos.x = kyteCurvesOOB[i].coords.x;
                curve->pos.y = kyteCurvesOOB[i].coords.y;
                curve->pos.z = kyteCurvesOOB[i].coords.z;
            }
        }
    }

    //Shrine Area
    {
        //Move Whirlpool Cave waterfall's texscroll into the Shrine exterior objGroup
        {
            TexScroll_Setup* texScroll = GET_MAPS_OBJECT(discoveryFalls, 0x00031f07);
            texScroll->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
            texScroll->base.mapObjGroup = DF_ObjGroup3_Shrine_Exterior;
        }
        
        //Delete Rare's secondary Whirlpool Cave waterfall texscroll, 
        //since there's already one targetting this textureID in this block
        {
            reasset_map_objects_delete(discoveryFalls, reasset_base_id(0x00031e4f));
        }

        //Add HitAnimator for the reverse side of the Whirlpool Cave's destructible wall
        {
            HitAnimator_Setup hitAnimator = {
                .base = {
                    .objId = OBJ_HitAnimator,
                    .actExclusions1 = 0,
                    .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .mapObjGroup = DF_ObjGroup3_Shrine_Exterior,
                    .fadeDistance = 32,
                },
                COORDS_SETUP(-1772.884, 398.895, -1682.142),
                .mode = HITANIMATOR_MODE_SHAPE_OFF,
                .gamebitActivate = BIT_DF_Whirlpool_Cave_Wall_Demolition_Finished,
                .blocksAnimatorID = 3
            };

            reasset_map_objects_set(discoveryFalls, 
                reasset_auto_id(dinomodNs), &hitAnimator, sizeof(hitAnimator));
        }

        //Replace the Whirlpool Cave waterfall's HitAnimator with a VisAnimator
        //(fixes a bug where it used to become solid terrain!)
        {
            VisAnimator_Setup* visAnimator = GET_MAPS_OBJECT(discoveryFalls, 0x00032f62);
            visAnimator->base.objId = OBJ_VisAnimator;
            bzero(((u8*)visAnimator) + sizeof(ObjSetup), sizeof(VisAnimator_Setup) - sizeof(ObjSetup));
            visAnimator->animatorID1 = 1;
            visAnimator->gamebitID = BIT_DF_Whirlpool_Cave_Wall_Demolition_Finished;
            visAnimator->initialVisibility = FALSE;
        }

        //View into Whirlpool Cave
        {
            //Add VisAnimator hiding the whirlpool cave's light beams
            {
                VisAnimator_Setup visAnimator = {
                    .base = {
                        .objId = OBJ_VisAnimator,
                        .actExclusions1 = 0,
                        .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .mapObjGroup = DF_ObjGroup3_Shrine_Exterior,
                        .fadeDistance = 30,
                    },
                    COORDS_SETUP(-2014.160, 500, -1639.186),
                    .animatorID1 = 6,
                    .gamebitID = BIT_DF_Whirlpool_Cave_Wall_Demolition_Finished,
                    .initialVisibility = TRUE
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &visAnimator, sizeof(visAnimator));
            }

            //Add VisAnimator hiding the whirlpool cave's inner water 
            //(since it can flicker vertically when the whirlpool objGroup and its XYZAnimator are unloaded)
            {
                VisAnimator_Setup visAnimator = {
                    .base = {
                        .objId = OBJ_VisAnimator,
                        .actExclusions1 = 0,
                        .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .mapObjGroup = DF_ObjGroup3_Shrine_Exterior,
                        .fadeDistance = 30,
                    },
                    COORDS_SETUP(-2014.160, 540, -1639.186),
                    .animatorID1 = 4,
                    .gamebitID = BIT_ALWAYS_1,
                    .initialVisibility = TRUE
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &visAnimator, sizeof(visAnimator));
            }
        }

        //LODs
        {
            //Add LOD for the climb back up from the shrine (viewed from Whirlpool Cave "window")
            {
                LODAnimator_Setup lod = {
                    .base = {
                        .objId = OBJ_LODAnimator,
                        .loadFlags = OBJSETUP_LOAD_CAMERA,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = FADE_DISTANCE(640),
                        .fadeDistance = 50
                    },
                    COORDS_SETUP(-1772.884, 431.895, -1682.142),
                    .animatorID = 10,
                    .gridOffsetZ = +1,
                    .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &lod, sizeof(lod));
            }

            //Add LOD for the rapids (viewed from far side of shrine exterior area, or from whirlpool cave)
            {
                LODAnimator_Setup lod = {
                    .base = {
                        .objId = OBJ_LODAnimator,
                        .loadFlags = OBJSETUP_LOAD_CAMERA,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = FADE_DISTANCE(1280),
                        .fadeDistance = 50
                    },
                    COORDS_SETUP(-1279, 431.895, -1682.142),
                    .animatorID = 10,
                    .gridOffsetZ = +1,
                    .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &lod, sizeof(lod));
            }

            //Add LOD for the shrine interior (viewed from whirlpool cave, or just barely from exit climb block)
            {
                LODAnimator_Setup lod = {
                    .base = {
                        .objId = OBJ_LODAnimator,
                        .loadFlags = OBJSETUP_LOAD_CAMERA,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = FADE_DISTANCE(1280),
                        .fadeDistance = 50
                    },
                    COORDS_SETUP(-1279, 401.895, -1682.142),
                    .animatorID = 11,
                    .gridOffsetX = +1,
                    .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &lod, sizeof(lod));
            }

            //Add LOD for the shrine door (viewed from whirlpool cave)
            {
                LODAnimator_Setup lod = {
                    .base = {
                        .objId = OBJ_LODAnimator,
                        .loadFlags = OBJSETUP_LOAD_CAMERA,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = FADE_DISTANCE(1280),
                        .fadeDistance = 50
                    },
                    COORDS_SETUP(-1279, 370.895, -1682.142),
                    .animatorID = 12,
                    .gridOffsetX = +1,
                    .gamebitDeactivate = BIT_DF_Shrine_Door_Opens, //Disappear when the door's open
                    .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &lod, sizeof(lod));
            }

            //Add LOD for the whirlpool cave interior
            {
                LODAnimator_Setup lod = {
                    .base = {
                        .objId = OBJ_LODAnimator,
                        .loadFlags = OBJSETUP_LOAD_CAMERA,
                        .fadeFlags = OBJSETUP_FADE_CAMERA,
                        .loadDistance = FADE_DISTANCE(1280),
                        .fadeDistance = 50
                    },
                    COORDS_SETUP(-1281, 370.895, -1682.142),
                    .animatorID = 11,
                    .gridOffsetX = -1,
                    .gamebitActivate = BIT_DF_Whirlpool_Cave_Wall_Demolition_Finished,
                    .options = LODAnimator_OPTION_2_Update_Shapes_on_Local_Block_Load
                };
                reasset_map_objects_set(discoveryFalls, 
                    reasset_auto_id(dinomodNs), &lod, sizeof(lod));
            }
        }

        //Adjust shrine door pieces, centring them exactly
        //(Also prevents bug where the other door pieces were at random nearby positions/angles for a single frame -
        // they used to pop into place as the SeqDoor objSeq kicked in! Now they're in the correct position from the start)
        {
            u32 shrineDoorUIDs[] = {
                0x1F84,
                0x31A3B,
                0x31A48,
                0x31A49
            };
            for (u32 i = 0; i < ARRAYCOUNT(shrineDoorUIDs); i++) {
                SeqDoor_Setup* doorPiece = GET_MAPS_OBJECT(discoveryFalls, shrineDoorUIDs[i]);
                doorPiece->base.x = -840.968;
                doorPiece->base.y = 273.301;
                doorPiece->base.z = -1719.032;
                doorPiece->yaw = DEGREES_TO_ANGLE8(315);

                //Store gamebit on child pieces too, so they can unload if the door's open on setup
                doorPiece->gamebitOpenA = BIT_DF_Shrine_Door_Opens;
                doorPiece->gamebitRestoreState = BIT_DF_Shrine_Door_Opened;                
            }
        }

        //Fix midair save point at shrine entrance
        {
            Trigger_Setup* plane = GET_MAPS_OBJECT(discoveryFalls, 0x000022c9);
            plane->base.y = 218;
            plane->sizeX = TRIGGER_SCALE(0.916); //Scale up so it still fully covers the entrance after moving it down
            
            //Add a condition too, since this TriggerPlane is exactly at the door and I'm worried it could be activated 
            //before actually opening the door under some circumstances, causing Kyte to fly through it!
            plane->conditionBitFlagIDs[0] = BIT_DF_Shrine_Door_Opens; 
        }

        //Don't let Kyte fly through the Shrine door until it's actually open
        {
            u32 kyteDoorwayUIDs[] = {
                0x00042dfe,
                0x00042dff
            };
            for (u32 i = 0; i < ARRAYCOUNT(kyteDoorwayUIDs); i++) {
                CurveSetup* flyCurve = GET_MAPS_OBJECT(discoveryFalls, kyteDoorwayUIDs[i]);
                flyCurve->type22.activeBit = BIT_DF_Shrine_Door_Opens;
            }
        }

        //Play Discovery Falls' music when leaving the shrine 
        //(so you don't trek back in silence after the Test!)
        {
            //Add a new TriggerPlane instead of reusing the post-shrine cutscene activation one,
            //since the player might leave the shrine before collecting the spirit
            Trigger_Setup plane = {
                .base = {
                    .objId = OBJ_TriggerPlane,
                    .loadFlags = OBJSETUP_LOAD_MAIN,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .loadDistance = 50,
                    .fadeDistance = 50,
                },
                COORDS_SETUP(-690, 218, -1766.848),
                .rotationY = TRIGGER_YAW(90),
                .rotationX = 0,
                .sizeX = TRIGGER_SCALE(0.5625),
                .sizeY = 0x10,
                .sizeZ = 0x10,
                .conditionBitFlagIDs[0] = NO_GAMEBIT,
                .bitFlagID = NO_GAMEBIT
            };
            ENTER_PLAY_MUSIC(0xD, &plane, 0);

            reasset_map_objects_set(discoveryFalls, 
                reasset_auto_id(dinomodNs), &plane, sizeof(plane));
        }

        //Exit Climb
        {
            //Add StaticCameras
            {
                StaticCamera_Setup staticCams[] = {
                    { COORDS_SETUP(-1679.350, 679.964, -1156.490), .cameraID = 101, .fov = 80, .flags = CamStatic_LOOK_AT },
                    { COORDS_SETUP(-1679.350, 365.964, -1156.490), .cameraID = 102, .fov = 80, .flags = CamStatic_LOOK_AT },
                };

                for (u32 i = 0; i < ARRAYCOUNT(staticCams); i++) {
                    StaticCamera_Setup* cam = &staticCams[i];
                    cam->base.objId = OBJ_StaticCamera;
                    cam->base.loadFlags = OBJSETUP_LOAD_MAIN;
                    cam->base.fadeFlags = OBJSETUP_FADE_CAMERA;
                    cam->base.loadDistance = 0xFF;
                    cam->base.fadeDistance = 50;
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), cam, sizeof(StaticCamera_Setup));
                }
            }

            //Add TriggerPlanes activating the cameras
            {
                //Top of climb
                {
                    Trigger_Setup plane = {
                        .base = {
                            .objId = OBJ_TriggerPlane,
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = 50,
                            .fadeDistance = 50,
                        },
                        COORDS_SETUP(-1709.196, 611, -1045.470),
                        .rotationY = TRIGGER_YAW(11.25),
                        .rotationX = 0,
                        .sizeX = TRIGGER_SCALE(0.795),
                        .sizeY = 0x10,
                        .sizeZ = 0x10,
                        .conditionBitFlagIDs[0] = NO_GAMEBIT,
                        .bitFlagID = NO_GAMEBIT
                    };
                    ENTER_CAMERAACTION(1, 101, &plane, 0); //Use CameraStatic 101
                    EXIT_CAMERAACTION(0, 1, &plane, 1); //Use CameraNormal
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                }

                //Middle of climb
                {
                    Trigger_Setup plane = {
                        .base = {
                            .objId = OBJ_TriggerPlane,
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = 50,
                            .fadeDistance = 50,
                        },
                        COORDS_SETUP(-1688.045, 415.933, -1125.836),
                        .rotationY = TRIGGER_YAW(90),
                        .rotationX = DEGREES_TO_ANGLE8(267),
                        .sizeX = TRIGGER_SCALE(0.56),
                        .sizeY = 0x10,
                        .sizeZ = 0x10,
                        .conditionBitFlagIDs[0] = NO_GAMEBIT,
                        .bitFlagID = NO_GAMEBIT
                    };
                    ENTER_CAMERAACTION(1, 102, &plane, 0); //Use CameraStatic 102
                    EXIT_CAMERAACTION(1, 101, &plane, 1); //Use CameraStatic 101
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                }

                //Base of climb
                {
                    Trigger_Setup plane = {
                        .base = {
                            .objId = OBJ_TriggerPlane,
                            .loadFlags = OBJSETUP_LOAD_MAIN,
                            .fadeFlags = OBJSETUP_FADE_CAMERA,
                            .loadDistance = 50,
                            .fadeDistance = 50,
                        },
                        COORDS_SETUP(-1693.514, 284, -1129.321),
                        .rotationY = TRIGGER_YAW(180),
                        .rotationX = DEGREES_TO_ANGLE8(22),
                        .sizeX = TRIGGER_SCALE(0.85),
                        .sizeY = 0x10,
                        .sizeZ = 0x10,
                        .conditionBitFlagIDs[0] = NO_GAMEBIT,
                        .bitFlagID = NO_GAMEBIT
                    };
                    ENTER_CAMERAACTION(1, 102, &plane, 0); //Use CameraStatic 102
                    EXIT_CAMERAACTION(0, 1, &plane, 1); //Use CameraNormal
                    reasset_map_objects_set(discoveryFalls, 
                        reasset_auto_id(dinomodNs), &plane, sizeof(plane));
                }
            }

            //Don't load/unload `DF_ObjGroup9_Whirlpool_Cave_HitAnimator` halfway through the climb (no need)
            {
                Trigger_Setup* plane = GET_MAPS_OBJECT(discoveryFalls, 0x00030ee9);
                EMPTY_TRIGGER_COMMAND(plane, 2); 
                EMPTY_TRIGGER_COMMAND(plane, 3);
            }
        }
    }

    //DF_Lanterns 
    {
        //Align more exactly with DFdockpoints and torches
        {
            ObjSetupTweak lanternUIDs[] = {
                //Dockpoints
                { .uID = 0x00040b8b, VEC3F(105, 60, 1120),   .objGroup = OBJGROUP_TWEAK(DF_ObjGroup2_Lower_Falls),             .fadeDistance = 720 }, //First dockpoint in Lower Falls
                { .uID = 0x00040b8e, VEC3F(-448, 59, 401),   .objGroup = OBJGROUP_TWEAK(DF_ObjGroup2_Lower_Falls),             .fadeDistance = 720 }, //Lower Falls, near where you meet the HighTop
                { .uID = 0x00040b81, VEC3F(235, 361, -248),  .objGroup = OBJGROUP_TWEAK(DF_ObjGroup7),  .fadeDistance = 720 }, //Middle Falls, below toxic cave entrance
                { .uID = 0x00040b8f, VEC3F(-339, 363, -86),  .objGroup = OBJGROUP_TWEAK(DF_ObjGroup7),  .fadeDistance = 720 }, //Middle Falls, just after climbing up near foodbag cave
                { .uID = 0x00040b90, VEC3F(-652, 361, -316), .objGroup = OBJGROUP_TWEAK(DF_ObjGroup14_Middle_and_Upper_Falls),  .fadeDistance = 720 }, //Middle Falls, below turbine
                { .uID = 0x00040b91, VEC3F(-1575, 582, -105), .objGroup = OBJGROUP_TWEAK(DF_ObjGroup14_Middle_and_Upper_Falls), .fadeDistance = 720 },  //Upper Falls, near turbine
                { .uID = 0x00040b92, VEC3F(-1374, 582, -723), .objGroup = OBJGROUP_TWEAK(DF_ObjGroup14_Middle_and_Upper_Falls), .fadeDistance = 720 },  //Upper Falls, near rapids
                { .uID = 0x00040b94, VEC3F(-1189, 223, -1801), .objGroup = OBJGROUP_TWEAK(DF_ObjGroup3_Shrine_Exterior), .fadeDistance = 720 }, //Outside Shrine
                { .uID = 0x00040b93, VEC3F(-1483, 223, -1413), .objGroup = OBJGROUP_TWEAK(DF_ObjGroup3_Shrine_Exterior), .fadeDistance = 720 }, //Below Shrine area exit climb
                { .uID = 0x00040b88, VEC3F(-1045, 71, 826), .fadeDistance = 320 },    //Tunnel to MMP
                { .uID = 0x00040b8c, VEC3F(288, 60, 1693), .objGroup = OBJGROUP_TWEAK(DF_ObjGroup2_Lower_Falls), .fadeDistance = 320 },    //Near BWC exit
                
                //Torches
                { .uID = 0x00040b87, VEC3F(-818.746, 328.696, 87.383) },     //Foodbag caves (top)
                { .uID = 0x00040b86, VEC3F(-1259.118, 252.694, 229.900) },   //Foodbag caves (halfway down)
                { .uID = 0x00040b84, VEC3F(-1068.437, 176.716, 570.38) },    //Foodbag caves (near bottom)
                { .uID = 0x00040b98, VEC3F(987.016, 226.986, -855.341) },    //Mole caves (upper)
                { .uID = 0x00040b97, VEC3F(986.966, 225.046, -1062.795) },   //Mole caves (upper)
                { .uID = 0x00040b99, VEC3F(718.528, 252.600, -747.098) },    //Mole caves (SharpClaw hideaway)
                { .uID = 0x00040b9c, VEC3F(1067.628, 33.321, -708.101) },    //Mole caves (middle dig spot)
                { .uID = 0x00040b9d, VEC3F(1252.055, 33.299, -957.935) },    //Mole caves (first dig spot)
                { .uID = 0x00040ba2, VEC3F(1062.591, 22.345, -1014.798) },   //Mole caves (outside first dig spot)
                { .uID = 0x00040ba0, VEC3F(894.912, 22.568, -959.711) },     //Mole caves (behind ladder)
                { .uID = 0x00040b9b, VEC3F(772.841, 33.429, -805.894) },     //Mole caves (above Shrine switch)
                { .uID = 0x00040b9f, VEC3F(959.257, 22.402, -871.474) },     //Mole caves (between middle and Shrine switch dig spots)
                { .uID = 0x00042afa, VEC3F(-2073.483, 673.366, -97.014) },   //Stalactite cave
                { .uID = 0x00042afc, VEC3F(-2525.322, 675.686, -337.255) },  //Stalactite cave
                { .uID = 0x00042afd, VEC3F(-2186.947, 765.956, -365.047) },  //Stalactite cave
                { .uID = 0x00042aff, VEC3F(-2005.020, 533.803, -980.717) },  //Demolition caves
                { .uID = 0x00042b00, VEC3F(-2120.164, 548.387, -1205.157) }, //Demolition caves
                { .uID = 0x00042b01, VEC3F(-2231.783, 609.781, -1058.930) }, //Demolition caves
                { .uID = 0x00042b02, VEC3F(-2320.693, 604.596, -760.758) },  //Demolition caves
                { .uID = 0x00040b69, VEC3F(746.927, 335.763, -377.932) },    //Toxic cave
                { .uID = 0x00040b6b, VEC3F(1217.160, 200.317, -427.455) },   //Toxic cave
                { .uID = 0x00040b6d, VEC3F(758.211, 314.767, -118.277) },    //Toxic cave
                { .uID = 0x00040b6a, VEC3F(963.978, 268.028, -572.901) },    //Toxic cave
                { .uID = 0x00040b89, VEC3F(-843.840, 57.359, 1067.767), .objGroup = OBJGROUP_TWEAK(DF_ObjGroup_Tunnel_to_MMP), .fadeDistance = 320 }, //Tunnel to MMP
                { .uID = 0x00040b8a, .objGroup = OBJGROUP_TWEAK(DF_ObjGroup_Tunnel_to_MMP), .fadeDistance = 320 }, //Tunnel to MMP
            };

            //(Switched off the distance boost, since I worry it's just distracting, 
            //plus the occlusion is a little bit unreliable!)
// #ifndef DINOMOD_ROM_PATCH
//             #define INCREASE_LANTERN_DISTANCE 
// #endif

            for (u32 i = 0; i < ARRAYCOUNT(lanternUIDs); i++) {
                DF_Lantern_Setup* lantern = GET_MAPS_OBJECT(discoveryFalls, lanternUIDs[i].uID);
                if (lanternUIDs[i].coords.x || lanternUIDs[i].coords.y || lanternUIDs[i].coords.z) {
                    lantern->base.x = lanternUIDs[i].coords.x;
                    lantern->base.y = lanternUIDs[i].coords.y;
                    lantern->base.z = lanternUIDs[i].coords.z;
                }

                //Increase the draw distance of some lanterns (mostly on dockpoints)
                /* 
                    NOTE: recomp only for now, because the lantern occlusion checks are expensive!
                    Staggering the occlusion checks (like the WCTrexStatue sparkle patches) may make it okay for N64,
                    or taking an approach like switching off the "draw over everything" partFX flag and just nudging
                    the partFX's draw origin slightly towards the current camera position (so it gets occluded 
                    automatically but still draws "over" the base dockpoint/torch.)
                */
#ifdef INCREASE_LANTERN_DISTANCE
                if (lanternUIDs[i].objGroup) {
                    lantern->base.loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP;
                    lantern->base.mapObjGroup = lanternUIDs[i].objGroup & 0xFF;
                }

                if (lanternUIDs[i].fadeDistance) {
                    lantern->flags |= DF_Lantern_FLAG_20_Use_Fade_Distance;
                    if (lanternUIDs[i].fadeDistance > 0xFF) {
                        lantern->flags |= DF_Lantern_FLAG_40_Quadruple_Fade_Distance;
                        lantern->base.fadeDistance = lanternUIDs[i].fadeDistance / 4;
                    } else {
                        lantern->base.fadeDistance = lanternUIDs[i].fadeDistance;
                    }
                }
#endif
            }
        }

        //Centre sprite
        {
            ReAssetID tex0_0294_centred_ID = reasset_base_id(294);
            reasset_textures_set(TEX_BANK_0, tex0_0294_centred_ID, 1, tex0_0294_centred, tex0_0294_centred_end - tex0_0294_centred);
        }
    }
}

static void discovery_falls_hit_edits(void) {
    ReAssetID df = reasset_base_id(MAP_DISCOVERY_FALLS);
    ReAssetID dfTrkblk = reasset_base_id(11);
    const int dfTrkblkBase = 319;

    //Approach (from SwapStone Circle)
    {
        //Adjust angle of HITS, so the crawl back to SwapStone Circle doesn't initially point the wrong way
        {
            TrackLine* crawlLine = reasset_hits_get(dfTrkblk, reasset_base_id(336 - dfTrkblkBase), reasset_base_id(16));
            crawlLine->Ax = 640; 
            crawlLine->Ay = 167; 
            crawlLine->Az = 123;
            
            crawlLine->Bx = 629; 
            crawlLine->By = 167; 
            crawlLine->Bz = 82;
        }

        //Secluded Waterfall Ascent
        {
            TrackLine block0340[] = {
                { HITS_A(205, 79, 67),   HITS_B(262, 79, 56),   .heightA = 40, .heightB = 40, .settingsA = (Vehicle_Ignores_Line | Player_Ignores_Line | 0x2), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(262, 79, 56),   HITS_B(290, 79, 77),   .heightA = 40, .heightB = 40, .settingsA = (Vehicle_Ignores_Line | Player_Ignores_Line | 0x2), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(290, 71, 77),   HITS_B(317, 65, 129),  .heightUnified = 133, .settingsA = (TrackLine_SETTINGA_Unified_Height | Wall_Climb_Stop_at_Top), .settingsB = HITS_Wall_Climb, .animatorID = NO_ANIMATOR },
                { HITS_A(438, 152, 175), HITS_B(429, 158, 95),  .heightA = 127, .heightB = 123, .settingsA = Wall_Climb_Stop_at_Top, .settingsB = HITS_Wall_Climb, .animatorID = NO_ANIMATOR },
                { HITS_A(454, 247, 234), HITS_B(438, 244, 175), .heightA = 33, .heightB = 35, .settingsA = Wall_Climb_Stop_at_Top, .settingsB = HITS_Wall_Climb, .animatorID = NO_ANIMATOR },
                { HITS_A(68, 66, 0),     HITS_B(61, 71, 54),    .heightA = 40, .heightB = 40, .settingsA = (Vehicle_Ignores_Line | Player_Ignores_Line | 0x2), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(290, 61, 77),   HITS_B(373, 66, 0),    .heightA = 40, .heightB = 40, .settingsA = (Vehicle_Ignores_Line | Player_Ignores_Line | 0x2), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(61, 71, 54),    HITS_B(50, 71, 99),    .heightUnified = 62, .settingsA = (TrackLine_SETTINGA_Unified_Height | Wall_Climb_Stop_at_Top), .settingsB = HITS_Wall_Climb, .animatorID = NO_ANIMATOR },
                { HITS_A(50, -10, 99),   HITS_B(17, -10, 128),  .heightUnified = 143, .settingsA = (TrackLine_SETTINGA_Unified_Height | Wall_Climb_Stop_at_Top), .settingsB = HITS_Wall_Climb, .animatorID = NO_ANIMATOR },
                { HITS_A(61, 53, 54),    HITS_B(205, 61, 67),   .heightUnified = 63, .settingsA = (TrackLine_SETTINGA_Unified_Height | Vehicle_Ignores_Line | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                
                /*  End line of the first rock climb while ascending to secluded waterfall

                    The left endpoint was moved away from the waterfall wall slightly, since you could easily clip through the waterfall wall by pressing
                    against it and holding left while dropping down from the rock climb, due to the acute angle between the rock climb wall and the waterfall.

                    The left endpoint was also moved very slightly out from the wall to adjust the angle of the climb,
                    so that the camera wouldn't end up inside the waterfall wall during the climb (especially in widescreen!)
                */
                { HITS_A(317, 158, 129), HITS_B(326, 153, 182), .heightA = 40, .heightB = 39, .settingsA = Wall_Climb_Stop_at_Top, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Wall_Climb), .animatorID = NO_ANIMATOR },
                
                //Add barrier HITS for two waterfall walls you can be hugging as you drop down at the end of a rock climb
                //(Helps reduce the chances of clipping clean through the wall if you hold in the direction of the wall while letting go)
                { HITS_A(317, 66, 129),  HITS_B(429, 66, 95),   .heightUnified = 92, .settingsA = TrackLine_SETTINGA_Unified_Height, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(325, 152, 202), HITS_B(438, 152, 175), .heightUnified = 92, .settingsA = TrackLine_SETTINGA_Unified_Height, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            };

            for (u32 i = 0; i < ARRAYCOUNT(block0340); i++) {
                reasset_hits_set(dfTrkblk, reasset_base_id(340 - dfTrkblkBase), reasset_base_id(i), REASSET_BASE_NAMESPACE, &block0340[i]);
            }
        }
    }

    //Lower Falls
    {
        //Foodbag cave
        {
            TrackLine block0333[] = {
                { HITS_A(540, -44, 400), HITS_B(540, -44, 239), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(540, -44, 400), HITS_B(540, -44, 239), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(601, 246, 363), HITS_B(640, 255, 363), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(475, 247, 260), HITS_B(475, 247, 379), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(475, 247, 379), HITS_B(504, 247, 402), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(504, 247, 402), HITS_B(530, 247, 431), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(530, 247, 431), HITS_B(563, 247, 444), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(244, 247, 28),  HITS_B(248, 247, 68), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump), .animatorID = NO_ANIMATOR },
                { HITS_A(140, -44, 530), HITS_B(293, -44, 579), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(46, -44, 400),  HITS_B(140, -44, 530), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(46, -44, 239), HITS_B(46, -44, 400), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(140, -44, 109), HITS_B(46, -44, 239), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(293, -44, 60),  HITS_B(140, -44, 109), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(446, -44, 109), HITS_B(293, -44, 60), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(540, -44, 239), HITS_B(446, -44, 109), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(446, -44, 530), HITS_B(540, -44, 400), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(293, -44, 579), HITS_B(446, -44, 530), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
                { HITS_A(474, -44, 335), HITS_B(473, -44, 312), .heightUnified = 291, .settingsA = TrackLine_SETTINGA_Unified_Height, .settingsB = HITS_Ladder, .animatorID = 34 },
                { HITS_A(248, 247, 68),  HITS_B(276, 247, 96), .heightA = 40, .heightB = 40, .settingsA = 0xE, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump), .animatorID = NO_ANIMATOR },
                { HITS_A(276, 247, 96),  HITS_B(278, 247, 132), .heightA = 40, .heightB = 40, .settingsA = 0xE, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump), .animatorID = NO_ANIMATOR },
                { HITS_A(39, 173, 453),  HITS_B(76, 173, 437), .heightA = 40, .heightB = 40, .settingsA = 0xE, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump), .animatorID = NO_ANIMATOR },
                { HITS_A(76, 173, 437),  HITS_B(94, 173, 402), .heightA = 40, .heightB = 40, .settingsA = 0xE, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump), .animatorID = NO_ANIMATOR },
                { HITS_A(94, 173, 402),  HITS_B(128, 173, 389), .heightA = 40, .heightB = 40, .settingsA = 0xE, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump), .animatorID = NO_ANIMATOR },
                
                //Add lines for the sides/back of the ladder, so you can't walk through it
                { HITS_A(475, -44, 308), HITS_B(475, -44, 338), .heightUnified = 100, .settingsA = TrackLine_SETTINGA_Unified_Height, .settingsB = 0x1, .animatorID = 34 },
                { HITS_A(475, -44, 338), HITS_B(474, -44, 335), .heightUnified = 100, .settingsA = TrackLine_SETTINGA_Unified_Height, .settingsB = 0x1, .animatorID = 34 },
                { HITS_A(473, -44, 312), HITS_B(475, -44, 308), .heightUnified = 100, .settingsA = TrackLine_SETTINGA_Unified_Height, .settingsB = 0x1, .animatorID = 34 },
                
                //Add precipice lines to the sections of the wooden platforms that were missing them (aside from the last platform, so you can just walk off)
                { HITS_A(406, 247, 164), HITS_B(475, 247, 260), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(293, 247, 128), HITS_B(406, 247, 164), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(278, 247, 132), HITS_B(293, 247, 128), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(175, 173, 100), HITS_B(171, 173, 61), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(204, 173, 134), HITS_B(175, 173, 100), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(204, 173, 163), HITS_B(204, 173, 134), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(184, 173, 170), HITS_B(204, 173, 163), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(118, 173, 263), HITS_B(184, 173, 170), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(119, 173, 376), HITS_B(118, 173, 263), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
                { HITS_A(128, 173, 389), HITS_B(119, 173, 376), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
            };

            for (u32 i = 0; i < ARRAYCOUNT(block0333); i++) {
                reasset_hits_set(dfTrkblk, reasset_base_id(333 - dfTrkblkBase), reasset_base_id(i), REASSET_BASE_NAMESPACE, &block0333[i]);
            }
        }
    }

    //Middle Falls
    {
        /* - Add clamber lines to the sides of the jetty under the turbine 
           - Try to avoid the log ending up on the jetty (or worse: clipped under/inside it!) by raising the height of the log lines surrounding it
           - Don't let the log pass through the turbine - Rare had a HITS line here, but it didn't affect the log
           - Allow the player onto the little island in between the two waterfalls, just on the approach angles that have less steep terrain 
           - Allow the player step onto the turbine lever platform from below
           - Don't let the player fall through the tiny gap between the turbine and the turbine lever platform (since falling directly down through here softlocks the player collision somehow!) 
           - Let the player grab the rope point ledge if they don't quite land the jump from the cradle */
        TrackLine block0329[] = {
            { HITS_A(122, 280, 362), HITS_B(125, 280, 414), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(136, 280, 230), HITS_B(122, 280, 362), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(138, 280, 131), HITS_B(136, 280, 230), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(466, 505, 535), HITS_B(466, 505, 475), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump_or_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(466, 505, 475), HITS_B(370, 505, 482), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump_or_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(370, 505, 482), HITS_B(296, 505, 485), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(296, 505, 485), HITS_B(296, 505, 546), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(259, 326, 230), HITS_B(386, 326, 230), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump_or_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(259, 326, 391), HITS_B(259, 326, 230), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump_or_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(168, 326, 391), HITS_B(259, 326, 391), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump_or_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(168, 384, 230), HITS_B(168, 326, 332), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(168, 326, 332), HITS_B(168, 326, 391), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(215, 375, 247), HITS_B(215, 384, 230), .heightA = 41, .heightB = 29, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(259, 384, 174), HITS_B(168, 384, 174), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump_or_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(168, 384, 174), HITS_B(168, 384, 230), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(259, 384, 230), HITS_B(259, 384, 174), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump_or_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(215, 384, 230), HITS_B(215, 393, 247), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(259, 396, 253), HITS_B(259, 384, 230), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = HITS_Jump_or_Precipice, .animatorID = NO_ANIMATOR },
            { HITS_A(168, 326, 174), HITS_B(168, 326, 230), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(385, 326, 174), HITS_B(168, 326, 174), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump_or_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(168, 326, 230), HITS_B(215, 326, 230), .heightUnified = 40, .settingsA = TrackLine_SETTINGA_Unified_Height, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(104, 507, 164), HITS_B(182, 503, 156), .heightA = 40, .heightB = 40, .settingsA = Player_Ignores_Line, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(240, 503, 18),  HITS_B(0, 514, 0),     .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(169, 608, 64),  HITS_B(169, 608, 13),  .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(65, 608, 64),   HITS_B(169, 608, 64),  .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Jump_or_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(0, 567, 64),    HITS_B(65, 608, 64),   .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = HITS_Jump_or_Precipice, .animatorID = NO_ANIMATOR },
            { HITS_A(215, 326, 230), HITS_B(215, 326, 240), .heightA = 53, .heightB = 53, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(245, 280, 0),   HITS_B(138, 280, 131), .heightA = 40, .heightB = 40, .settingsA = 0x10, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(640, 280, 0),   HITS_B(245, 280, 0),   .heightA = 40, .heightB = 40, .settingsA = 0x10, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(125, 280, 414), HITS_B(174, 280, 546), .heightA = 40, .heightB = 40, .settingsA = 0x10, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(640, 280, 174), HITS_B(640, 280, 230), .heightA = 60, .heightB = 60, .settingsA = (Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(588, 280, 121), HITS_B(640, 280, 174), .heightA = 60, .heightB = 60, .settingsA = (Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(527, 280, 93),  HITS_B(588, 280, 121), .heightA = 60, .heightB = 60, .settingsA = (Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(451, 280, 67),  HITS_B(527, 280, 93),  .heightA = 60, .heightB = 60, .settingsA = (Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(385, 280, 85),  HITS_B(451, 280, 67),  .heightA = 60, .heightB = 60, .settingsA = (Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(355, 280, 174), HITS_B(385, 280, 85),  .heightA = 60, .heightB = 60, .settingsA = (Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(138, 264, 174), HITS_B(355, 284, 174), .heightUnified = 284, .settingsA = (TrackLine_SETTINGA_Unified_Height | Player_Ignores_Line | 0x10), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(640, 280, 230), HITS_B(582, 280, 282), .heightA = 60, .heightB = 60, .settingsA = (Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(582, 280, 282), HITS_B(451, 280, 335), .heightA = 60, .heightB = 60, .settingsA = (Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(451, 280, 335), HITS_B(387, 280, 320), .heightA = 60, .heightB = 60, .settingsA = (Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(387, 280, 320), HITS_B(355, 280, 230), .heightA = 60, .heightB = 60, .settingsA = (Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(355, 280, 230), HITS_B(259, 261, 230), .heightUnified = 284, .settingsA = (TrackLine_SETTINGA_Unified_Height | Player_Ignores_Line | 0x10), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(259, 261, 230), HITS_B(258, 278, 393), .heightUnified = 284, .settingsA = (TrackLine_SETTINGA_Unified_Height | Player_Ignores_Line | 0x10), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(258, 278, 393), HITS_B(125, 275, 391), .heightUnified = 284, .settingsA = (TrackLine_SETTINGA_Unified_Height | Player_Ignores_Line | 0x10), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(0, 514, 471),   HITS_B(178, 502, 518), .heightA = 40, .heightB = 40, .settingsA = 0x10, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(35, 514, 230),  HITS_B(104, 507, 164), .heightA = 40, .heightB = 40, .settingsA = 0x10, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(29, 514, 316),  HITS_B(35, 514, 230),  .heightA = 40, .heightB = 40, .settingsA = 0x10, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(63, 509, 397),  HITS_B(29, 514, 316),  .heightA = 40, .heightB = 40, .settingsA = 0x10, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(146, 503, 410), HITS_B(63, 509, 397),  .heightA = 40, .heightB = 40, .settingsA = (Player_Ignores_Line | 0x10), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(174, 280, 546), HITS_B(640, 280, 497), .heightA = 40, .heightB = 40, .settingsA = (Vehicle_Ignores_Line | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(355, 264, 174), HITS_B(355, 264, 230), .heightUnified = 284, .settingsA = (TrackLine_SETTINGA_Unified_Height | Player_Ignores_Line | 0x10), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(166, 499, 523), HITS_B(146, 500, 391), .heightUnified = 64, .settingsA = (TrackLine_SETTINGA_Unified_Height | 0x10), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(396, 280, 230), HITS_B(259, 280, 230), .heightA = 46, .heightB = 46, .settingsA = 0xE, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(259, 280, 230), HITS_B(259, 280, 374), .heightA = 46, .heightB = 46, .settingsA = 0xE, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(247, 280, 391), HITS_B(168, 280, 391), .heightA = 46, .heightB = 46, .settingsA = 0xE, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(168, 280, 391), HITS_B(168, 280, 332), .heightA = 46, .heightB = 46, .settingsA = 0xE, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(168, 280, 391), HITS_B(168, 280, 332), .heightA = 46, .heightB = 46, .settingsA = 0xE, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(168, 280, 332), HITS_B(168, 280, 230), .heightA = 46, .heightB = 104, .settingsA = 0xE, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(168, 280, 230), HITS_B(168, 280, 174), .heightA = 46, .heightB = 46, .settingsA = 0xE, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(168, 280, 174), HITS_B(247, 280, 174), .heightA = 46, .heightB = 46, .settingsA = 0xE, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(254, 280, 174), HITS_B(396, 280, 174), .heightA = 46, .heightB = 46, .settingsA = 0xE, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(215, 326, 240), HITS_B(215, 326, 332), .heightA = 53, .heightB = 0, .settingsA = 0xE, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(164, 505, 391), HITS_B(110, 505, 391), .heightUnified = 12, .settingsA = (TrackLine_SETTINGA_Unified_Height | 0xE), .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(148, 516, 391), HITS_B(164, 516, 391), .heightA = 72, .heightB = 72, .settingsA = Vehicle_Ignores_Line, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(146, 503, 410), HITS_B(148, 503, 391), .heightA = 72, .heightB = 72, .settingsA = Vehicle_Ignores_Line, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(370, 465, 482), HITS_B(466, 465, 475), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Clamber_Up), .animatorID = NO_ANIMATOR },
            { HITS_A(296, 465, 485), HITS_B(370, 465, 482), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Clamber_Up), .animatorID = NO_ANIMATOR },
            { HITS_A(466, 465, 475), HITS_B(466, 465, 515), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = (TrackLine_SETTINGB_Nonsolid | HITS_Clamber_Up), .animatorID = NO_ANIMATOR },
        };

        for (u32 i = 0; i < ARRAYCOUNT(block0329); i++) {
            reasset_hits_set(dfTrkblk, reasset_base_id(329 - dfTrkblkBase), reasset_base_id(i), REASSET_BASE_NAMESPACE, &block0329[i]);
        }
    }

    //Middle Falls - Toxic Cave
    {
        TrackLine* ladder;

        //Scoot the exterior ladder out from the wall very slightly so Krystal's hands don't clip through it
        ladder = reasset_hits_get(dfTrkblk, reasset_base_id(331 - dfTrkblkBase), reasset_base_id(7));
        ladder->Ax = 316;
        ladder->Bx = 316;

        //Scoot the interior ladder out from the wall very slightly so Krystal's hands don't clip through it
        ladder = reasset_hits_get(dfTrkblk, reasset_base_id(331 - dfTrkblkBase), reasset_base_id(8));
        ladder->Ax = 554;
        ladder->Bx = 554;
    }

    //Middle Falls - Mole Caves
    {
        TrackLine* line;
        ReAssetID moleCave = reasset_base_id(326 - dfTrkblkBase);

        //Fix barrier line that was floating slightly
        line = reasset_hits_get(dfTrkblk, moleCave, reasset_base_id(5));
        line->Ax = 243; line->Ay = -14; line->Az = 354;
        line->Bx = 257; line->By = -14; line->Bz = 373;

        //Edit ladder height so you don't end the climb very slightly too high up
        line = reasset_hits_get(dfTrkblk, moleCave, reasset_base_id(16));
        line->heightUnified = 205;

        //Tweak crawl lines, so the initial direction more closely matches the actual crawl direction
        line = reasset_hits_get(dfTrkblk, moleCave, reasset_base_id(36));
        line->Ax = 257; line->Ay = -14; line->Az = 373;
        line->Bx = 269; line->By = -14; line->Bz = 389;
        line = reasset_hits_get(dfTrkblk, moleCave, reasset_base_id(37));
        line->Ax = 258; line->Ay = -14; line->Az = 403;
        line->Bx = 241; line->By = -14; line->Bz = 380;

        line = reasset_hits_get(dfTrkblk, moleCave, reasset_base_id(38));
        line->Ax = 370; line->Ay = -14; line->Az = 423;
        line->Bx = 389; line->By = -14; line->Bz = 416;
        line = reasset_hits_get(dfTrkblk, moleCave, reasset_base_id(39));
        line->Ax = 396; line->Ay = -14; line->Az = 432;
        line->Bx = 374; line->By = -14; line->Bz = 440;
        
        line = reasset_hits_get(dfTrkblk, moleCave, reasset_base_id(41));
        line->Ax = 452; line->Ay = -14; line->Az = 331;
        line->Bx = 452; line->By = -14; line->Bz = 310;
        line = reasset_hits_get(dfTrkblk, moleCave, reasset_base_id(42));
        line->Ax = 469; line->Ay = -14; line->Az = 310;
        line->Bx = 469; line->By = -14; line->Bz = 331;
    }

    // Edits to make it possible to go down to the waterfall leading to the shrine. These hits
    // in vanilla are for an older DF layout so this patch adjusts them so they don't block the path.
    {
        ReAssetID waterfallRiverBlock = reasset_base_id(324 - dfTrkblkBase);

        TrackLine block0324[] = {
            { HITS_A(0, 468, 450),    HITS_B(115, 468, 430), .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(115, 468, 430),  HITS_B(193, 468, 371), .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(193, 468, 371),  HITS_B(238, 468, 263), .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(238, 468, 263),  HITS_B(343, 468, 196), .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(343, 468, 196),  HITS_B(374, 468, 163), .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(374, 468, 163),  HITS_B(369, 468, 118), .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(369, 468, 118),  HITS_B(394, 468, 108), .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(394, 468, 108),  HITS_B(428, 468, 108), .heightA = 65, .heightB = 65, .settingsA = Player_Ignores_Line, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(428, 468, 108),  HITS_B(427, 468, -0),  .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(85, 468, 220),   HITS_B(0, 468, 275),   .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(123, 468, 166), HITS_B(85, 468, 220),  .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(183, 468, 161), HITS_B(123, 468, 166), .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(197, 468, 109), HITS_B(200, 468, 139), .heightA = 65, .heightB = 65, .settingsA = Player_Ignores_Line, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(200, 468, 139), HITS_B(183, 468, 161), .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(256, 468, 81),  HITS_B(197, 468, 109), .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(295, 468, 0),   HITS_B(256, 468, 81),  .heightA = 65, .heightB = 65, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
        };

        for (u32 i = 0; i < ARRAYCOUNT(block0324); i++) {
            reasset_hits_set(dfTrkblk, waterfallRiverBlock, reasset_base_id(i), REASSET_BASE_NAMESPACE, &block0324[i]);
        }
    }

    //Shrine entrance 
    {
        /*  - Fix original collision being oddly unreliable in this area! Something to do with the shrine facade being modelled at 45 degrees, maybe?
            - Add ledge step-ups/clambers. 
            - Allow the log to get closer to dockpoint.
            - Prevent log clipping through the wall while going down the shrine waterfall (if you steer way to the side).
            - Prevent log entering the shrine if you careen down towards the entrance from the top of the rapids.
        */
        TrackLine block0321[] = {
            { HITS_A(365, 100, 587), HITS_B(437, 86, 635), .heightUnified = 91, .settingsA = (TrackLine_SETTINGA_Unified_Height | Vehicle_Ignores_Line | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(262, 94, 617), HITS_B(365, 100, 587), .heightUnified = 91, .settingsA = (TrackLine_SETTINGA_Unified_Height | Vehicle_Ignores_Line | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(107, 94, 532), HITS_B(262, 94, 617), .heightUnified = 91, .settingsA = (TrackLine_SETTINGA_Unified_Height | Vehicle_Ignores_Line | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(393, 113, 470), HITS_B(210, 92, 272), .heightUnified = 500, .settingsA = (TrackLine_SETTINGA_Unified_Height | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(559, 100, 555), HITS_B(393, 113, 470), .heightUnified = 500, .settingsA = (TrackLine_SETTINGA_Unified_Height | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(437, 86, 635), HITS_B(559, 100, 555), .heightUnified = 500, .settingsA = (TrackLine_SETTINGA_Unified_Height | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(0, 90, 574), HITS_B(107, 94, 532), .heightUnified = 91, .settingsA = (TrackLine_SETTINGA_Unified_Height | Vehicle_Ignores_Line | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(404, 218, 157), HITS_B(483, 218, 237), .heightA = 40, .heightB = 40, .settingsA = (Vehicle_Ignores_Line | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(309, 218, 208), HITS_B(268, 218, 167), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(268, 218, 167), HITS_B(306, 218, 129), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(306, 218, 129), HITS_B(347, 218, 170), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(347, 218, 170), HITS_B(309, 218, 208), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(470, 218, 368), HITS_B(429, 218, 327), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(429, 218, 327), HITS_B(466, 218, 290), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(466, 218, 290), HITS_B(507, 218, 331), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(507, 218, 331), HITS_B(470, 218, 368), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(573, 171, 371), HITS_B(461, 171, 259), .heightUnified = 104, .settingsA = TrackLine_SETTINGA_Unified_Height, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(381, 175, 179), HITS_B(265, 175, 63), .heightUnified = 100, .settingsA = TrackLine_SETTINGA_Unified_Height, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(353, 175, 207), HITS_B(316, 175, 244), .heightA = 43, .heightB = 43, .settingsA = 0, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(316, 175, 244), HITS_B(234, 175, 162), .heightA = 43, .heightB = 43, .settingsA = 0, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(234, 175, 162), HITS_B(299, 175, 97), .heightA = 43, .heightB = 43, .settingsA = 0, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(396, 175, 324), HITS_B(433, 175, 287), .heightA = 43, .heightB = 43, .settingsA = 0, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(475, 175, 403), HITS_B(396, 175, 324), .heightA = 43, .heightB = 43, .settingsA = 0, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(540, 175, 338), HITS_B(475, 175, 403), .heightA = 43, .heightB = 43, .settingsA = 0, .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(427, 132, 640), HITS_B(553, 132, 640), .heightUnified = 401, .settingsA = TrackLine_SETTINGA_Unified_Height, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(295, 132, 640), HITS_B(427, 132, 640), .heightUnified = 336, .settingsA = TrackLine_SETTINGA_Unified_Height, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(235, 132, 640), HITS_B(295, 132, 640), .heightUnified = 401, .settingsA = TrackLine_SETTINGA_Unified_Height, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(79, 92, 107), HITS_B(0, 92, 76), .heightUnified = 91, .settingsA = (TrackLine_SETTINGA_Unified_Height | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(79, 92, 131), HITS_B(79, 92, 107), .heightUnified = 91, .settingsA = (TrackLine_SETTINGA_Unified_Height | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(103, 92, 131), HITS_B(79, 92, 131), .heightUnified = 91, .settingsA = (TrackLine_SETTINGA_Unified_Height | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(210, 92, 272), HITS_B(103, 92, 131), .heightUnified = 500, .settingsA = (TrackLine_SETTINGA_Unified_Height | Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
        };

        for (u32 i = 0; i < ARRAYCOUNT(block0321); i++) {
            reasset_hits_set(dfTrkblk, reasset_base_id(321 - dfTrkblkBase), reasset_base_id(i), REASSET_BASE_NAMESPACE, &block0321[i]);
        }
    }

    /* Edit the HITS at BWC's exit
     - Allowing stepping/clambering up all of the rocks near where the HighTop gives you a Krazoa Tablet.
     - Preventing falling off the rope platform and accessing BWC too early (important to stop a common source of player confusion).
    */
    {
        TrackLine block0342[] = {
            { HITS_A(197, -20, 271), HITS_B(0, -26, 230),   .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(0, -20, 556),   HITS_B(166, -20, 568), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(166, -20, 568), HITS_B(350, -20, 523), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(320, -20, 393), HITS_B(284, -20, 332), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(284, -20, 332), HITS_B(234, -20, 300), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(234, -20, 300), HITS_B(197, -20, 271), .heightA = 40, .heightB = 40, .settingsA = 0, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(350, -20, 523), HITS_B(368, -14, 405), .heightA = 40, .heightB = 40, .settingsA = (Player_Ignores_Line | 0x12), .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(368, -14, 405), HITS_B(320, -20, 393), .heightA = 40, .heightB = 40, .settingsA = 0x10, .settingsB = 0x1, .animatorID = NO_ANIMATOR },
            { HITS_A(368, 0, 405),   HITS_B(353, 0, 403),   .heightUnified = 23, .settingsA = (UNIHEIGHT | 0xE), .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(377, 5, 358),   HITS_B(368, 5, 405),   .heightUnified = 18, .settingsA = (UNIHEIGHT | 0xE), .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(330, 23, 308),  HITS_B(284, 23, 332),  .heightUnified = 15, .settingsA = (UNIHEIGHT | 0xE), .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(415, 8, 354),   HITS_B(377, 8, 358),   .heightUnified = 50, .settingsA = (UNIHEIGHT | 0xE), .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(377, 23, 358),  HITS_B(330, 23, 308),  .heightUnified = 35, .settingsA = (UNIHEIGHT | 0xE), .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(330, 38, 308),  HITS_B(340, 38, 277),  .heightUnified = 20, .settingsA = (UNIHEIGHT | 0xE), .settingsB = HITS_Clamber_Up, .animatorID = NO_ANIMATOR },
            { HITS_A(316, 192, 271), HITS_B(288, 192, 222), .heightUnified = 20, .settingsA = (UNIHEIGHT | 0xE), .settingsB = (PASSTHRU | HITS_Precipice_No_Letting_Go), .animatorID = NO_ANIMATOR },
            { HITS_A(222, 192, 322), HITS_B(316, 192, 271), .heightUnified = 20, .settingsA = (UNIHEIGHT | 0xE), .settingsB = (PASSTHRU | HITS_Precipice), .animatorID = NO_ANIMATOR },
            { HITS_A(197, 192, 271), HITS_B(222, 192, 322), .heightUnified = 20, .settingsA = (UNIHEIGHT | 0xE), .settingsB = (PASSTHRU | HITS_Jump_or_Precipice), .animatorID = NO_ANIMATOR },
        };

        for (u32 i = 0; i < ARRAYCOUNT(block0342); i++) {
            reasset_hits_set(dfTrkblk, reasset_base_id(342 - dfTrkblkBase), reasset_base_id(i), REASSET_BASE_NAMESPACE, &block0342[i]);
        }
    }
}

static void moon_mountain_pass_modifications(void) {
    ReAssetID moonMountainPass = reasset_base_id(MAP_MOON_MOUNTAIN_PASS);
    ReAssetID mmpTrkblk = reasset_base_id(25);
    int mmpBlocksBase = 670;

    //Add a fall reset to the water below the climb up from Discovery Falls
    {
        EffectBox_Setup fallReset = {
            .base = {
                .objId = OBJ_EffectBox,
                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .mapObjGroup = 0, //TODO: use enum for MMP objGroups
                .fadeDistance = 50,
            },
            COORDS_SETUP(1076, -193, 242.5),
            .yaw = DEGREES_TO_ANGLE8(340),
            .roll = 0,
            .halfWidth = 146,
            .halfHeight = 90,
            .halfLength = 150,
            .effect = EffectBox_EFFECT_Fall_Reset,
            .gamebitEnable = NO_GAMEBIT,
            .target = EffectBox_TARGET_Player
        };

        reasset_map_objects_set(moonMountainPass, 
                reasset_auto_id(dinomodNs), &fallReset, sizeof(fallReset));
    }

    //Add a savepoint TriggerPlane at the top of the climb from Discovery Falls,
    //Just in case the player dies by falling into the EffectBox
    {
        Trigger_Setup plane = {
            .base = {
                .objId = OBJ_TriggerPlane,
                .loadFlags = OBJSETUP_LOAD_IN_MAP_OBJGROUP,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .mapObjGroup = 0, //TODO: use enum for MMP objGroups
                .fadeDistance = 50,
            },
            COORDS_SETUP(916.796, 247.000, 458.498),
            .rotationY = TRIGGER_YAW(180),
            .sizeX = TRIGGER_SCALE(0.45),
            .sizeY = 0x10,
            .sizeZ = 0x10,
            .conditionBitFlagIDs[0] = NO_GAMEBIT,
            .bitFlagID = NO_GAMEBIT
        };
        ENTER_SET_SAVEPOINT(TRUE, &plane, 0);
        EXIT_SET_SAVEPOINT(TRUE, &plane, 1);

        //Load/unload Discovery Falls' cave objects here too
        DIRECTIONAL_WORLD_OBJGROUP_TOGGLE_REVERSE(DF_ObjGroup_Tunnel_to_MMP, MAP_DISCOVERY_FALLS, &plane, 2, 3);

        reasset_map_objects_set(moonMountainPass, 
            reasset_auto_id(dinomodNs), &plane, sizeof(plane));
    }

    //Fix mid-air savepoint at the bottom of the climb up from Discovery Falls
    {
        Trigger_Setup* plane = GET_MAPS_OBJECT(moonMountainPass, 0x426ea);
        plane->base.x = 1280;
        plane->base.y = 4;
        plane->base.z = 324;
        plane->rotationY = TRIGGER_YAW(90); //rotate to align with the archway, so it can't be missed before reaching the EffectBox
        
        //Split bidirectional save onto separate commands, so they can face different ways on reload
        ENTER_SET_SAVEPOINT(TRUE, plane, 0);
        EXIT_SET_SAVEPOINT(TRUE, plane, 1);

        //DF's cave objGroup should already be loaded by now, but add this as a fallback just in case!
        EXIT_WORLD_OBJGROUP_ON(DF_ObjGroup_Tunnel_to_MMP, MAP_DISCOVERY_FALLS, plane, 2);
    }
}

static void custom_objects(void) {
    // SHbarrel
    {
        ReAssetID shBarrelID = reasset_auto_id(dinomodNs);
        reasset_objects_set(shBarrelID, dinomodNs, objects_shbarrel, objects_shbarrel_end - objects_shbarrel);
        reasset_object_indices_set(shBarrelIndexID, shBarrelID);
    }

    // SHbarrelcreator
    {
        ReAssetID shBarrelcreatorID = reasset_auto_id(dinomodNs);
        reasset_objects_set(shBarrelcreatorID, dinomodNs, objects_shbarrelcreator, objects_shbarrelcreator_end - objects_shbarrelcreator);
        reasset_object_indices_set(shBarrelcreatorIndexID, shBarrelcreatorID);
    }

    // WCDialProjectileSwitch
    {
        ReAssetID shWCDialSwitchID = reasset_auto_id(dinomodNs);
        reasset_objects_set(shWCDialSwitchID, dinomodNs, objects_wcdialswitch, objects_wcdialswitch_end - objects_wcdialswitch);
        reasset_object_indices_set(wcDialProjectileSwitchIndexID, shWCDialSwitchID);
    }

    // LODAnimator
    {
        ReAssetID lodAnimatorID = reasset_auto_id(dinomodNs);
        reasset_objects_set(lodAnimatorID, dinomodNs, objects_lodanimator, objects_lodanimator_end - objects_lodanimator);
        reasset_object_indices_set(lodAnimatorIndexID, lodAnimatorID);
    }
}

static void custom_dlls(void) {
    // SHbarrel
    reasset_dlls_set(reasset_id(dinomodNs, 0x824C), DLL_BANK_OBJECTS, 
        /*exportCount*/ 7, (void*)SHbarrel_ctor, (void*)SHbarrel_dtor, &DLL_SHbarrel_vtbl);

    // SHbarrelcreator
    reasset_dlls_set(reasset_id(dinomodNs, 0x824D), DLL_BANK_OBJECTS, 
        /*exportCount*/ 7, (void*)SHbarrelcreator_ctor, (void*)SHbarrelcreator_dtor, &DLL_SHbarrelcreator_vtbl);

    // WCDialProjectileSwitch
    reasset_dlls_set(reasset_id(dinomodNs, 0x824E), DLL_BANK_OBJECTS, 
        /*exportCount*/ 7, (void*)WCDialProjectileSwitch_ctor, (void*)WCDialProjectileSwitch_dtor, &DLL_WCDialProjectileSwitch_vtbl);

    // LODAnimator
    reasset_dlls_set(reasset_id(dinomodNs, 0x824F), DLL_BANK_OBJECTS, 
        /*exportCount*/ 8, (void*)LODAnimator_ctor, (void*)LODAnimator_dtor, &DLL_LODAnimator_vtbl);
}

/** Give WCTrex hit spheres similar to KT_Rex so they can actually do damage. */
static void add_wctrex_hit_spheres(void) {
    ReAssetID id = reasset_base_id(100);

    u32 size;
    void* data = reasset_models_get(id, &size);
    data = dinomod_model_decompress(data, size, &size);
    u32 oldSize = size;
    {
        u32 newSize = size + (sizeof(HitSphere) * 3);
        void* newdata = recomp_alloc(newSize);
        bcopy(data, newdata, oldSize);
        bzero((u8*)newdata + oldSize, newSize - oldSize);
        recomp_free(data);
        data = newdata;
        size = newSize;
    }

    Model* model = (Model*)((u8*)data + 0xC);
    model->hitSpheres = (HitSphere*)(oldSize - 0xC);
    model->hitSphereCount = 3;

    HitSphere* sphere;

    // Note: These could probably be placed/size better
    // Mouth
    sphere = &((HitSphere*)((u8*)model + (u32)model->hitSpheres))[0];
    sphere->jointIndex = 26;
    sphere->unk2 = 160; // radius
    sphere->x = 0;
    sphere->y = 0;
    sphere->z = 0;
    sphere->unkA = 0;
    sphere->unkC = 0; // index
    sphere->unkD = 0; // group

    // Left foot
    sphere = &((HitSphere*)((u8*)model + (u32)model->hitSpheres))[1];
    sphere->jointIndex = 15;
    sphere->unk2 = 130; // radius
    sphere->x = 0;
    sphere->y = 15;
    sphere->z = 0;
    sphere->unkA = 0;
    sphere->unkC = 1; // index
    sphere->unkD = 1; // group

    // Right foot
    sphere = &((HitSphere*)((u8*)model + (u32)model->hitSpheres))[2];
    sphere->jointIndex = 9;
    sphere->unk2 = 130; // radius
    sphere->x = 0;
    sphere->y = 15;
    sphere->z = 0;
    sphere->unkA = 0;
    sphere->unkC = 2; // index
    sphere->unkD = 2; // group

    reasset_models_set(id, REASSET_BASE_NAMESPACE, data, size);
    recomp_free(data);
}

static void dfp_modifications(void) {
    ReAssetID dfpTop = reasset_base_id(MAP_DESERT_FORCE_POINT_TEMPLE_TOP);
    ReAssetID dfpBottom = reasset_base_id(MAP_DESERT_FORCE_POINT_TEMPLE_BOTTOM);
    ReAssetID dfpTopTrkblk = reasset_base_id(6);
    ReAssetID dfpBottomTrkblk = reasset_base_id(28);
    int dfpTopBlocksBase = 205;
    int dfpBottomBlocksBase = 761;
    
    //BLOCKS edits
    {
        //Top
        BLOCKS_REPLACE_BASE(dfpTopTrkblk, dfpTopBlocksBase, 207, block207); //Align lift vertices exactly octagonally

        //Bottom
        BLOCKS_REPLACE_BASE(dfpBottomTrkblk, dfpBottomBlocksBase, 772, block772); //Align lift vertices exactly octagonally
    }

    //MODELS edits
    {
        MODELS_REPLACE_BASE(364, models_dfpt_lift1); //Align lift vertices exactly octagonally
    }

    //Align DFPLift1 at the exact centre of the tunnel
    {
        ObjSetup* lift = GET_MAPS_OBJECT(dfpTop, 0x00033ea7);
        lift->x = 318;
        lift->z = -1569;
    }

    //Exactly align the two torches beside the lower lift station
    {
        ObjSetup* torch;
        
        torch = GET_MAPS_OBJECT(dfpBottom, 0x00033a1c);
        torch->x = 372;
        torch->z = -877;
        
        torch = GET_MAPS_OBJECT(dfpBottom, 0x00033a20);
        torch->x = 265;
        torch->z = -877;
    }

    //Improve the hop onto the lift when it's at its lower position
    {
        #define LIFT_HOP_ANIMATORID 50

        //Edit HITS
        {
            TrackLine* line;
            ReAssetID blockIDLiftHall = reasset_base_id(772 - dfpBottomBlocksBase);

            for (u32 i = 0; i < 6; i++) {
                line = reasset_hits_get(dfpBottomTrkblk, blockIDLiftHall, 
                reasset_base_id(12 + i));

                //Give the hop lines solidity, so they activate more reliably
                line->settingsB &= ~TrackLine_SETTINGB_Nonsolid;

                //Give them an animatorID too, so they can be switched off when the lift isn't at the bottom
                line->animatorID = LIFT_HOP_ANIMATORID;
            }
        }
        
        //Add HitAnimator 
        // (TODO: might be unnecessary, since with DFPLift1 now working by sequences
        // there should be no way to end up in DFPBottom with the lift raised?)
        {
            HitAnimator_Setup hitA = {
                .base = {
                    .objId = OBJ_HitAnimator,
                    .loadFlags = OBJSETUP_LOAD_MAIN,
                    .fadeFlags = OBJSETUP_FADE_CAMERA,
                    .loadDistance = 30,
                    .fadeDistance = 30,
                },
                COORDS_SETUP(318, -1414, -929),
                .gamebitActivate = DINOMOD_BIT_976_DFPT_Lift_Lowered,
                .mode = HITANIMATOR_MODE_HITS_ON,
                .hitsAnimatorID = LIFT_HOP_ANIMATORID
            };
            reasset_map_objects_set(dfpBottom, reasset_auto_id(dinomodNs), &hitA, sizeof(hitA));
        }
    }
}

static void vfp_modifications(void) {
    ReAssetID vfp = reasset_base_id(MAP_VOLCANO_FORCE_POINT_TEMPLE);
    
    // Shrink vision range of VFP ScorpionRobots as they see waaaaaaaaaay too far and end up shooting through walls.
    // This edit is pretty subjective.
    {
        Baddie_Setup* scorpRobo;

        scorpRobo = reasset_map_objects_get(vfp, reasset_base_id(0x41852), NULL);
        scorpRobo->unk29 = 320 / 8;
        scorpRobo = reasset_map_objects_get(vfp, reasset_base_id(0x41851), NULL);
        scorpRobo->unk29 = 320 / 8;
    }

    // Walk group fixes
    {
        CurveSetup* curve;

        curve = GET_MAPS_OBJECT(vfp, 0x42457); // act 1 2nd big scorpion robo room
        curve->unk1A = 15;
        curve = GET_MAPS_OBJECT(vfp, 0x42458); // act 1 2nd big scorpion robo room
        curve->unk1A = 14;
        curve = GET_MAPS_OBJECT(vfp, 0x424B9); // act 2 2nd big scorpion robo room
        curve->unk1A = 14;
        curve = GET_MAPS_OBJECT(vfp, 0x424BA); // act 2 2nd big scorpion robo room
        curve->unk1A = 14;
        curve = GET_MAPS_OBJECT(vfp, 0x41744); // act 2 end tunnel
        curve->unk1A = 7;
        curve = GET_MAPS_OBJECT(vfp, 0x41743); // act 2 end tunnel
        curve->unk18 = 4; // shift the whole thing down, it's floating
        curve->unk1A = 16;
    }
}

static void nw_modifications(void) {
    ReAssetID nw = reasset_base_id(MAP_SNOWHORN_WASTES);
    
    // Fix NWMultiSeq so Garunda Te cutscene won't loop if gamebit 0 is set
    {
        NWMultiSeq_Setup* multiseq = reasset_map_objects_get(nw, reasset_base_id(0x32D52), NULL);
        // Set bit/seq indices to -1 (instead of 0) so the cutscene won't replay
        // the first seq is bit 0 is set (there's only 6 seqs for this cutscene).
        multiseq->playBits[6] = -1;
        multiseq->playBits[7] = -1;
        multiseq->seqIndices[6] = -1;
        multiseq->seqIndices[7] = -1;
    }

    // Change the bit the blue SnowHorn hit animator looks for (this is a custom dinomod map obj). We're giving it
    // a custom bit since the rom patches are accidentically using a CC vis anim bit.
    {
        HitAnimator_Setup* blueSnowHornHitAnim = reasset_map_objects_get(nw, reasset_base_id(0xBE03007), NULL);
        blueSnowHornHitAnim->gamebitActivate = DINOMOD_BIT_92D_Blue_SnowHorn_HitAnimator;
    }

    // Walk group fixes
    {
        CurveSetup* curve;

        curve = GET_MAPS_OBJECT(nw, 0x408D7); // by the the tree between garunda te and the tumbleweeds
        curve->unk1A = 37;
    }
}

static void gpsh_modifications(void) {
    ReAssetID gpsh = reasset_base_id(MAP_SHRINE_GOLDEN_PLAINS);

    // Set warp ID for completing the Test of Knowledge (and generally just fix the WarpPoint)
    {
        Warp_Setup* completionWarp = reasset_map_objects_get(gpsh, reasset_base_id(0x2C8D), NULL);
        completionWarp->base.objId = OBJ_WarpPoint; // WM_WarpPoint -> WarpPoint (same DLL, but the other shrines use WarpPoint)
        completionWarp->warpID = 31; // go to GP -> GPSH transporter
        completionWarp->isInboundWarp = FALSE; // this is an exit warp (why is this 1 normally?? you never warp to here?)
        completionWarp->mode = 2; // warp only when bit is set (the bit is correctly 0xFD but the condition field is wrong)
    }

    // Edit trigger planes so the player cannot go back into the entrance hall while the test is active.
    // Bit 0x129 will be 0 while the test is active and 1 otherwise (except after completion where it remains 0
    // but the warp will take the player out of the shrine anyway so it's OK).
    {
        Trigger_Setup* plane;

        plane = reasset_map_objects_get(gpsh, reasset_base_id(0x32974), NULL);
        plane->conditionBitFlagIDs[0] = 0x129;

        plane = reasset_map_objects_get(gpsh, reasset_base_id(0x32975), NULL);
        plane->conditionBitFlagIDs[0] = 0x129;
    }

    // Fix flybaddie creators fade distance so the flybaddies (which inherit the distance) are correctly visible.
    // The third creator is actually correct, so just fix the other two.
    {
        ObjSetup* creator;

        creator = reasset_map_objects_get(gpsh, reasset_base_id(0x32951), NULL);
        creator->loadDistance = 254;
        creator->fadeDistance = 254;

        creator = reasset_map_objects_get(gpsh, reasset_base_id(0x32952), NULL);
        creator->loadDistance = 254;
        creator->fadeDistance = 254;
    }
}

/* Fix up Test of Combat */
static void dfsh_modifications(void) {
    ReAssetID dfsh = reasset_base_id(MAP_SHRINE_DISCOVERY_FALLS);

    // Give each SharpClaw ObjCreator a unique creatorIndex 
    // (creatorIndex had 4 switch cases programmed but only 3 were used, and the unused 
    // gamebit fields feature 4 different gamebits, which maybe suggests that the 4 different
    // ObjCreators were supposed to activate sequentially. The shrine's "Test_Active" state seems
    // to suggest 3 waves too, with the number of active ObjCreators possibly doubling each time.)
    {
        typedef struct {
        /*00*/ ObjSetup base;
        /*18*/ s16 gamebit; // Unused in this DLL, but the gamebit used to enable the ObjCreator in the `DFSH_Shrine` DLL is usually the same as the one here.
        /*1A*/ u16 _unk1A; // Unused in the DLL, but usually set to 0x1C - maybe intended as hit points?
        /*1C*/ u16 _unk1C;
        /*1E*/ s8 rotation; // yaw >> 8
        /*1F*/ s8 creatorIndex; // objCreator's index around the Krazoa symbol, used to determine which gamebit activates it and the parameters for the SharpClaw it spawns
        } DFSH_ObjCreator_Setup;

        /*
            The DFSH_ObjCreators are arranged like this around the shrine's 
            Krazoa floor symbol (showing uIDs, creatorIndex, and unused gamebit field):

                              [Wall Portal]

                                [Columns]

                                    O
            0x160A #0 (0xF6) ->  O     O  <- 0x160D #1 (0xF7)
                                    ▲
            0x160E #2 (0xF9) ->  O     O  <- 0x1617 #1 (0xF8)
                                    O
                    
                [Entrance]
        */

        u32 dfObjCreatorUIDs[] = {
            0x160A,
            0x160D,
            0x1617,
            0x160E
        };

        for (u32 i = 0; i < ARRAYCOUNT(dfObjCreatorUIDs); i++) {
            DFSH_ObjCreator_Setup* creator = GET_MAPS_OBJECT(dfsh, dfObjCreatorUIDs[i]);
            creator->creatorIndex = i; //Basing the creatorIndex on the order of the unused gamebit field
        }
    }
}

static void mmsh_modifications(void) {
    ReAssetID mmsh = reasset_base_id(MAP_SHRINE_MOON_MOUNTAIN_PASS);

    // Fix transporter so the player can leave
    {
        Warp_Setup* transporter = reasset_map_objects_get(mmsh, reasset_base_id(0xC5D), NULL);
        transporter->gamebit = NO_GAMEBIT; // 0 -> -1 (so it's always enabled)
        transporter->warpID = 73; // 77 -> 73 (MMP shrine transporter)
    }
}

static void ecsh_modifications(void) {
    ReAssetID ecsh = reasset_base_id(MAP_SHRINE_WALLED_CITY);

    // Fix transporter so the player can leave
    {
        Warp_Setup* transporter = reasset_map_objects_get(ecsh, reasset_base_id(0xC5D), NULL);
        transporter->gamebit = NO_GAMEBIT; // 0 -> -1 (so it's always enabled)
    }
}

static void ccsh_modifications(void) {
    ReAssetID ccsh = reasset_base_id(MAP_SHRINE_CAPE_CLAW);

    // Edit trigger planes so the player cannot go back into the entrance hall while the test is active.
    // Bit 0x129 will be 0 while the test is active and 1 otherwise (except after completion where it remains 0
    // but the warp will take the player out of the shrine anyway so it's OK).
    {
        Trigger_Setup* plane;

        plane = reasset_map_objects_get(ccsh, reasset_base_id(0x32F01), NULL);
        plane->conditionBitFlagIDs[0] = 0x129;

        plane = reasset_map_objects_get(ccsh, reasset_base_id(0x32F02), NULL);
        plane->conditionBitFlagIDs[0] = 0x129;
    }

    // Fix transporter so the player can leave
    {
        Warp_Setup* transporter = reasset_map_objects_get(ccsh, reasset_base_id(0xC5D), NULL);
        transporter->gamebit = NO_GAMEBIT; // 0 -> -1 (so it's always enabled)
    }
}

static void wgsh_modifications(void) {
    ReAssetID wgsh = reasset_base_id(MAP_SHRINE_WILLOW_GROVE);

    // Edit trigger planes so the player cannot go back into the entrance hall while the test is active.
    // Bit 0x129 will be 0 while the test is active and 1 otherwise (except after completion where it remains 0
    // but the warp will take the player out of the shrine anyway so it's OK).
    {
        Trigger_Setup* plane;

        plane = reasset_map_objects_get(wgsh, reasset_base_id(0x32893), NULL);
        plane->conditionBitFlagIDs[0] = 0x129;

        plane = reasset_map_objects_get(wgsh, reasset_base_id(0x32894), NULL);
        plane->conditionBitFlagIDs[0] = 0x129;
    }

    // Fix transporter so the player can leave
    {
        Warp_Setup* transporter = reasset_map_objects_get(wgsh, reasset_base_id(0xC5D), NULL);
        transporter->gamebit = NO_GAMEBIT; // 0 -> -1 (so it's always enabled)
    }
}

static void nwsh_modifications(void) {
    ReAssetID nwsh = reasset_base_id(MAP_SHRINE_SNOWHORN_WASTES);

    // Fix transporter so the player can leave
    {
        Warp_Setup* transporter = reasset_map_objects_get(nwsh, reasset_base_id(0xC5D), NULL);
        transporter->gamebit = 0x129; // 0 -> 0x129 (so it's enabled while the test isn't active)
    }
}

static void crf_modifications(void) {
    ReAssetID crf = reasset_base_id(MAP_CLOUDRUNNER_FORTRESS);
    ReAssetID crfTreasure = reasset_base_id(MAP_CLOUDRUNNER_TREASURE);
    ReAssetID crfDungeon = reasset_base_id(MAP_CLOUDRUNNER_DUNGEON);
    ReAssetID crfTrkblk = reasset_base_id(18);
    ReAssetID crfTreasTrkblk = reasset_base_id(22);
    ReAssetID crfDungeonTrkblk = reasset_base_id(24);

    // Remove part of the courtyard EWTrobotpatrol curve network that goes towards the entrance.
    // There's rubble blocking this path now, so if the robots are restored back into the game
    // they clip through it. Also, the robots are loaded in by a trigger in the rubble so the
    // robots can also spawn behind the player if these are left in. This is probably a leftover
    // from an earlier version of CRF.
    {
        reasset_map_objects_delete(crf, reasset_base_id(0x8B0));
        reasset_map_objects_delete(crf, reasset_base_id(0x8B1));
        reasset_map_objects_delete(crf, reasset_base_id(0x8B2));

        CurveSetup* curve = reasset_map_objects_get(crf, reasset_base_id(0x827), NULL);
        curve->links[3] = -1; // unlink 0x8B2
    }

    // Modify the EWTrobotpatrol curve network to make dead-ends less of an issue
    {
        CurveSetup* curve;

        curve = reasset_map_objects_get(crf, reasset_base_id(0xB31), NULL);
        curve->links[2] = 0xB2D;

        curve = reasset_map_objects_get(crf, reasset_base_id(0xB2D), NULL);
        curve->links[1] = 0xB31;
    }

    // Increase number of courtyard robots from 3 to 4
    {
        EWTrobotpatrolB_Setup* base = reasset_map_objects_get(crf, reasset_base_id(0x2C5C), NULL);
        base->unk18 = 4;
    }

    // Add a magic plant to the dungeon so you don't get stuck if out of magic. Magic is needed for
    // the illusion spell and not having any results in a softlock.
    {
        MagicPlant_Setup magicPlant = {
            .base = {
                .objId = OBJ_MagicPlant,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                // .loadDistance = 64,
                // .fadeDistance = 64,
                .loadDistance = 30,
                .fadeDistance = 30,
                // old coords for the corner leading to the main dungeon room
                // .x = -303.897f,
                // .y = 1309.0f,
                // .z = 494.089f
                .x = -458.61f,
                .y = 1309.0f,
                .z = 27.597f
            },
            .regrowthTime = 3600 / 20, // 1 minute
            // big magic because the illusion spell costs a lot. this is basically the spell's tutorial 
            // so we should try to make magic less strict here.
            .dustIdx = 3,
            .modelInstIdx = 0,
            //.yaw = 0x68
            .yaw = 0x1F
        };

        reasset_map_objects_set(crfDungeon, reasset_auto_id(dinomodNs), &magicPlant, sizeof(magicPlant));
    }

    // Enable collision on a section of the dungeon cells' walls that had none, fixing a bug where
    // the camera could pass through the wall and unload the map.
    {
        BLOCKS_REPLACE_BASE(crfDungeonTrkblk, 668, 669, block669);
    }

    // Remove the door to the throne room from an objgroup so it doesn't unload as you walk by it
    {
        ObjSetup* mainSlideDoor = reasset_map_objects_get(crf, reasset_base_id(0x2C47), NULL);
        mainSlideDoor->loadFlags = OBJSETUP_LOAD_MAIN;
        mainSlideDoor->loadDistance = 70; // must at least be in range of the levers so the unlock seq plays
    }

    // Increase the load dist of the throne room SharpClaw, it's super small by default
    {
        ObjSetup* throneRoomSharpy = reasset_map_objects_get(crf, reasset_base_id(0x32536), NULL);
        throneRoomSharpy->loadDistance = 68;
        throneRoomSharpy->fadeDistance = 68;
    }

    // When the switches to the throne room door preempt their seq, don't include Krystal in the actor
    // list otherwise Krystal will move foward slightly when these switches load back in.
    {
        UseObj_Setup* doubleSwitch;

        doubleSwitch = reasset_map_objects_get(crf, reasset_base_id(0x29E4), NULL);
        doubleSwitch->flags &= ~0x20; // don't include actor 2 in preempt

        doubleSwitch = reasset_map_objects_get(crf, reasset_base_id(0x42850), NULL);
        doubleSwitch->flags &= ~0x20;

        doubleSwitch = reasset_map_objects_get(crf, reasset_base_id(0x4284E), NULL);
        doubleSwitch->flags &= ~0x20;
    }

    // Fix hitlines in the treasure wind lift (to make it next to impossible to clip barrels oob)
    {
        HitsLine* hit;

        hit = reasset_hits_get(crfTrkblk, reasset_base_id(560 - 550), reasset_base_id(0));
        hit->Ax = 435;
        hit->Az = 375;
        hit->Bx = 456;
        hit->Bz = 350;
        hit->heightUnified = 80;
        hit->settingsA = 0x96;

        hit = reasset_hits_get(crfTrkblk, reasset_base_id(560 - 550), reasset_base_id(1));
        hit->Ax = 456;
        hit->Az = 288;
        hit->Bx = 435;
        hit->Bz = 268;
        hit->heightUnified = 80;
        hit->settingsA = 0x96;

        hit = reasset_hits_get(crfTrkblk, reasset_base_id(560 - 550), reasset_base_id(1));
        hit->Ax = 458;

        hit = reasset_hits_get(crfTrkblk, reasset_base_id(560 - 550), reasset_base_id(29));
        hit->Ax = 602;
        hit->Az = 273;

        hit = reasset_hits_get(crfTrkblk, reasset_base_id(560 - 550), reasset_base_id(33));
        hit->Bx = 602;
        hit->Bz = 273;

        hit = reasset_hits_get(crfTrkblk, reasset_base_id(560 - 550), reasset_base_id(32));
        hit->Ax = 462;
        hit->Bx = 462;

        // Increase height of "windlift exit" trigger hitline. In some very specific cases the barrel 
        // can go over it with the shorter vanilla height
        hit = reasset_hits_get(crfTrkblk, reasset_base_id(560 - 550), reasset_base_id(36));
        hit->heightA = 70;
        hit->heightB = 70;
    }

    // Center the "treasure" wind lift (to throne room)
    {
        ObjSetup* treasWindLift = reasset_map_objects_get(crf, reasset_base_id(0x428A7), NULL);
        treasWindLift->x = -3310.0f;
        treasWindLift->z = 320.0f;
    }

    // Disable Kyte's throne room forcefield curve network after her rescued seq plays. Otherwise,
    // she can get stuck in this network's flight group since it's isolated from the rest of the
    // level (she can't route from it to anything else). Normally the seq pulls her far enough away
    // that the closest flight group network isn't this, but the seq also sets a savepoint that
    // when loaded places Kyte closer to this network getting her stuck. 
    {
        CurveSetup* curve;

        curve = reasset_map_objects_get(crf, reasset_base_id(0x31861), NULL);
        curve->type22.usedBit = 0x34F;
        curve = reasset_map_objects_get(crf, reasset_base_id(0x31862), NULL);
        curve->type22.usedBit = 0x34F;
        curve = reasset_map_objects_get(crf, reasset_base_id(0x31863), NULL);
        curve->type22.usedBit = 0x34F;
        curve = reasset_map_objects_get(crf, reasset_base_id(0x31864), NULL);
        curve->type22.usedBit = 0x34F;
        curve = reasset_map_objects_get(crf, reasset_base_id(0x318AC), NULL);
        curve->type22.usedBit = 0x34F;
        curve = reasset_map_objects_get(crf, reasset_base_id(0x42D10), NULL);
        curve->type22.usedBit = 0x34F;
    }

    // Remove collision on the invisible shape above the CRF treasure tunnel pit
    {
        ReAssetID blockID = reasset_base_id(660 - 656);
        u32 blockDataSize;
        u8 *blockData = reasset_blocks_get(crfTreasTrkblk, blockID, &blockDataSize);
        blockData = dinomod_block_decompress(blockData, blockDataSize, &blockDataSize);
        Block *block = (Block*)(blockData + 8);
        BlockShape *shapes = (BlockShape*)((u8*)block + (u32)block->shapes);
        shapes[0].flags |= RENDER_UNK800;
        reasset_blocks_set(crfTreasTrkblk, blockID, REASSET_BASE_NAMESPACE, blockData, blockDataSize);
        recomp_free(blockData);
    }

    // Remove the voxmap line-of-sight check from CFbarrel's lockdata. There's a ton of ways to
    // get a barrel inside of the voxmap making it impossible to pickup.
    {
        ObjDef *cfBarrelObjDef = reasset_objects_get(reasset_base_id(126), NULL);
        ObjDefLockData *cfBarrelLockdata = (ObjDefLockData*)((u8*)cfBarrelObjDef + (u32)cfBarrelObjDef->lockdata);
        cfBarrelLockdata[0].flags &= ~0x20;
    }

    // Fix/adjust fx emitters under the destroyable throne floor
    {
        FXEmit_Setup* fxemit;

        // Make emitters for all 3 damage stages play sfx and have each synchronize a burst of
        // fx with each sound interval rather than playing a stream of fx. Normally the first
        // damage stage doesn't show any visual fx due to being the only one that plays the sound.
        // The first emitter now (correctly) turns off after the floor is damaged, so now all
        // three have sound.
        fxemit = reasset_map_objects_get(crf, reasset_base_id(0x2927), NULL); // stage 0
        fxemit->fxRate = 3; // this is very opinionated, but having the first emitter spawn partfx is a nice visual indicator
        fxemit->interval = 3;
        fxemit = reasset_map_objects_get(crf, reasset_base_id(0x2928), NULL); // stage 1
        fxemit->fxRate = 6;
        fxemit->interval = 2;
        fxemit->intervalSoundID = 0xB8C;
        fxemit = reasset_map_objects_get(crf, reasset_base_id(0x2929), NULL); // stage 2
        fxemit->fxRate = 9;
        fxemit->interval = 1;
        fxemit->intervalSoundID = 0xB8C;
    }

    // Move CFAnimBaby spawns closer to their perches to prevent the perch seqs from fighting over
    // a baby when both perchs try to preempt their seq at the same time. Without this, the baby
    // on the right-most perch won't appear.
    {
        ObjSetup* animBaby;

        animBaby = reasset_map_objects_get(crf, reasset_base_id(0x29F7), NULL);
        animBaby->x = -2880.0f;
        animBaby = reasset_map_objects_get(crf, reasset_base_id(0x29F6), NULL);
        animBaby->x = -3120.0f;
        animBaby = reasset_map_objects_get(crf, reasset_base_id(0x2C66), NULL);
        animBaby->z = 410.0f;
        animBaby = reasset_map_objects_get(crf, reasset_base_id(0x29F5), NULL);
        animBaby->x = -3120.0f;
        animBaby->y = 2181.0f;
        animBaby = reasset_map_objects_get(crf, reasset_base_id(0x29F4), NULL);
        animBaby->x = -2880.0f;
    }

    // Increase size of trigger point in courtyard that toggles the cloud baby objgroup up top
    {
        Trigger_Setup* trigger = reasset_map_objects_get(crf, reasset_base_id(0x31BF3), NULL);
        trigger->sizeX = 160;
    }

    // Add a throne room create point to mark a save point location for completion of the throne room quest
    {
        CurveSetup createPoint = {
            .objId = OBJ_curve,
            .pos = VEC3F(-3128.84f, 2196.0f, 324.128f),
            .unk18 = -1,
            .curveType = 0x15, // create point
            .links = {-1, -1, -1, -1},
            .unk2C = (-M_90_DEGREES) >> 8, // yaw8
            .type15 = {
                .unk34 = 27 // curve ID
            }
        };
        _Static_assert(sizeof(createPoint) >= 0x38, "Create point curve mem too small");
        reasset_map_objects_set(crf, reasset_auto_id(dinomodNs), &createPoint, 0x38);
    }

    // Adjust triggers in courtyard -> race tunnel/ladder area. These changes are to both fix issues where
    // the map layer won't be changed correctly in some cases and to also ensure the duster at the top of
    // the ladder is accessible.
    {
        Trigger_Setup* trigger;

        trigger = reasset_map_objects_get(crf, reasset_base_id(0x32F09), NULL);
        trigger->base.z = 320.216f; // scoot over
        // Make trigger right before the ladder to the race area bigger so the player can't walk around it
        trigger->sizeX = 16;
        // Remove map layer dec command
        bzero(&trigger->commands[0], sizeof(trigger->commands[0]));
        // Move commands from removed trigger 0x32F10 (excluding the layer command)
        trigger->commands[2].condition = CMD_COND_OUT | CMD_COND_RE_EXIT;
        trigger->commands[2].id = TRG_CMD_BITS;
        trigger->commands[2].paramCombined = ((TriggerCommand_Bits_1_Set << 14) | BIT_4BF);

        trigger = reasset_map_objects_get(crfTreasure, reasset_base_id(0x32F14), NULL);
        // Re-enable partially removed layer inc command
        trigger->commands[0].condition = CMD_COND_IN | CMD_COND_RE_ENTER;
        // Add a layer dec command
        trigger->commands[1].condition = CMD_COND_OUT | CMD_COND_RE_EXIT;
        trigger->commands[1].id = TRG_CMD_MAP_LAYER;
        trigger->commands[1].param1 = -1;
        trigger->commands[1].param2 = 0;
        // Move obj group 3 toggle to a trigger in courtyard -> race tunnel
        trigger->commands[2].condition = CMD_COND_OUT | CMD_COND_RE_EXIT;
        trigger->commands[2].id = TRG_CMD_WORLD_ENABLE_OBJ_GROUP;
        trigger->commands[2].param1 = 3;
        trigger->commands[2].param2 = MAP_CLOUDRUNNER_RACETRACK;
        trigger->commands[3].condition = CMD_COND_IN | CMD_COND_RE_ENTER;
        trigger->commands[3].id = TRG_CMD_WORLD_DISABLE_OBJ_GROUP;
        trigger->commands[3].param1 = 3;
        trigger->commands[3].param2 = MAP_CLOUDRUNNER_RACETRACK;

        trigger = reasset_map_objects_get(crfTreasure, reasset_base_id(0x32F17), NULL);
        // Add layer inc command
        trigger->commands[3].condition = CMD_COND_OUT | CMD_COND_RE_EXIT;
        trigger->commands[3].id = TRG_CMD_MAP_LAYER;
        trigger->commands[3].param1 = 0;
        trigger->commands[3].param2 = 0;
    }

    {
        // Sync power room door opening with seq animation
        UseObj_Setup* powerlock = reasset_map_objects_get(crf, reasset_base_id(0x324AF), NULL);
        powerlock->flags |= USEOBJ_SeqControlsUsedBit;

        // Add pre-existing anim objects for the power room crystals. The other patches that change how the power
        // bases preempt require these to existing ahead of time (unlike vanilla where the seq creates them).
        AnimObj_Setup crystal = {
            .base = {
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 70,
                .fadeDistance = 70
            },
            .sequenceIdBitfield = -1,
            .unk1A = -1
        };

        // Red
        crystal.base.objId = OBJ_CFPowerCrystal_Anim1;
        crystal.base.x = -1775.27f;
        crystal.base.y = 1824.0f;
        crystal.base.z = -1043.50f;
        reasset_map_objects_set(crf, reasset_auto_id(dinomodNs), &crystal, sizeof(crystal));

        // Green
        crystal.base.objId = OBJ_CFPowerCrystal_Anim2;
        crystal.base.x = -1549.22f;
        crystal.base.y = 1824.0f;
        crystal.base.z = -1134.05f;
        reasset_map_objects_set(crf, reasset_auto_id(dinomodNs), &crystal, sizeof(crystal));

        // Blue
        crystal.base.objId = OBJ_CFPowerCrystal_Anim3;
        crystal.base.x = -1459.61f;
        crystal.base.y = 1824.0f;
        crystal.base.z = -908.76f;
        reasset_map_objects_set(crf, reasset_auto_id(dinomodNs), &crystal, sizeof(crystal));
    }

    // Update trigger on Galleon dock plank to toggle CRF/GuardClaw music when leaving/entering the Galleon
    {
        Trigger_Setup* trigger = reasset_map_objects_get(crf, reasset_base_id(0x42B61), NULL);
        trigger->commands[2].id = TRG_CMD_MUSIC_ACTION;
        trigger->commands[2].condition = CMD_COND_OUT | CMD_COND_RE_EXIT;
        trigger->commands[2].paramCombined = 16;

        trigger->commands[3].id = TRG_CMD_MUSIC_ACTION;
        trigger->commands[3].condition = CMD_COND_IN | CMD_COND_RE_ENTER;
        trigger->commands[3].paramCombined = 306;
    }

    // Stop Galleon GuardClaw from toggling music, this is handled by a trigger now
    {
        Baddie_Setup* guardClaw = reasset_map_objects_get(crf, reasset_base_id(0x31A34), NULL);
        guardClaw->unk2B |= 0x20; // don't toggle music
    }

    // Stop treasure room GuardClaw from toggling music. Flipping between the two music tracks sounds really
    // awkward around that area and his DLL will not restore the music after he is defeated by the tunnel debris.
    {
        Baddie_Setup* guardClaw = reasset_map_objects_get(crfTreasure, reasset_base_id(0x31B83), NULL);
        guardClaw->unk2B |= 0x20; // don't toggle music
    }

    // Move trigger point that restores envfx when leaving the galleon interior so it actually activates
    // before the camera flips around to view the world (normally the player has to move forward a bit before
    // it will actually activate, leaving the sky blank until then).
    {
        ObjSetup* trigPoint = reasset_map_objects_get(crf, reasset_base_id(0x42778), NULL);
        trigPoint->z = 597.511f;
    }

    // Fix inside light trigger command on the way out of the power room (so inside light is turned off)
    {
        Trigger_Setup* trigger = reasset_map_objects_get(crf, reasset_base_id(0x324A1), NULL);
        trigger->commands[1].param2 = 0;
    }

    // Kill CRF entrance music when going back to MMP
    {
        Trigger_Setup* trigger = reasset_map_objects_get(crf, reasset_base_id(0xA6A), NULL);
        trigger->commands[6].id = TRG_CMD_MUSIC_ACTION;
        trigger->commands[6].condition = CMD_COND_OUT | CMD_COND_RE_EXIT;
        trigger->commands[6].paramCombined = 184;
    }

    // Flip yaw of start node to the Guardian's path to the race area. The guardian adds 180 degrees to all
    // of these values, so they need to be backwards in the actual curve. The other Guardian paths are already like this.
    {
        CurveSetup* curve = reasset_map_objects_get(crf, reasset_base_id(0x30975), NULL);
        curve->unk2C = 0x9A;
    }

    // Add trigger to dungeon exit that correctly toggles the inside light state
    {
        Trigger_Setup trigger = {
            .base = {
                .objId = OBJ_TriggerPlane,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 14,
                .fadeDistance = 0,
                .x = -1585.2f,
                .y = 1866.0f,
                .z = 1087.5f
            },
            .commands = {
                {
                    .condition = CMD_COND_IN | CMD_COND_RE_ENTER,
                    .id = TRG_CMD_TRACK,
                    .param1 = 6, // lightSetInside
                    .param2 = 0
                },
                {
                    .condition = CMD_COND_OUT | CMD_COND_RE_EXIT,
                    .id = TRG_CMD_TRACK,
                    .param1 = 6, // lightSetInside
                    .param2 = 1
                }
            },
            .sizeX = 8,
            .sizeY = 16,
            .sizeZ = 16,
            .rotationX = 0,
            .rotationY = 0,
            .bitFlagID = -1,
            .conditionBitFlagIDs = {-1, -1, -1, -1}
        };

        reasset_map_objects_set(crf, reasset_auto_id(dinomodNs), &trigger, sizeof(trigger));
    }

    // Update trigger in entrance to race area to toggle inside light
    {
        Trigger_Setup* trigger = reasset_map_objects_get(crf, reasset_base_id(0x429C5), NULL);
        trigger->commands[2].id = TRG_CMD_TRACK;
        trigger->commands[2].condition = CMD_COND_IN | CMD_COND_RE_ENTER;
        trigger->commands[2].param1 = 6; // lightSetInside
        trigger->commands[2].param2 = 1;

        trigger->commands[3].id = TRG_CMD_TRACK;
        trigger->commands[3].condition = CMD_COND_OUT | CMD_COND_RE_EXIT;
        trigger->commands[3].param1 = 6; // lightSetInside
        trigger->commands[3].param2 = 0;
    }

    // Shrink one of the triggers in the right-side treasure entrance. It's too big and can be
    // triggered before the treasure doors are open.
    {
        Trigger_Setup* trigger = reasset_map_objects_get(crf, reasset_base_id(0x31D9D), NULL);
        trigger->sizeX = 6;
    }

    // Split out trigger command that sets up the Scales/Queen courtyard cutscene to prevent this bit being re-set
    // if the player re-enters CRF after this cutscene already played. Otherwise, some cutscene objects will appear
    // in the courtyard when they aren't supposed to.
    // TODO: there's more that needs to be done to make CRF "safe" to re-enter, this change might not be the best solution
    {
        Trigger_Setup trigger = {
            .base = {
                .objId = OBJ_TriggerPlane,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 21,
                .fadeDistance = 0,
                .x = 169.1f,
                .y = 1498.58f,
                .z = -201.24f
            },
            .commands = {
                {
                    .condition = CMD_COND_IN | CMD_COND_RE_ENTER,
                    .id = TRG_CMD_BITS,
                    .paramCombined = ((TriggerCommand_Bits_1_Set << 14) | BIT_CRF_Scales_And_Queen_In_Courtyard)
                }
            },
            .sizeX = 17,
            .sizeY = 16,
            .sizeZ = 16,
            .rotationX = 0,
            .rotationY = 7,
            .bitFlagID = -1,
            .conditionBitFlagIDs = {0x4000 | BIT_Played_Seq_0041_Scales_Kills_The_Queen, -1, -1, -1}
        };

        reasset_map_objects_set(crf, reasset_auto_id(dinomodNs), &trigger, sizeof(trigger));

        Trigger_Setup* existingTrigger = reasset_map_objects_get(crf, reasset_base_id(0x2C85), NULL);
        bzero(&existingTrigger->commands[1], sizeof(existingTrigger->commands[1])); // remove bit 0xA2 set
    }

    // Increase size of trigger in CRF entrance so the player can't walk around it (sets Kyte's flight group)
    {
        Trigger_Setup* trigger = reasset_map_objects_get(crf, reasset_base_id(0x31822), NULL);
        trigger->sizeX = 16;
    }

    // Remove incorrect flight group commands on CRF entrance trigger (these try to set groups 2/3 which don't exist here,
    // preventing Kyte from entering the stairwell group set by another nearby trigger).
    {
        Trigger_Setup* trigger = reasset_map_objects_get(crf, reasset_base_id(0x3CA), NULL);
        bzero(&trigger->commands[2], sizeof(trigger->commands[2]));
        bzero(&trigger->commands[3], sizeof(trigger->commands[3]));
    }

    // Fix load flag of CRF entrance stairwell stealth region effectbox (so it's actually loaded when the player stands there)
    {
        ObjSetup* effectbox = reasset_map_objects_get(crf, reasset_base_id(0x8CF), NULL);
        effectbox->loadFlags = OBJSETUP_LOAD_MAIN;
    }
}

static void crf_race_modifications(void) {
    ReAssetID crfRace = reasset_base_id(MAP_CLOUDRUNNER_RACETRACK);

    // Let CRSharpClaw seqs replay so that if the race area unloads, when the player returns the
    // SharpClaw will actually mount the bikes and re-enter the race. Otherwise, the race will
    // not be able to be completed. The player *should* be prevented from leaving the area and
    // unloading it, but this is a good failsafe just in case. 
    {
        SeqObj_Setup* seqObj;

        seqObj = reasset_map_objects_get(crfRace, reasset_base_id(0x30C9C), NULL);
        seqObj->replayStartTime = 280;
        seqObj->replayActorMask = 0xFF;
        seqObj->playbackOptions |= SEQOBJ_OPTIONS_HasReplayActorMask | SEQOBJ_OPTIONS_AutoHasPlayed_Set_After_Sequence;

        seqObj = reasset_map_objects_get(crfRace, reasset_base_id(0x30C1F), NULL);
        seqObj->replayStartTime = 2350;
        seqObj->replayActorMask = 0x1D1;
        seqObj->playbackOptions |= SEQOBJ_OPTIONS_HasReplayActorMask;
    }

    // Add two trigger planes to fail the race if the player tries to leave the area after the race starts
    {
        Trigger_Setup rtrigger = {
            .base = {
                .objId = OBJ_TriggerPlane,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 14,
                .fadeDistance = 0,
                .x = -35.721f,
                .y = 1304.837f,
                .z = 221.671f
            },
            .commands = {
                {
                    .condition = CMD_COND_IN | CMD_COND_RE_ENTER,
                    .id = TRG_CMD_BITS,
                    .paramCombined = ((TriggerCommand_Bits_1_Set << 14) | BIT_Play_Seq_02AA_CF_Lose_Race)
                }
            },
            .sizeX = 7,
            .sizeY = 16,
            .sizeZ = 16,
            .rotationX = 0,
            .rotationY = 0,
            .bitFlagID = -1,
            .conditionBitFlagIDs = {BIT_CF_Race_Started, -1, -1, -1}
        };

        reasset_map_objects_set(crfRace, reasset_auto_id(dinomodNs), &rtrigger, sizeof(rtrigger));

        Trigger_Setup ltrigger = {
            .base = {
                .objId = OBJ_TriggerPlane,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 14,
                .fadeDistance = 0,
                .x = -32.991f,
                .y = 1280.0f,
                .z = 420.347f
            },
            .commands = {
                {
                    .condition = CMD_COND_IN | CMD_COND_RE_ENTER,
                    .id = TRG_CMD_BITS,
                    .paramCombined = ((TriggerCommand_Bits_1_Set << 14) | BIT_Play_Seq_02AA_CF_Lose_Race)
                }
            },
            .sizeX = 12,
            .sizeY = 16,
            .sizeZ = 16,
            .rotationX = 0,
            .rotationY = 96,
            .bitFlagID = -1,
            .conditionBitFlagIDs = {BIT_CF_Race_Started, -1, -1, -1}
        };

        reasset_map_objects_set(crfRace, reasset_auto_id(dinomodNs), &ltrigger, sizeof(ltrigger));
    }

    // Split guardian reminder trigger into two triggers so the talkseq is started when the player is
    // closer to the guardian. Otherwise, the player might be so far away that the camera clips out
    // of bounds and the dialog is super quiet.
    {
        Trigger_Setup trigger = {
            .base = {
                .objId = OBJ_TriggerPlane,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 21,
                .fadeDistance = 0,
                .x = -89.569f,
                .y = 1285.7f,
                .z = 322.625f
            },
            .commands = {
                {
                    .condition = CMD_COND_IN | CMD_COND_RE_ENTER,
                    .id = TRG_CMD_BITS,
                    .paramCombined = ((TriggerCommand_Bits_1_Set << 14) | BIT_CRF_Race_Guardian_Reminder)
                }
            },
            .sizeX = 17,
            .sizeY = 16,
            .sizeZ = 16,
            .rotationX = 0,
            .rotationY = 48,
            .bitFlagID = -1,
            .conditionBitFlagIDs = {BIT_CF_Race_Started, -1, -1, -1}
        };

        reasset_map_objects_set(crfRace, reasset_auto_id(dinomodNs), &trigger, sizeof(trigger));

        Trigger_Setup* existingTrigger = reasset_map_objects_get(crfRace, reasset_base_id(0x30C36), NULL);
        existingTrigger->conditionBitFlagIDs[0] = BIT_Play_Seq_02A9_CF_Race_End;
    }

    // Split obj group triggers so that we can exclude the SharpClaw group after the race has ended but before the
    // SpellStone has been activated (which disables the other obj group triggers)
    {
        Trigger_Setup newLeftTrigger = {
            .base = {
                .objId = OBJ_TriggerPlane,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 14,
                .fadeDistance = 0,
                .x = -19.582f,
                .y = 1292.57f,
                .z = 440.082f
            },
            .commands = {
                {
                    .condition = CMD_COND_OUT | CMD_COND_RE_EXIT,
                    .id = TRG_CMD_ENABLE_OBJ_GROUP,
                    .param2 = 2
                }
            },
            .sizeX = 14,
            .sizeY = 16,
            .sizeZ = 16,
            .rotationX = 0,
            .rotationY = 32,
            .bitFlagID = -1,
            .conditionBitFlagIDs = {0x4000 | BIT_Play_Seq_02A9_CF_Race_End, -1, -1, -1} // if race hasn't ended
        };

        reasset_map_objects_set(crfRace, reasset_auto_id(dinomodNs), &newLeftTrigger, sizeof(newLeftTrigger));

        Trigger_Setup* existingLeftTrigger = reasset_map_objects_get(crfRace, reasset_base_id(0x30D16), NULL);
        existingLeftTrigger->commands[1].id = 0;
        existingLeftTrigger->commands[1].condition = 0;
        existingLeftTrigger->commands[1].paramCombined = 0;

        Trigger_Setup newRightTrigger = {
            .base = {
                .objId = OBJ_TriggerPlane,
                .loadFlags = OBJSETUP_LOAD_MAIN,
                .fadeFlags = OBJSETUP_FADE_CAMERA,
                .loadDistance = 14,
                .fadeDistance = 0,
                .x = -35.721f,
                .y = 1304.837f,
                .z = 201.671f
            },
            .commands = {
                {
                    .condition = CMD_COND_OUT | CMD_COND_RE_EXIT,
                    .id = TRG_CMD_ENABLE_OBJ_GROUP,
                    .param2 = 2
                }
            },
            .sizeX = 7,
            .sizeY = 16,
            .sizeZ = 16,
            .rotationX = 0,
            .rotationY = 0,
            .bitFlagID = -1,
            .conditionBitFlagIDs = {0x4000 | BIT_Play_Seq_02A9_CF_Race_End, -1, -1, -1} // if race hasn't ended
        };

        reasset_map_objects_set(crfRace, reasset_auto_id(dinomodNs), &newRightTrigger, sizeof(newRightTrigger));

        Trigger_Setup* existingRightTrigger = reasset_map_objects_get(crfRace, reasset_base_id(0x30C93), NULL);
        bzero(&existingRightTrigger->commands[3], sizeof(existingRightTrigger->commands[3]));
        // Also remove the incorrect obj group 3 enable
        bzero(&existingRightTrigger->commands[1], sizeof(existingRightTrigger->commands[1]));
    }

    // Don't touch obj group 3 on the way up the ladder. The toggle for this was moved to the tunnel to the courtyard
    // so that the duster at the top of the ladder is actually accessible.
    {
        Trigger_Setup* trigger = reasset_map_objects_get(crfRace, reasset_base_id(0x30E8C), NULL);
        bzero(&trigger->commands[4], sizeof(trigger->commands[4]));
        bzero(&trigger->commands[5], sizeof(trigger->commands[5]));
    }

    // Remove problematic triggers in the courtyard -> race tunnel. The race map can unload before these triggers are
    // hit due to them being so far away from the main map and the way block vis is setup around that area. The commands
    // from these trigger have been moved to other nearby triggers.
    reasset_map_objects_delete(crfRace, reasset_base_id(0x32F0F));
    reasset_map_objects_delete(crfRace, reasset_base_id(0x32F10));
}

static void inside_galleon_modifications(void) {
    ReAssetID crfGalleon = reasset_base_id(MAP_INSIDE_GALLEON);

    // A bunch of Kyte curves inside the Galleon require bit 0 to be set for them to 
    // be considered enabled. Use of this bit is pretty much always a mistake and never
    // ends up being set in practice. This prevents Kyte from switching flight groups
    // in the Galleon. Set the enable bit to -1 so each curve is always available.
    {
        CurveSetup* curve;

        curve = reasset_map_objects_get(crfGalleon, reasset_base_id(0x31A3E), NULL);
        curve->type22.activeBit = NO_GAMEBIT;
        curve = reasset_map_objects_get(crfGalleon, reasset_base_id(0x31A3F), NULL);
        curve->type22.activeBit = NO_GAMEBIT;
        curve = reasset_map_objects_get(crfGalleon, reasset_base_id(0x31A40), NULL);
        curve->type22.activeBit = NO_GAMEBIT;
        curve = reasset_map_objects_get(crfGalleon, reasset_base_id(0x31A46), NULL);
        curve->type22.activeBit = NO_GAMEBIT;
        curve = reasset_map_objects_get(crfGalleon, reasset_base_id(0x31A4A), NULL);
        curve->type22.activeBit = NO_GAMEBIT;
        curve = reasset_map_objects_get(crfGalleon, reasset_base_id(0x31A4C), NULL);
        curve->type22.activeBit = NO_GAMEBIT;
    }
}

static void blackwater_canyon_modifications(void) {
    //Update the ShadowHunter model to use rustyspottedcat's custom textures
    {
        /*  
            Model and Tex1 changes:
            TEX1/3665 is now used by the eyelid material
            TEX1/3666 is left as a placeholder for a future pupil material
            TEX1/3667 is now used by the back-of-head material
            TEX1/3668 is now used by the tail material
            TEX1/3669 is now used by the thigh material

            Thigh vertices' UVs have been updated to account for the change in texture dimensions (44x44 -> 32x64)
            Eyelid vertices' UVs have been updated to account for the change in texture dimensions (64x32 -> 32x64)
        */
        MODELS_REPLACE_BASE(136, models_shadowhunter);
    }
}

REASSET_ON_SET_LOW_PRIORITY void dinomod_reasset_on_set(void) {
    custom_objects();
    custom_dlls();

    walled_city_additions();
    warlock_mountain_platform_additions();
    swapstone_hollow_additions();
    swapstone_hollow_well_additions();
    //golden_plains_fuel_additions();
    diamond_bay_additions();
}

/** Fixes problems in the seqJoint jointID mapping for each of Sabre's models */
static void sabre_seqjoints_patch(void) {
    ReAssetID objectIndex;
    ObjDef* objDef;
    u8* seqJointDef;

    //Get OBJECTS.bin entry
    {
        reasset_object_indices_get(
            reasset_base_id(0), 
            &objectIndex
        );

        objDef = reasset_objects_get(objectIndex, NULL);
        if (!objDef) {
            return;
        }
    }

    if ((u32)objDef->pSequenceBones == 0) {
        return;
    }

    seqJointDef = (u8*)((u32)objDef + (u32)objDef->pSequenceBones);

    //Iterate over the seqJointDefs, and tweak relevant seqJointIDs' model jointIDs
    for (u32 i = 0, seqJointID; i < objDef->numSequenceBones; i++) {
        seqJointID = seqJointDef[0];
        seqJointDef++; 

        switch (seqJointID) {
        case 1: //Jaw seqJoint
            seqJointDef[0] = 0x13; //gameplay model
            break;
        case 4: //Ear R seqJoint
            seqJointDef[0] = 0x12; //gameplay model
            seqJointDef[1] = 0x12; //cutscene model
            break;
        case 5: //Ear L seqJoint
            seqJointDef[0] = 0x11; //gameplay model
            seqJointDef[1] = 0x13; //cutscene model
            break;
        }

        seqJointDef += objDef->numModels;
    }
}

REASSET_ON_MODIFY_LOW_PRIORITY void dinomod_reasset_on_modify(void) {
    music_actions_patch();
    sabre_seqjoints_patch();
    collectables_animobj_patch();
    cmdmenu_icons_patch();
    purple_mushroom_patch();
    vampire_bat_patch();
    warp_point_patch();
    bwlog_patch();

    warlock_mountain_platform_modifications();
    warlock_mountain_modifications();
    nw_modifications();
    swapstone_hollow_modifications();
    swapstone_hollow_well_modifications();
    swapstone_circle_modifications();
    cc_lightfoot_patch();
    cape_claw_modifications();
    discovery_falls_modifications();
    discovery_falls_hit_edits();
    darkice_mines_modifications();
    diamond_bay_modifications();
    dfp_modifications();
    vfp_modifications();
    moon_mountain_pass_modifications();
    golden_plains_modifications();
    // golden_plains_fuel_modifications();
    walled_city_modifications();
    add_wctrex_hit_spheres();
    blackwater_canyon_modifications();
    dragon_rock_upper_modifications();
    dragon_rock_bottom_modifications();
    dfsh_modifications();
    mmsh_modifications();
    ecsh_modifications();
    ccsh_modifications();
    wgsh_modifications();
    gpsh_modifications();
    nwsh_modifications();
    crf_modifications();
    crf_race_modifications();
    inside_galleon_modifications();
    shrine_fxemit_modifications();
}

REASSET_ON_RESOLVE void dinomod_reasset_on_resolve(void) {
    ReAssetResolveMap objIndexResolveMap = reasset_object_indices_get_resolve_map();
    OBJ_SHbarrel = reasset_resolve_map_lookup(objIndexResolveMap, shBarrelIndexID);
    OBJ_SHbarrelcreator = reasset_resolve_map_lookup(objIndexResolveMap, shBarrelcreatorIndexID);
    OBJ_WCDialProjectileSwitch = reasset_resolve_map_lookup(objIndexResolveMap, wcDialProjectileSwitchIndexID);
    OBJ_LODAnimator = reasset_resolve_map_lookup(objIndexResolveMap, lodAnimatorIndexID);

    walled_city_resolve();
    swapstone_hollow_resolve();
}

#include "ice_sokoban_reception_scene.h"

/**
 * Header Child Day (Default)
*/
SceneCmd ice_sokoban_reception_scene_header00[] = {
    SCENE_CMD_COL_HEADER(&ice_sokoban_reception_scene_collisionHeader),
    SCENE_CMD_ROOM_LIST(1, ice_sokoban_reception_scene_roomList),
    SCENE_CMD_SOUND_SETTINGS(0x00, 0x13, NA_BGM_ZORA_DOMAIN),
    SCENE_CMD_MISC_SETTINGS(0x00, 0x00),
    SCENE_CMD_SPECIAL_FILES(0x00, OBJECT_GAMEPLAY_DANGEON_KEEP),
    SCENE_CMD_SKYBOX_SETTINGS(0x1D, 0x01, LIGHT_MODE_SETTINGS),
    SCENE_CMD_ENV_LIGHT_SETTINGS(1, ice_sokoban_reception_scene_header00_lightSettings),
    SCENE_CMD_TRANSITION_ACTOR_LIST(1, ice_sokoban_reception_scene_header00_transitionActors),
    SCENE_CMD_SPAWN_LIST(ice_sokoban_reception_scene_header00_entranceList),
    SCENE_CMD_PLAYER_ENTRY_LIST(2, ice_sokoban_reception_scene_header00_playerEntryList),
    SCENE_CMD_EXIT_LIST(ice_sokoban_reception_scene_header00_exitList),
    SCENE_CMD_END(),
};

RomFile ice_sokoban_reception_scene_roomList[] = {
    { (uintptr_t)_ice_sokoban_reception_room_0SegmentRomStart, (uintptr_t)_ice_sokoban_reception_room_0SegmentRomEnd },
};

ActorEntry ice_sokoban_reception_scene_header00_playerEntryList[] = {
    // Link / Spawn point
    {
        /* Actor ID   */ ACTOR_PLAYER,
        /* Position   */ { 0, -120, 120 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(180.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ (0x0E00 | ((0xFF & 0x00FF)))
    },
    // Link / Spawn point
    {
        /* Actor ID   */ ACTOR_PLAYER,
        /* Position   */ { 0, -120, -360 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ (0x0E00 | ((0xFF & 0x00FF)))
    },
};

Spawn ice_sokoban_reception_scene_header00_entranceList[] = {
    // { Spawn Actor List Index, Room Index }
    { 0, 0 },
    { 1, 0 },
};

TransitionActorEntry ice_sokoban_reception_scene_header00_transitionActors[] = {
    // Lifting Wooden Door
    {
        /* Room & Cam Index (Front, Back) */ { 0, 0x00, 0, 0x00 },
        /* Actor ID                       */ ACTOR_DOOR_SHUTTER,
        /* Position                       */ { 0, -120, -380 },
        /* Rotation Y                     */ DEG_TO_BINANG(0.000),
        /* Parameters                     */ 0x0
    },
};

s16 ice_sokoban_reception_scene_header00_exitList[1] = {
    ENTR_ICE_SOKOBAN_TEST_0,
};

EnvLightSettings ice_sokoban_reception_scene_header00_lightSettings[1] = {
    // Indoor No. 1
    {
        {   143,   110,   130 },   // Ambient Color
        {    73,   -73,    73 },   // Diffuse0 Direction
        {   219,   204,   194 },   // Diffuse0 Color
        {   -73,    73,   -73 },   // Diffuse1 Direction
        {    79,    79,   133 },   // Diffuse1 Color
        {   196,   182,   175 },   // Fog Color
        BLEND_RATE_AND_FOG_NEAR(1, 993), // Blend Rate & Fog Near
        12800,                     // Fog Far
    },
};

BgCamInfo ice_sokoban_reception_scene_bgCamInfo[] = {
    { CAM_SET_NORMAL0, 0, NULL },
};

SurfaceType ice_sokoban_reception_scene_polygonTypes[4] = {
    { SURFACETYPE0(0, 0, 0x00, 0, 0x00, 0x00, 0, 0), SURFACETYPE1(0x00, 0x00, 0, 0, 0, 0, 0, 0) },
    { SURFACETYPE0(0, 0, 0x00, 0, 0x00, 0x00, 0, 0), SURFACETYPE1(0x00, 0x00, 0, 0, 0, 0, 0, 0) },
    { SURFACETYPE0(0, 0, 0x00, 0, 0x00, 0x00, 0, 0), SURFACETYPE1(0x08, 0x00, 0, 37, 0, 0, 0, 0) },
    { SURFACETYPE0(0, 1, 0x00, 0, 0x00, 0x00, 0, 0), SURFACETYPE1(0x0C, 0x00, 0, 0, 0, 0, 0, 0) },
};

Vec3s ice_sokoban_reception_scene_vertices[24] = {
    {    -60,   -170,   -360 },
    {    -60,     30,   -360 },
    {    -60,     30,   -400 },
    {    -60,   -170,   -400 },
    {     60,     30,   -400 },
    {     60,   -170,   -400 },
    {     60,     30,   -360 },
    {     60,   -170,   -360 },
    {     30,    -20,   -360 },
    {    -30,    -20,   -360 },
    {    -30,    -20,   -380 },
    {     30,    -20,   -380 },
    {     30,   -120,   -380 },
    {    -30,   -120,   -380 },
    {    -30,   -120,   -360 },
    {     30,   -120,   -360 },
    {    -60,   -120,   -360 },
    {     60,   -120,   -360 },
    {     60,   -120,   -480 },
    {    -60,   -120,   -480 },
    {   -120,   -120,    120 },
    {    840,   -120,    120 },
    {    840,   -120,   -360 },
    {   -120,   -120,   -360 },
};

CollisionPoly ice_sokoban_reception_scene_polygons[24] = {
    { 0, COLPOLY_VTX(0, COLPOLY_IGNORE_NONE), COLPOLY_VTX(1, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(2), { COLPOLY_SNORMAL(-1.0), COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(0.0) }, -60 },
    { 0, COLPOLY_VTX(0, COLPOLY_IGNORE_NONE), COLPOLY_VTX(2, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(3), { COLPOLY_SNORMAL(-1.0), COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(0.0) }, -60 },
    { 0, COLPOLY_VTX(3, COLPOLY_IGNORE_NONE), COLPOLY_VTX(2, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(4), { COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(7.549790126404332e-08), COLPOLY_SNORMAL(-1.0) }, -400 },
    { 0, COLPOLY_VTX(3, COLPOLY_IGNORE_NONE), COLPOLY_VTX(4, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(5), { COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(7.549790126404332e-08), COLPOLY_SNORMAL(-1.0) }, -400 },
    { 0, COLPOLY_VTX(5, COLPOLY_IGNORE_NONE), COLPOLY_VTX(4, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(6), { COLPOLY_SNORMAL(1.0), COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(0.0) }, -60 },
    { 0, COLPOLY_VTX(5, COLPOLY_IGNORE_NONE), COLPOLY_VTX(6, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(7), { COLPOLY_SNORMAL(1.0), COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(0.0) }, -60 },
    { 0, COLPOLY_VTX(7, COLPOLY_IGNORE_NONE), COLPOLY_VTX(6, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(1), { COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(-7.549790126404332e-08), COLPOLY_SNORMAL(1.0) }, 360 },
    { 0, COLPOLY_VTX(7, COLPOLY_IGNORE_NONE), COLPOLY_VTX(1, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(0), { COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(-7.549790126404332e-08), COLPOLY_SNORMAL(1.0) }, 360 },
    { 0, COLPOLY_VTX(3, COLPOLY_IGNORE_NONE), COLPOLY_VTX(5, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(7), { COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(-1.0), COLPOLY_SNORMAL(-7.549790126404332e-08) }, -170 },
    { 0, COLPOLY_VTX(3, COLPOLY_IGNORE_NONE), COLPOLY_VTX(7, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(0), { COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(-1.0), COLPOLY_SNORMAL(-7.549790126404332e-08) }, -170 },
    { 0, COLPOLY_VTX(4, COLPOLY_IGNORE_NONE), COLPOLY_VTX(2, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(1), { COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(1.0), COLPOLY_SNORMAL(7.549790126404332e-08) }, -30 },
    { 0, COLPOLY_VTX(4, COLPOLY_IGNORE_NONE), COLPOLY_VTX(1, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(6), { COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(1.0), COLPOLY_SNORMAL(7.549790126404332e-08) }, -30 },
    { 1, COLPOLY_VTX(8, COLPOLY_IGNORE_NONE), COLPOLY_VTX(9, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(10), { COLPOLY_SNORMAL(-2.710505623064733e-22), COLPOLY_SNORMAL(-1.0), COLPOLY_SNORMAL(-7.549790126404332e-08) }, -20 },
    { 1, COLPOLY_VTX(8, COLPOLY_IGNORE_NONE), COLPOLY_VTX(10, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(11), { COLPOLY_SNORMAL(-2.710505623064733e-22), COLPOLY_SNORMAL(-1.0), COLPOLY_SNORMAL(-7.549790126404332e-08) }, -20 },
    { 1, COLPOLY_VTX(12, COLPOLY_IGNORE_NONE), COLPOLY_VTX(15, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(11), { COLPOLY_SNORMAL(-1.0), COLPOLY_SNORMAL(-3.3001182895339015e-15), COLPOLY_SNORMAL(4.371138828673793e-08) }, 30 },
    { 1, COLPOLY_VTX(15, COLPOLY_IGNORE_NONE), COLPOLY_VTX(8, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(11), { COLPOLY_SNORMAL(-1.0), COLPOLY_SNORMAL(-3.3001182895339015e-15), COLPOLY_SNORMAL(4.371138828673793e-08) }, 30 },
    { 1, COLPOLY_VTX(13, COLPOLY_IGNORE_NONE), COLPOLY_VTX(10, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(9), { COLPOLY_SNORMAL(1.0), COLPOLY_SNORMAL(3.3001182895339015e-15), COLPOLY_SNORMAL(-4.371138828673793e-08) }, 30 },
    { 1, COLPOLY_VTX(13, COLPOLY_IGNORE_NONE), COLPOLY_VTX(9, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(14), { COLPOLY_SNORMAL(1.0), COLPOLY_SNORMAL(3.3001182895339015e-15), COLPOLY_SNORMAL(-4.371138828673793e-08) }, 30 },
    { 2, COLPOLY_VTX(12, COLPOLY_IGNORE_NONE), COLPOLY_VTX(13, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(14), { COLPOLY_SNORMAL(2.710505623064733e-22), COLPOLY_SNORMAL(1.0), COLPOLY_SNORMAL(7.549790126404332e-08) }, 120 },
    { 2, COLPOLY_VTX(12, COLPOLY_IGNORE_NONE), COLPOLY_VTX(14, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(15), { COLPOLY_SNORMAL(2.710505623064733e-22), COLPOLY_SNORMAL(1.0), COLPOLY_SNORMAL(7.549790126404332e-08) }, 120 },
    { 2, COLPOLY_VTX(20, COLPOLY_IGNORE_NONE), COLPOLY_VTX(21, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(22), { COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(1.0), COLPOLY_SNORMAL(7.549790126404332e-08) }, 120 },
    { 2, COLPOLY_VTX(20, COLPOLY_IGNORE_NONE), COLPOLY_VTX(22, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(23), { COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(1.0), COLPOLY_SNORMAL(7.549790126404332e-08) }, 120 },
    { 3, COLPOLY_VTX(16, COLPOLY_IGNORE_NONE), COLPOLY_VTX(17, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(18), { COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(1.0), COLPOLY_SNORMAL(7.549790126404332e-08) }, 120 },
    { 3, COLPOLY_VTX(16, COLPOLY_IGNORE_NONE), COLPOLY_VTX(18, COLPOLY_IGNORE_NONE), COLPOLY_VTX_INDEX(19), { COLPOLY_SNORMAL(0.0), COLPOLY_SNORMAL(1.0), COLPOLY_SNORMAL(7.549790126404332e-08) }, 120 },
};

CollisionHeader ice_sokoban_reception_scene_collisionHeader = {
    { -120, -170, -480 },
    { 840, 30, 120 },
    ARRAY_COUNT(ice_sokoban_reception_scene_vertices), ice_sokoban_reception_scene_vertices,
    ARRAY_COUNT(ice_sokoban_reception_scene_polygons), ice_sokoban_reception_scene_polygons,
    ice_sokoban_reception_scene_polygonTypes,
    ice_sokoban_reception_scene_bgCamInfo,
    0, NULL
};


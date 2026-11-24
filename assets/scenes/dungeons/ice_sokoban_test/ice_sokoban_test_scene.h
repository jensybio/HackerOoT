#ifndef ICE_SOKOBAN_TEST_SCENE_H
#define ICE_SOKOBAN_TEST_SCENE_H

#include "ultra64.h"
#include "romfile.h"
#include "array_count.h"
#include "sequence.h"
#include "actor_profile.h"
#include "bgcheck.h"
#include "camera.h"
#include "cutscene.h"
#include "cutscene_commands.h"
#include "environment.h"
#include "z_math.h"
#include "object.h"
#include "ocarina.h"
#include "path.h"
#include "player.h"
#include "room.h"
#include "scene.h"
#include "event_manager.h"
#include "animated_materials.h"
#include "save.h"

// For older decomp versions
#ifndef SCENE_CMD_PLAYER_ENTRY_LIST
#define SCENE_CMD_PLAYER_ENTRY_LIST(length, playerEntryList) \
    { SCENE_CMD_ID_SPAWN_LIST, length, CMD_PTR(playerEntryList) }
#undef SCENE_CMD_SPAWN_LIST
#define SCENE_CMD_SPAWN_LIST(spawnList) \
    { SCENE_CMD_ID_ENTRANCE_LIST, 0, CMD_PTR(spawnList) }
#endif

#ifndef BLEND_RATE_AND_FOG_NEAR
#define BLEND_RATE_AND_FOG_NEAR(blendRate, fogNear) (s16)((((blendRate) / 4) << 10) | (fogNear))
#endif

extern SceneCmd ice_sokoban_test_scene_header00[];
extern RomFile ice_sokoban_test_scene_roomList[];
extern u8 _ice_sokoban_test_room_0SegmentRomStart[];
extern u8 _ice_sokoban_test_room_0SegmentRomEnd[];
extern u8 _ice_sokoban_test_room_1SegmentRomStart[];
extern u8 _ice_sokoban_test_room_1SegmentRomEnd[];
extern ActorEntry ice_sokoban_test_scene_header00_playerEntryList[];
extern Spawn ice_sokoban_test_scene_header00_entranceList[];
extern TransitionActorEntry ice_sokoban_test_scene_header00_transitionActors[];
extern EnvLightSettings ice_sokoban_test_scene_header00_lightSettings[1];
extern BgCamInfo ice_sokoban_test_scene_bgCamInfo[];
extern SurfaceType ice_sokoban_test_scene_polygonTypes[6];
extern Vec3s ice_sokoban_test_scene_vertices[84];
extern CollisionPoly ice_sokoban_test_scene_polygons[128];
extern CollisionHeader ice_sokoban_test_scene_collisionHeader;
extern Gfx mat_ice_sokoban_test_room_0_dl_f3dlite_material_008_layerOpaque[];
extern Gfx mat_ice_sokoban_test_room_0_dl_f3dlite_material_006_layerOpaque[];
extern Gfx mat_ice_sokoban_test_room_0_dl_f3dlite_material_009_layerOpaque[];
extern Gfx mat_ice_sokoban_test_room_0_dl_f3dlite_material_007_layerOpaque[];
extern SceneCmd ice_sokoban_test_room_0_header00[];
extern s16 ice_sokoban_test_room_0_header00_objectList[];
extern ActorEntry ice_sokoban_test_room_0_header00_actorList[];
extern Gfx ice_sokoban_test_room_0_shapeHeader_entry_0_opaque[];
extern Vtx ice_sokoban_test_room_0_dl_Ceiling_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_test_room_0_dl_Ceiling_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_test_room_0_dl_Ceiling_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque_vtx_0[46];
extern Gfx ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_test_room_0_dl_Door_wall_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_test_room_0_dl_Door_wall_mesh_layer_Opaque_vtx_0[12];
extern Gfx ice_sokoban_test_room_0_dl_Door_wall_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_test_room_0_dl_Wall_east_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_test_room_0_dl_Wall_east_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_test_room_0_dl_Wall_east_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_test_room_0_dl_Wall_south_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_test_room_0_dl_Wall_south_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_test_room_0_dl_Wall_south_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_test_room_0_dl_Wall_west_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_test_room_0_dl_Wall_west_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_test_room_0_dl_Wall_west_mesh_layer_Opaque_tri_0[];
extern Gfx ice_sokoban_test_room_0_dl_Ceiling_mesh_layer_Opaque[];
extern Gfx ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque[];
extern Gfx ice_sokoban_test_room_0_dl_Door_wall_mesh_layer_Opaque[];
extern Gfx ice_sokoban_test_room_0_dl_Wall_east_mesh_layer_Opaque[];
extern Gfx ice_sokoban_test_room_0_dl_Wall_south_mesh_layer_Opaque[];
extern Gfx ice_sokoban_test_room_0_dl_Wall_west_mesh_layer_Opaque[];
extern RoomShapeNormal ice_sokoban_test_room_0_shapeHeader;
extern RoomShapeDListsEntry ice_sokoban_test_room_0_shapeDListsEntry[1];
extern SceneCmd ice_sokoban_test_room_1_header00[];
extern s16 ice_sokoban_test_room_1_header00_objectList[];
extern ActorEntry ice_sokoban_test_room_1_header00_actorList[];
extern Gfx ice_sokoban_test_room_1_shapeHeader_entry_0_opaque[];
extern Vtx ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_vtx_0[46];
extern Gfx ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque_vtx_0[12];
extern Gfx ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_test_room_1_dl_Wall_west_001_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_test_room_1_dl_Wall_west_001_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_test_room_1_dl_Wall_west_001_mesh_layer_Opaque_tri_0[];
extern Gfx ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque[];
extern Gfx ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque[];
extern Gfx ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque[];
extern Gfx ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque[];
extern Gfx ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque[];
extern Gfx ice_sokoban_test_room_1_dl_Wall_west_001_mesh_layer_Opaque[];
extern RoomShapeNormal ice_sokoban_test_room_1_shapeHeader;
extern RoomShapeDListsEntry ice_sokoban_test_room_1_shapeDListsEntry[1];

#endif

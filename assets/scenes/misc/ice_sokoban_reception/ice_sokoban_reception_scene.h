#ifndef ICE_SOKOBAN_RECEPTION_SCENE_H
#define ICE_SOKOBAN_RECEPTION_SCENE_H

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
#include "skybox.h"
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

extern SceneCmd ice_sokoban_reception_scene_header00[];
extern RomFile ice_sokoban_reception_scene_roomList[];
extern u8 _ice_sokoban_reception_room_0SegmentRomStart[];
extern u8 _ice_sokoban_reception_room_0SegmentRomEnd[];
extern ActorEntry ice_sokoban_reception_scene_header00_playerEntryList[];
extern Spawn ice_sokoban_reception_scene_header00_entranceList[];
extern TransitionActorEntry ice_sokoban_reception_scene_header00_transitionActors[];
extern s16 ice_sokoban_reception_scene_header00_exitList[1];
extern EnvLightSettings ice_sokoban_reception_scene_header00_lightSettings[1];
extern BgCamInfo ice_sokoban_reception_scene_bgCamInfo[];
extern SurfaceType ice_sokoban_reception_scene_polygonTypes[4];
extern Vec3s ice_sokoban_reception_scene_vertices[24];
extern CollisionPoly ice_sokoban_reception_scene_polygons[24];
extern CollisionHeader ice_sokoban_reception_scene_collisionHeader;
extern SceneCmd ice_sokoban_reception_room_0_header00[];
extern s16 ice_sokoban_reception_room_0_header00_objectList[];
extern ActorEntry ice_sokoban_reception_room_0_header00_actorList[];
extern Gfx ice_sokoban_reception_room_0_shapeHeader_entry_0_opaque[];
extern u64 ice_sokoban_reception_room_0_dl_ice_doukutu_room_1_00007120_Tex_rgba16_ci8[];
extern u64 ice_sokoban_reception_room_0_dl_ice_doukutu_room_1_00007120_Tex_rgba16_pal_rgba16[];
extern u64 ice_sokoban_reception_room_0_dl_ice_doukutu_scene_0000FC10_Tex_i8_i8[];
extern Vtx ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_reception_room_0_dl_Exit_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_reception_room_0_dl_Exit_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_reception_room_0_dl_Exit_mesh_layer_Opaque_tri_0[];
extern Vtx ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_vtx_cull[8];
extern Vtx ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_vtx_0[4];
extern Gfx ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_tri_0[];
extern Gfx mat_ice_sokoban_reception_room_0_dl_Ledge_layerOpaque[];
extern Gfx mat_ice_sokoban_reception_room_0_dl_Walking_floor_layerOpaque[];
extern Gfx mat_ice_sokoban_reception_room_0_dl_exit_trials_01_10_layerOpaque[];
extern Gfx ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque[];
extern Gfx ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque[];
extern Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque[];
extern Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque[];
extern Gfx ice_sokoban_reception_room_0_dl_Exit_mesh_layer_Opaque[];
extern Gfx ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque[];
extern RoomShapeNormal ice_sokoban_reception_room_0_shapeHeader;
extern RoomShapeDListsEntry ice_sokoban_reception_room_0_shapeDListsEntry[1];

#endif

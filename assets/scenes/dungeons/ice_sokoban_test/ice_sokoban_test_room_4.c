#include "ice_sokoban_test_scene.h"

/**
 * Header Child Day (Default)
*/
#define LENGTH_ICE_SOKOBAN_TEST_ROOM_4_HEADER00_ACTORLIST 3
SceneCmd ice_sokoban_test_room_4_header00[] = {
    SCENE_CMD_ROOM_SHAPE(&ice_sokoban_test_room_4_shapeHeader),
    SCENE_CMD_ECHO_SETTINGS(0x00),
    SCENE_CMD_ROOM_BEHAVIOR(0x00, 0x00, false, false),
    SCENE_CMD_SKYBOX_DISABLES(false, false),
    SCENE_CMD_TIME_SETTINGS(255, 255, 0),
    SCENE_CMD_ACTOR_LIST(LENGTH_ICE_SOKOBAN_TEST_ROOM_4_HEADER00_ACTORLIST, ice_sokoban_test_room_4_header00_actorList),
    SCENE_CMD_END(),
};

ActorEntry ice_sokoban_test_room_4_header00_actorList[LENGTH_ICE_SOKOBAN_TEST_ROOM_4_HEADER00_ACTORLIST] = {
    // Custom Actor
    {
        /* Actor ID   */ ACTOR_BG_ICE_GENERIC,
        /* Position   */ { 1920, -130, -900 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0000
    },

    // Custom Actor
    {
        /* Actor ID   */ ACTOR_BG_ICE_GENERIC,
        /* Position   */ { 2040, -130, -900 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0000
    },

    // Dungeon Switches
    {
        /* Actor ID   */ ACTOR_OBJ_SWITCH,
        /* Position   */ { 2040, -130, -780 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x520
    },
};

RoomShapeNormal ice_sokoban_test_room_4_shapeHeader = {
    ROOM_SHAPE_TYPE_NORMAL,
    ARRAY_COUNT(ice_sokoban_test_room_4_shapeDListsEntry),
    ice_sokoban_test_room_4_shapeDListsEntry,
    ice_sokoban_test_room_4_shapeDListsEntry + ARRAY_COUNT(ice_sokoban_test_room_4_shapeDListsEntry)
};

RoomShapeDListsEntry ice_sokoban_test_room_4_shapeDListsEntry[1] = {
    { ice_sokoban_test_room_4_shapeHeader_entry_0_opaque, NULL }
};

Gfx ice_sokoban_test_room_4_shapeHeader_entry_0_opaque[] = {
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Ceiling_004_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_ceiling_008_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_floor_008_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_wall_015_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_wall_016_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_ceiling_009_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_floor_009_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_wall_017_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_wall_018_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Floor_004_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Door_wall_006_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Door_wall_007_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Wall_east_004_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Wall_west_004_mesh_layer_Opaque),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Ceiling_004_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1620, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Ceiling_004_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2220, 120, -480}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {1620, 120, -480}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {1620, 120, -1080}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {2220, 120, -1080}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Ceiling_004_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Ceiling_004_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Corridor_ceiling_008_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2220, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Corridor_ceiling_008_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2220, -20, -750}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {2220, -20, -810}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {2240, -20, -810}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {2240, -20, -750}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Corridor_ceiling_008_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_ceiling_008_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Corridor_floor_008_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2220, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Corridor_floor_008_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2240, -120, -750}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {2240, -120, -810}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {2220, -120, -810}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {2220, -120, -750}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Corridor_floor_008_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_floor_008_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Corridor_wall_015_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2220, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Corridor_wall_015_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2240, -20, -750}, 0, {-16, 1008}, {0, 0, 129, 255} }},
	{{ {2240, -120, -750}, 0, {1008, 1008}, {0, 0, 129, 255} }},
	{{ {2220, -120, -750}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {2220, -20, -750}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Corridor_wall_015_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_wall_015_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Corridor_wall_016_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2220, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2240, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Corridor_wall_016_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2240, -120, -810}, 0, {-16, 1008}, {0, 0, 127, 255} }},
	{{ {2240, -20, -810}, 0, {1008, 1008}, {0, 0, 127, 255} }},
	{{ {2220, -20, -810}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {2220, -120, -810}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Corridor_wall_016_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_wall_016_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Corridor_ceiling_009_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1600, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1600, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1600, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1600, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Corridor_ceiling_009_mesh_layer_Opaque_vtx_0[4] = {
	{{ {1600, -20, -750}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {1600, -20, -810}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {1620, -20, -810}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {1620, -20, -750}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Corridor_ceiling_009_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_ceiling_009_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Corridor_floor_009_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1600, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1600, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1600, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1600, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Corridor_floor_009_mesh_layer_Opaque_vtx_0[4] = {
	{{ {1620, -120, -750}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {1620, -120, -810}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {1600, -120, -810}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {1600, -120, -750}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Corridor_floor_009_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_floor_009_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Corridor_wall_017_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1600, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1600, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1600, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1600, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Corridor_wall_017_mesh_layer_Opaque_vtx_0[4] = {
	{{ {1620, -20, -750}, 0, {-16, 1008}, {0, 0, 129, 255} }},
	{{ {1620, -120, -750}, 0, {1008, 1008}, {0, 0, 129, 255} }},
	{{ {1600, -120, -750}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {1600, -20, -750}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Corridor_wall_017_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_wall_017_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Corridor_wall_018_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1600, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1600, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1600, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1600, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Corridor_wall_018_mesh_layer_Opaque_vtx_0[4] = {
	{{ {1620, -120, -810}, 0, {-16, 1008}, {0, 0, 127, 255} }},
	{{ {1620, -20, -810}, 0, {1008, 1008}, {0, 0, 127, 255} }},
	{{ {1600, -20, -810}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {1600, -120, -810}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Corridor_wall_018_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_wall_018_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Floor_004_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1620, -130, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -130, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -130, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -130, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Floor_004_mesh_layer_Opaque_vtx_0[86] = {
	{{ {1620, -120, -960}, 0, {-16, 189}, {0, 127, 0, 255} }},
	{{ {1740, -120, -1080}, 0, {189, -16}, {0, 127, 0, 255} }},
	{{ {1620, -120, -1080}, 0, {-16, -16}, {0, 127, 0, 255} }},
	{{ {1740, -120, -960}, 0, {189, 189}, {0, 127, 0, 255} }},
	{{ {1620, -120, -840}, 0, {-16, 394}, {0, 127, 0, 255} }},
	{{ {1740, -120, -840}, 0, {189, 394}, {0, 127, 0, 255} }},
	{{ {1620, -120, -720}, 0, {-16, 598}, {0, 127, 0, 255} }},
	{{ {1740, -120, -720}, 0, {189, 598}, {0, 127, 0, 255} }},
	{{ {1620, -120, -600}, 0, {-16, 803}, {0, 127, 0, 255} }},
	{{ {1740, -120, -600}, 0, {189, 803}, {0, 127, 0, 255} }},
	{{ {1620, -120, -480}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {1740, -120, -480}, 0, {189, 1008}, {0, 127, 0, 255} }},
	{{ {1860, -120, -600}, 0, {394, 803}, {0, 127, 0, 255} }},
	{{ {1860, -120, -480}, 0, {394, 1008}, {0, 127, 0, 255} }},
	{{ {1980, -120, -600}, 0, {598, 803}, {0, 127, 0, 255} }},
	{{ {1980, -120, -480}, 0, {598, 1008}, {0, 127, 0, 255} }},
	{{ {2100, -120, -600}, 0, {803, 803}, {0, 127, 0, 255} }},
	{{ {2100, -120, -480}, 0, {803, 1008}, {0, 127, 0, 255} }},
	{{ {2220, -120, -600}, 0, {1008, 803}, {0, 127, 0, 255} }},
	{{ {2220, -120, -480}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {2220, -120, -720}, 0, {1008, 598}, {0, 127, 0, 255} }},
	{{ {2100, -120, -720}, 0, {803, 598}, {0, 127, 0, 255} }},
	{{ {2220, -120, -840}, 0, {1008, 394}, {0, 127, 0, 255} }},
	{{ {2100, -120, -840}, 0, {803, 394}, {0, 127, 0, 255} }},
	{{ {2220, -120, -960}, 0, {1008, 189}, {0, 127, 0, 255} }},
	{{ {2100, -120, -960}, 0, {803, 189}, {0, 127, 0, 255} }},
	{{ {2220, -120, -1080}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {2100, -120, -1080}, 0, {803, -16}, {0, 127, 0, 255} }},
	{{ {1980, -120, -960}, 0, {598, 189}, {0, 127, 0, 255} }},
	{{ {1980, -120, -1080}, 0, {598, -16}, {0, 127, 0, 255} }},
	{{ {1860, -120, -960}, 0, {394, 189}, {0, 127, 0, 255} }},
	{{ {1860, -120, -1080}, 0, {394, -16}, {0, 127, 0, 255} }},
	{{ {2100, -120, -720}, 0, {803, 598}, {129, 0, 0, 255} }},
	{{ {2100, -130, -840}, 0, {803, 394}, {129, 0, 0, 255} }},
	{{ {2100, -130, -720}, 0, {803, 598}, {129, 0, 0, 255} }},
	{{ {2100, -120, -840}, 0, {803, 394}, {129, 0, 0, 255} }},
	{{ {2100, -130, -960}, 0, {803, 189}, {129, 0, 0, 255} }},
	{{ {2100, -120, -960}, 0, {803, 189}, {129, 0, 0, 255} }},
	{{ {1860, -120, -600}, 0, {394, 803}, {0, 0, 129, 255} }},
	{{ {1980, -120, -600}, 0, {598, 803}, {0, 0, 129, 255} }},
	{{ {1980, -130, -600}, 0, {598, 803}, {0, 0, 129, 255} }},
	{{ {1860, -130, -600}, 0, {394, 803}, {0, 0, 129, 255} }},
	{{ {1740, -120, -600}, 0, {189, 803}, {0, 0, 129, 255} }},
	{{ {1740, -130, -600}, 0, {189, 803}, {0, 0, 129, 255} }},
	{{ {1860, -120, -960}, 0, {394, 189}, {0, 0, 127, 255} }},
	{{ {1740, -120, -960}, 0, {189, 189}, {0, 0, 127, 255} }},
	{{ {1740, -130, -960}, 0, {189, 189}, {0, 0, 127, 255} }},
	{{ {1860, -130, -960}, 0, {394, 189}, {0, 0, 127, 255} }},
	{{ {2100, -120, -960}, 0, {803, 189}, {0, 0, 127, 255} }},
	{{ {1980, -120, -960}, 0, {598, 189}, {0, 0, 127, 255} }},
	{{ {1980, -130, -960}, 0, {598, 189}, {0, 0, 127, 255} }},
	{{ {2100, -130, -960}, 0, {803, 189}, {0, 0, 127, 255} }},
	{{ {2100, -120, -600}, 0, {803, 803}, {129, 0, 0, 255} }},
	{{ {2100, -130, -600}, 0, {803, 803}, {129, 0, 0, 255} }},
	{{ {1740, -120, -960}, 0, {189, 189}, {127, 0, 0, 255} }},
	{{ {1740, -130, -840}, 0, {189, 394}, {127, 0, 0, 255} }},
	{{ {1740, -130, -960}, 0, {189, 189}, {127, 0, 0, 255} }},
	{{ {1740, -120, -840}, 0, {189, 394}, {127, 0, 0, 255} }},
	{{ {1740, -130, -720}, 0, {189, 598}, {127, 0, 0, 255} }},
	{{ {1740, -120, -720}, 0, {189, 598}, {127, 0, 0, 255} }},
	{{ {1740, -130, -600}, 0, {189, 803}, {127, 0, 0, 255} }},
	{{ {1740, -120, -600}, 0, {189, 803}, {127, 0, 0, 255} }},
	{{ {1980, -130, -720}, 0, {598, 598}, {0, 127, 0, 255} }},
	{{ {2100, -130, -720}, 0, {803, 598}, {0, 127, 0, 255} }},
	{{ {2100, -130, -840}, 0, {803, 394}, {0, 127, 0, 255} }},
	{{ {1980, -130, -840}, 0, {598, 394}, {0, 127, 0, 255} }},
	{{ {2100, -130, -960}, 0, {803, 189}, {0, 127, 0, 255} }},
	{{ {1980, -130, -960}, 0, {598, 189}, {0, 127, 0, 255} }},
	{{ {1860, -130, -720}, 0, {394, 598}, {0, 127, 0, 255} }},
	{{ {1860, -130, -600}, 0, {394, 803}, {0, 127, 0, 255} }},
	{{ {1740, -130, -600}, 0, {189, 803}, {0, 127, 0, 255} }},
	{{ {1740, -130, -720}, 0, {189, 598}, {0, 127, 0, 255} }},
	{{ {1860, -130, -840}, 0, {394, 394}, {0, 127, 0, 255} }},
	{{ {1740, -130, -840}, 0, {189, 394}, {0, 127, 0, 255} }},
	{{ {1860, -130, -960}, 0, {394, 189}, {0, 127, 0, 255} }},
	{{ {1740, -130, -960}, 0, {189, 189}, {0, 127, 0, 255} }},
	{{ {1980, -130, -600}, 0, {598, 803}, {0, 127, 0, 255} }},
	{{ {2100, -130, -600}, 0, {803, 803}, {0, 127, 0, 255} }},
	{{ {1980, -120, -600}, 0, {598, 803}, {0, 0, 129, 255} }},
	{{ {2100, -120, -600}, 0, {803, 803}, {0, 0, 129, 255} }},
	{{ {2100, -130, -600}, 0, {803, 803}, {0, 0, 129, 255} }},
	{{ {1980, -130, -600}, 0, {598, 803}, {0, 0, 129, 255} }},
	{{ {1980, -120, -960}, 0, {598, 189}, {0, 0, 127, 255} }},
	{{ {1860, -120, -960}, 0, {394, 189}, {0, 0, 127, 255} }},
	{{ {1860, -130, -960}, 0, {394, 189}, {0, 0, 127, 255} }},
	{{ {1980, -130, -960}, 0, {598, 189}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Floor_004_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Floor_004_mesh_layer_Opaque_vtx_0 + 0, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(6, 5, 4, 0, 6, 7, 5, 0),
	gsSP2Triangles(8, 7, 6, 0, 8, 9, 7, 0),
	gsSP2Triangles(10, 9, 8, 0, 10, 11, 9, 0),
	gsSP2Triangles(11, 12, 9, 0, 11, 13, 12, 0),
	gsSP2Triangles(13, 14, 12, 0, 13, 15, 14, 0),
	gsSP2Triangles(15, 16, 14, 0, 15, 17, 16, 0),
	gsSP2Triangles(17, 18, 16, 0, 17, 19, 18, 0),
	gsSP2Triangles(16, 18, 20, 0, 16, 20, 21, 0),
	gsSP2Triangles(21, 20, 22, 0, 21, 22, 23, 0),
	gsSP2Triangles(23, 22, 24, 0, 23, 24, 25, 0),
	gsSP2Triangles(25, 24, 26, 0, 25, 26, 27, 0),
	gsSP2Triangles(28, 25, 27, 0, 28, 27, 29, 0),
	gsSP2Triangles(30, 28, 29, 0, 30, 29, 31, 0),
	gsSP2Triangles(3, 30, 31, 0, 3, 31, 1, 0),
	gsSPVertex(ice_sokoban_test_room_4_dl_Floor_004_mesh_layer_Opaque_vtx_0 + 32, 30, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(3, 4, 1, 0, 3, 5, 4, 0),
	gsSP2Triangles(6, 7, 8, 0, 6, 8, 9, 0),
	gsSP2Triangles(10, 6, 9, 0, 10, 9, 11, 0),
	gsSP2Triangles(12, 13, 14, 0, 12, 14, 15, 0),
	gsSP2Triangles(16, 17, 18, 0, 16, 18, 19, 0),
	gsSP2Triangles(20, 0, 2, 0, 20, 2, 21, 0),
	gsSP2Triangles(22, 23, 24, 0, 22, 25, 23, 0),
	gsSP2Triangles(25, 26, 23, 0, 25, 27, 26, 0),
	gsSP2Triangles(27, 28, 26, 0, 27, 29, 28, 0),
	gsSPVertex(ice_sokoban_test_room_4_dl_Floor_004_mesh_layer_Opaque_vtx_0 + 62, 24, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(3, 2, 4, 0, 3, 4, 5, 0),
	gsSP2Triangles(6, 0, 3, 0, 7, 0, 6, 0),
	gsSP2Triangles(8, 7, 6, 0, 8, 6, 9, 0),
	gsSP2Triangles(9, 6, 10, 0, 6, 3, 10, 0),
	gsSP2Triangles(9, 10, 11, 0, 11, 10, 12, 0),
	gsSP2Triangles(11, 12, 13, 0, 7, 14, 0, 0),
	gsSP2Triangles(14, 15, 1, 0, 14, 1, 0, 0),
	gsSP2Triangles(10, 3, 5, 0, 10, 5, 12, 0),
	gsSP2Triangles(16, 17, 18, 0, 16, 18, 19, 0),
	gsSP2Triangles(20, 21, 22, 0, 20, 22, 23, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Door_wall_006_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1620, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Door_wall_006_mesh_layer_Opaque_vtx_0[12] = {
	{{ {1620, -20, -480}, 0, {-16, 496}, {127, 0, 0, 255} }},
	{{ {1620, 120, -745}, 0, {240, -16}, {127, 0, 0, 255} }},
	{{ {1620, 120, -480}, 0, {-16, -16}, {127, 0, 0, 255} }},
	{{ {1620, -20, -750}, 0, {240, 496}, {127, 0, 0, 255} }},
	{{ {1620, -120, -480}, 0, {-16, 1008}, {127, 0, 0, 255} }},
	{{ {1620, -120, -750}, 0, {240, 1008}, {127, 0, 0, 255} }},
	{{ {1620, 120, -815}, 0, {496, -16}, {127, 0, 0, 255} }},
	{{ {1620, -20, -810}, 0, {496, 496}, {127, 0, 0, 255} }},
	{{ {1620, 120, -1080}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {1620, -20, -1080}, 0, {1008, 496}, {127, 0, 0, 255} }},
	{{ {1620, -120, -810}, 0, {496, 1008}, {127, 0, 0, 255} }},
	{{ {1620, -120, -1080}, 0, {1008, 1008}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Door_wall_006_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Door_wall_006_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Door_wall_007_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2220, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Door_wall_007_mesh_layer_Opaque_vtx_0[12] = {
	{{ {2220, -20, -1080}, 0, {-16, 496}, {129, 0, 0, 255} }},
	{{ {2220, 120, -815}, 0, {240, -16}, {129, 0, 0, 255} }},
	{{ {2220, 120, -1080}, 0, {-16, -16}, {129, 0, 0, 255} }},
	{{ {2220, -20, -810}, 0, {240, 496}, {129, 0, 0, 255} }},
	{{ {2220, -120, -1080}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {2220, -120, -810}, 0, {240, 1008}, {129, 0, 0, 255} }},
	{{ {2220, 120, -745}, 0, {496, -16}, {129, 0, 0, 255} }},
	{{ {2220, -20, -750}, 0, {496, 496}, {129, 0, 0, 255} }},
	{{ {2220, 120, -480}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {2220, -20, -480}, 0, {1008, 496}, {129, 0, 0, 255} }},
	{{ {2220, -120, -750}, 0, {496, 1008}, {129, 0, 0, 255} }},
	{{ {2220, -120, -480}, 0, {1008, 1008}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Door_wall_007_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Door_wall_007_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Wall_east_004_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2220, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Wall_east_004_mesh_layer_Opaque_vtx_0[4] = {
	{{ {1620, -120, -1080}, 0, {-16, 1008}, {0, 0, 127, 255} }},
	{{ {2220, -120, -1080}, 0, {1008, 1008}, {0, 0, 127, 255} }},
	{{ {2220, 120, -1080}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {1620, 120, -1080}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Wall_east_004_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Wall_east_004_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_4_dl_Wall_west_004_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2220, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2220, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1620, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_4_dl_Wall_west_004_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2220, -120, -480}, 0, {-16, 1008}, {0, 0, 129, 255} }},
	{{ {1620, -120, -480}, 0, {1008, 1008}, {0, 0, 129, 255} }},
	{{ {1620, 120, -480}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {2220, 120, -480}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_4_dl_Wall_west_004_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_4_dl_Wall_west_004_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Ceiling_004_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Ceiling_004_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_2_dl_f3dlite_material_012_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Ceiling_004_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Corridor_ceiling_008_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_ceiling_008_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_ceiling_008_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Corridor_floor_008_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_floor_008_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_floor_008_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Corridor_wall_015_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_wall_015_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_wall_015_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Corridor_wall_016_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_wall_016_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_wall_016_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Corridor_ceiling_009_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_ceiling_009_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_ceiling_009_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Corridor_floor_009_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_floor_009_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_floor_009_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Corridor_wall_017_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_wall_017_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_wall_017_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Corridor_wall_018_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Corridor_wall_018_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Corridor_wall_018_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Floor_004_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Floor_004_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Floor_004_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Door_wall_006_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Door_wall_006_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_009_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Door_wall_006_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Door_wall_007_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Door_wall_007_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_009_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Door_wall_007_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Wall_east_004_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Wall_east_004_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_007_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Wall_east_004_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_4_dl_Wall_west_004_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_4_dl_Wall_west_004_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_007_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_4_dl_Wall_west_004_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};


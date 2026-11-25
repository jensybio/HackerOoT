#include "ice_sokoban_test_scene.h"

/**
 * Header Child Day (Default)
*/
#define LENGTH_ICE_SOKOBAN_TEST_ROOM_1_HEADER00_OBJECTLIST 1
#define LENGTH_ICE_SOKOBAN_TEST_ROOM_1_HEADER00_ACTORLIST 2
SceneCmd ice_sokoban_test_room_1_header00[] = {
    SCENE_CMD_ROOM_SHAPE(&ice_sokoban_test_room_1_shapeHeader),
    SCENE_CMD_ECHO_SETTINGS(0x00),
    SCENE_CMD_ROOM_BEHAVIOR(0x00, 0x00, false, false),
    SCENE_CMD_SKYBOX_DISABLES(false, false),
    SCENE_CMD_TIME_SETTINGS(255, 255, 0),
    SCENE_CMD_OBJECT_LIST(LENGTH_ICE_SOKOBAN_TEST_ROOM_1_HEADER00_OBJECTLIST, ice_sokoban_test_room_1_header00_objectList),
    SCENE_CMD_ACTOR_LIST(LENGTH_ICE_SOKOBAN_TEST_ROOM_1_HEADER00_ACTORLIST, ice_sokoban_test_room_1_header00_actorList),
    SCENE_CMD_END(),
};

s16 ice_sokoban_test_room_1_header00_objectList[LENGTH_ICE_SOKOBAN_TEST_ROOM_1_HEADER00_OBJECTLIST] = {
    OBJECT_ICE_OBJECTS,
};

ActorEntry ice_sokoban_test_room_1_header00_actorList[LENGTH_ICE_SOKOBAN_TEST_ROOM_1_HEADER00_ACTORLIST] = {
    // Custom Actor
    {
        /* Actor ID   */ ACTOR_BG_ICE_GENERIC,
        /* Position   */ { 0, -130, -660 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0000
    },

    // Dungeon Switches
    {
        /* Actor ID   */ ACTOR_OBJ_SWITCH,
        /* Position   */ { 120, -130, -780 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x220
    },
};

RoomShapeNormal ice_sokoban_test_room_1_shapeHeader = {
    ROOM_SHAPE_TYPE_NORMAL,
    ARRAY_COUNT(ice_sokoban_test_room_1_shapeDListsEntry),
    ice_sokoban_test_room_1_shapeDListsEntry,
    ice_sokoban_test_room_1_shapeDListsEntry + ARRAY_COUNT(ice_sokoban_test_room_1_shapeDListsEntry)
};

RoomShapeDListsEntry ice_sokoban_test_room_1_shapeDListsEntry[1] = {
    { ice_sokoban_test_room_1_shapeHeader_entry_0_opaque, NULL }
};

Gfx ice_sokoban_test_room_1_shapeHeader_entry_0_opaque[] = {
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_ceiling_001_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_floor_001_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_wall_003_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_wall_004_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_ceiling_004_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_floor_004_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_wall_009_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_wall_010_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Wall_west_001_mesh_layer_Opaque),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-180, 120, -960}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {300, 120, -960}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {300, 120, -480}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {-180, 120, -480}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Corridor_ceiling_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Corridor_ceiling_001_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, -20, -460}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {-30, -20, -460}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {-30, -20, -480}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {30, -20, -480}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Corridor_ceiling_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_ceiling_001_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Corridor_floor_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Corridor_floor_001_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, -120, -480}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {-30, -120, -480}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {-30, -120, -460}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {30, -120, -460}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Corridor_floor_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_floor_001_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Corridor_wall_003_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Corridor_wall_003_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, -20, -480}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {30, -120, -480}, 0, {1008, 1008}, {129, 0, 0, 255} }},
	{{ {30, -120, -460}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {30, -20, -460}, 0, {-16, -16}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Corridor_wall_003_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_wall_003_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Corridor_wall_004_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Corridor_wall_004_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-30, -120, -480}, 0, {-16, 1008}, {127, 0, 0, 255} }},
	{{ {-30, -20, -480}, 0, {1008, 1008}, {127, 0, 0, 255} }},
	{{ {-30, -20, -460}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {-30, -120, -460}, 0, {-16, -16}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Corridor_wall_004_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_wall_004_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Corridor_ceiling_004_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {300, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Corridor_ceiling_004_mesh_layer_Opaque_vtx_0[4] = {
	{{ {300, -20, -750}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {300, -20, -810}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {320, -20, -810}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {320, -20, -750}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Corridor_ceiling_004_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_ceiling_004_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Corridor_floor_004_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {300, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Corridor_floor_004_mesh_layer_Opaque_vtx_0[4] = {
	{{ {320, -120, -750}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {320, -120, -810}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {300, -120, -810}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {300, -120, -750}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Corridor_floor_004_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_floor_004_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Corridor_wall_009_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {300, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Corridor_wall_009_mesh_layer_Opaque_vtx_0[4] = {
	{{ {320, -20, -750}, 0, {-16, 1008}, {0, 0, 129, 255} }},
	{{ {320, -120, -750}, 0, {1008, 1008}, {0, 0, 129, 255} }},
	{{ {300, -120, -750}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {300, -20, -750}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Corridor_wall_009_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_wall_009_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Corridor_wall_010_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {300, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Corridor_wall_010_mesh_layer_Opaque_vtx_0[4] = {
	{{ {320, -120, -810}, 0, {-16, 1008}, {0, 0, 127, 255} }},
	{{ {320, -20, -810}, 0, {1008, 1008}, {0, 0, 127, 255} }},
	{{ {300, -20, -810}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {300, -120, -810}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Corridor_wall_010_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_wall_010_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, -130, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -130, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -130, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -130, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_vtx_0[61] = {
	{{ {60, -120, -840}, 0, {667, 240}, {0, 127, 0, 255} }},
	{{ {180, -120, -840}, 0, {1008, 240}, {0, 127, 0, 255} }},
	{{ {180, -120, -960}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {60, -120, -960}, 0, {667, -16}, {0, 127, 0, 255} }},
	{{ {-60, -120, -840}, 0, {325, 240}, {0, 127, 0, 255} }},
	{{ {-60, -120, -960}, 0, {325, -16}, {0, 127, 0, 255} }},
	{{ {-180, -120, -840}, 0, {-16, 240}, {0, 127, 0, 255} }},
	{{ {-180, -120, -960}, 0, {-16, -16}, {0, 127, 0, 255} }},
	{{ {-180, -120, -720}, 0, {-16, 496}, {0, 127, 0, 255} }},
	{{ {-60, -120, -720}, 0, {325, 496}, {0, 127, 0, 255} }},
	{{ {-180, -120, -600}, 0, {-16, 752}, {0, 127, 0, 255} }},
	{{ {-60, -120, -600}, 0, {325, 752}, {0, 127, 0, 255} }},
	{{ {-180, -120, -480}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {-60, -120, -480}, 0, {325, 1008}, {0, 127, 0, 255} }},
	{{ {60, -120, -600}, 0, {667, 752}, {0, 127, 0, 255} }},
	{{ {60, -120, -480}, 0, {667, 1008}, {0, 127, 0, 255} }},
	{{ {180, -120, -600}, 0, {1008, 752}, {0, 127, 0, 255} }},
	{{ {180, -120, -480}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {-60, -120, -720}, 0, {325, 496}, {127, 0, 0, 255} }},
	{{ {-60, -120, -600}, 0, {325, 752}, {127, 0, 0, 255} }},
	{{ {-60, -130, -600}, 0, {325, 752}, {127, 0, 0, 255} }},
	{{ {-60, -130, -720}, 0, {325, 496}, {127, 0, 0, 255} }},
	{{ {-60, -120, -840}, 0, {325, 240}, {127, 0, 0, 255} }},
	{{ {-60, -130, -840}, 0, {325, 240}, {127, 0, 0, 255} }},
	{{ {180, -120, -600}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {180, -120, -720}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {180, -130, -720}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {180, -130, -600}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {180, -120, -840}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {180, -130, -840}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {-60, -130, -600}, 0, {325, 752}, {0, 127, 0, 255} }},
	{{ {60, -130, -600}, 0, {667, 752}, {0, 127, 0, 255} }},
	{{ {60, -130, -720}, 0, {667, 496}, {0, 127, 0, 255} }},
	{{ {-60, -130, -720}, 0, {325, 496}, {0, 127, 0, 255} }},
	{{ {60, -130, -840}, 0, {667, 240}, {0, 127, 0, 255} }},
	{{ {-60, -130, -840}, 0, {325, 240}, {0, 127, 0, 255} }},
	{{ {60, -120, -840}, 0, {667, 240}, {0, 0, 127, 255} }},
	{{ {-60, -120, -840}, 0, {325, 240}, {0, 0, 127, 255} }},
	{{ {-60, -130, -840}, 0, {325, 240}, {0, 0, 127, 255} }},
	{{ {60, -130, -840}, 0, {667, 240}, {0, 0, 127, 255} }},
	{{ {-60, -120, -600}, 0, {325, 752}, {0, 0, 129, 255} }},
	{{ {60, -120, -600}, 0, {667, 752}, {0, 0, 129, 255} }},
	{{ {60, -130, -600}, 0, {667, 752}, {0, 0, 129, 255} }},
	{{ {-60, -130, -600}, 0, {325, 752}, {0, 0, 129, 255} }},
	{{ {180, -120, -840}, 0, {667, 240}, {0, 127, 0, 255} }},
	{{ {300, -120, -960}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {180, -120, -960}, 0, {667, -16}, {0, 127, 0, 255} }},
	{{ {300, -120, -840}, 0, {1008, 240}, {0, 127, 0, 255} }},
	{{ {180, -120, -720}, 0, {667, 496}, {0, 127, 0, 255} }},
	{{ {300, -120, -720}, 0, {1008, 496}, {0, 127, 0, 255} }},
	{{ {180, -120, -600}, 0, {667, 752}, {0, 127, 0, 255} }},
	{{ {300, -120, -600}, 0, {1008, 752}, {0, 127, 0, 255} }},
	{{ {180, -120, -480}, 0, {667, 1008}, {0, 127, 0, 255} }},
	{{ {300, -120, -480}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {180, -130, -720}, 0, {1008, 496}, {0, 127, 0, 255} }},
	{{ {180, -130, -840}, 0, {1008, 240}, {0, 127, 0, 255} }},
	{{ {180, -120, -840}, 0, {1008, 240}, {0, 0, 127, 255} }},
	{{ {180, -130, -840}, 0, {1008, 240}, {0, 0, 127, 255} }},
	{{ {180, -130, -600}, 0, {1008, 752}, {0, 127, 0, 255} }},
	{{ {180, -120, -600}, 0, {1008, 752}, {0, 0, 129, 255} }},
	{{ {180, -130, -600}, 0, {1008, 752}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_vtx_0 + 0, 30, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 0, 3, 0, 4, 3, 5, 0),
	gsSP2Triangles(6, 4, 5, 0, 6, 5, 7, 0),
	gsSP2Triangles(8, 4, 6, 0, 8, 9, 4, 0),
	gsSP2Triangles(10, 9, 8, 0, 10, 11, 9, 0),
	gsSP2Triangles(12, 11, 10, 0, 12, 13, 11, 0),
	gsSP2Triangles(13, 14, 11, 0, 13, 15, 14, 0),
	gsSP2Triangles(15, 16, 14, 0, 15, 17, 16, 0),
	gsSP2Triangles(18, 19, 20, 0, 18, 20, 21, 0),
	gsSP2Triangles(22, 18, 21, 0, 22, 21, 23, 0),
	gsSP2Triangles(24, 25, 26, 0, 24, 26, 27, 0),
	gsSP2Triangles(25, 28, 29, 0, 25, 29, 26, 0),
	gsSPVertex(ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_vtx_0 + 30, 31, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(3, 2, 4, 0, 3, 4, 5, 0),
	gsSP2Triangles(6, 7, 8, 0, 6, 8, 9, 0),
	gsSP2Triangles(10, 11, 12, 0, 10, 12, 13, 0),
	gsSP2Triangles(14, 15, 16, 0, 14, 17, 15, 0),
	gsSP2Triangles(18, 17, 14, 0, 18, 19, 17, 0),
	gsSP2Triangles(20, 19, 18, 0, 20, 21, 19, 0),
	gsSP2Triangles(22, 21, 20, 0, 22, 23, 21, 0),
	gsSP2Triangles(2, 24, 25, 0, 2, 25, 4, 0),
	gsSP2Triangles(26, 6, 9, 0, 26, 9, 27, 0),
	gsSP2Triangles(1, 28, 24, 0, 1, 24, 2, 0),
	gsSP2Triangles(11, 29, 30, 0, 11, 30, 12, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque_vtx_0[12] = {
	{{ {300, -20, -480}, 0, {-16, 496}, {0, 0, 129, 255} }},
	{{ {35, 120, -480}, 0, {240, -16}, {0, 0, 129, 255} }},
	{{ {300, 120, -480}, 0, {-16, -16}, {0, 0, 129, 255} }},
	{{ {30, -20, -480}, 0, {240, 496}, {0, 0, 129, 255} }},
	{{ {300, -120, -480}, 0, {-16, 1008}, {0, 0, 129, 255} }},
	{{ {30, -120, -480}, 0, {240, 1008}, {0, 0, 129, 255} }},
	{{ {-35, 120, -480}, 0, {496, -16}, {0, 0, 129, 255} }},
	{{ {-30, -20, -480}, 0, {496, 496}, {0, 0, 129, 255} }},
	{{ {-180, 120, -480}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {-180, -20, -480}, 0, {1008, 496}, {0, 0, 129, 255} }},
	{{ {-30, -120, -480}, 0, {496, 1008}, {0, 0, 129, 255} }},
	{{ {-180, -120, -480}, 0, {1008, 1008}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {300, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque_vtx_0[12] = {
	{{ {300, -20, -960}, 0, {-16, 496}, {129, 0, 0, 255} }},
	{{ {300, 120, -810}, 0, {240, -16}, {129, 0, 0, 255} }},
	{{ {300, 120, -960}, 0, {-16, -16}, {129, 0, 0, 255} }},
	{{ {300, -20, -810}, 0, {240, 496}, {129, 0, 0, 255} }},
	{{ {300, -120, -960}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {300, -120, -810}, 0, {240, 1008}, {129, 0, 0, 255} }},
	{{ {300, 120, -750}, 0, {496, -16}, {129, 0, 0, 255} }},
	{{ {300, -20, -750}, 0, {496, 496}, {129, 0, 0, 255} }},
	{{ {300, 120, -480}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {300, -20, -480}, 0, {1008, 496}, {129, 0, 0, 255} }},
	{{ {300, -120, -750}, 0, {496, 1008}, {129, 0, 0, 255} }},
	{{ {300, -120, -480}, 0, {1008, 1008}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {300, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-180, -120, -960}, 0, {-16, 1008}, {0, 0, 127, 255} }},
	{{ {300, -120, -960}, 0, {1008, 1008}, {0, 0, 127, 255} }},
	{{ {300, 120, -960}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {-180, 120, -960}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Wall_west_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Wall_west_001_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-180, -120, -480}, 0, {-16, 1008}, {127, 0, 0, 255} }},
	{{ {-180, -120, -960}, 0, {1008, 1008}, {127, 0, 0, 255} }},
	{{ {-180, 120, -960}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {-180, 120, -480}, 0, {-16, -16}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Wall_west_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Wall_west_001_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_008_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Corridor_ceiling_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_ceiling_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_ceiling_001_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Corridor_floor_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_floor_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_floor_001_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Corridor_wall_003_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_wall_003_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_wall_003_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Corridor_wall_004_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_wall_004_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_wall_004_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Corridor_ceiling_004_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_ceiling_004_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_ceiling_004_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Corridor_floor_004_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_floor_004_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_floor_004_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Corridor_wall_009_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_wall_009_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_wall_009_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Corridor_wall_010_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Corridor_wall_010_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Corridor_wall_010_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_009_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_007_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_007_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_1_dl_Wall_west_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Wall_west_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_007_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_1_dl_Wall_west_001_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};


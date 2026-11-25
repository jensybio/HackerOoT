#include "ice_sokoban_test_scene.h"

/**
 * Header Child Day (Default)
*/
#define LENGTH_ICE_SOKOBAN_TEST_ROOM_2_HEADER00_ACTORLIST 2
SceneCmd ice_sokoban_test_room_2_header00[] = {
    SCENE_CMD_ROOM_SHAPE(&ice_sokoban_test_room_2_shapeHeader),
    SCENE_CMD_ECHO_SETTINGS(0x00),
    SCENE_CMD_ROOM_BEHAVIOR(0x00, 0x00, false, false),
    SCENE_CMD_SKYBOX_DISABLES(false, false),
    SCENE_CMD_TIME_SETTINGS(255, 255, 0),
    SCENE_CMD_ACTOR_LIST(LENGTH_ICE_SOKOBAN_TEST_ROOM_2_HEADER00_ACTORLIST, ice_sokoban_test_room_2_header00_actorList),
    SCENE_CMD_END(),
};

ActorEntry ice_sokoban_test_room_2_header00_actorList[LENGTH_ICE_SOKOBAN_TEST_ROOM_2_HEADER00_ACTORLIST] = {
    // Custom Actor
    {
        /* Actor ID   */ ACTOR_BG_ICE_GENERIC,
        /* Position   */ { 520, -130, -900 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0000
    },

    // Dungeon Switches
    {
        /* Actor ID   */ ACTOR_OBJ_SWITCH,
        /* Position   */ { 760, -130, -900 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x320
    },
};

RoomShapeNormal ice_sokoban_test_room_2_shapeHeader = {
    ROOM_SHAPE_TYPE_NORMAL,
    ARRAY_COUNT(ice_sokoban_test_room_2_shapeDListsEntry),
    ice_sokoban_test_room_2_shapeDListsEntry,
    ice_sokoban_test_room_2_shapeDListsEntry + ARRAY_COUNT(ice_sokoban_test_room_2_shapeDListsEntry)
};

RoomShapeDListsEntry ice_sokoban_test_room_2_shapeDListsEntry[1] = {
    { ice_sokoban_test_room_2_shapeHeader_entry_0_opaque, NULL }
};

Gfx ice_sokoban_test_room_2_shapeHeader_entry_0_opaque[] = {
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Ceiling_002_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_ceiling_003_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_floor_003_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_wall_007_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_wall_008_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_ceiling_005_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_floor_005_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_wall_005_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_wall_006_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Floor_002_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Door_wall_002_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Door_wall_003_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Wall_east_002_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Wall_west_002_mesh_layer_Opaque),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Ceiling_002_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {340, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Ceiling_002_mesh_layer_Opaque_vtx_0[4] = {
	{{ {940, 120, -480}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {340, 120, -480}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {340, 120, -1080}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {940, 120, -1080}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Ceiling_002_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Ceiling_002_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Corridor_ceiling_003_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {320, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Corridor_ceiling_003_mesh_layer_Opaque_vtx_0[4] = {
	{{ {320, -20, -750}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {320, -20, -810}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {340, -20, -810}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {340, -20, -750}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Corridor_ceiling_003_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_ceiling_003_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Corridor_floor_003_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {320, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Corridor_floor_003_mesh_layer_Opaque_vtx_0[4] = {
	{{ {340, -120, -750}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {340, -120, -810}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {320, -120, -810}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {320, -120, -750}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Corridor_floor_003_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_floor_003_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Corridor_wall_007_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {320, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Corridor_wall_007_mesh_layer_Opaque_vtx_0[4] = {
	{{ {340, -20, -750}, 0, {-16, 1008}, {0, 0, 129, 255} }},
	{{ {340, -120, -750}, 0, {1008, 1008}, {0, 0, 129, 255} }},
	{{ {320, -120, -750}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {320, -20, -750}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Corridor_wall_007_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_wall_007_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Corridor_wall_008_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {320, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {320, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Corridor_wall_008_mesh_layer_Opaque_vtx_0[4] = {
	{{ {340, -120, -810}, 0, {-16, 1008}, {0, 0, 127, 255} }},
	{{ {340, -20, -810}, 0, {1008, 1008}, {0, 0, 127, 255} }},
	{{ {320, -20, -810}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {320, -120, -810}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Corridor_wall_008_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_wall_008_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Corridor_ceiling_005_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {940, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Corridor_ceiling_005_mesh_layer_Opaque_vtx_0[4] = {
	{{ {940, -20, -750}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {940, -20, -810}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {960, -20, -810}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {960, -20, -750}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Corridor_ceiling_005_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_ceiling_005_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Corridor_floor_005_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {940, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Corridor_floor_005_mesh_layer_Opaque_vtx_0[4] = {
	{{ {960, -120, -750}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {960, -120, -810}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {940, -120, -810}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {940, -120, -750}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Corridor_floor_005_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_floor_005_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Corridor_wall_005_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {940, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -20, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -120, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Corridor_wall_005_mesh_layer_Opaque_vtx_0[4] = {
	{{ {960, -20, -750}, 0, {-16, 1008}, {0, 0, 129, 255} }},
	{{ {960, -120, -750}, 0, {1008, 1008}, {0, 0, 129, 255} }},
	{{ {940, -120, -750}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {940, -20, -750}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Corridor_wall_005_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_wall_005_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Corridor_wall_006_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {940, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -20, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {960, -120, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Corridor_wall_006_mesh_layer_Opaque_vtx_0[4] = {
	{{ {960, -120, -810}, 0, {-16, 1008}, {0, 0, 127, 255} }},
	{{ {960, -20, -810}, 0, {1008, 1008}, {0, 0, 127, 255} }},
	{{ {940, -20, -810}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {940, -120, -810}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Corridor_wall_006_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_wall_006_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Floor_002_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {340, -130, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -130, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -130, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -130, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Floor_002_mesh_layer_Opaque_vtx_0[103] = {
	{{ {340, -120, -960}, 0, {-16, 189}, {0, 127, 0, 255} }},
	{{ {460, -120, -1080}, 0, {189, -16}, {0, 127, 0, 255} }},
	{{ {340, -120, -1080}, 0, {-16, -16}, {0, 127, 0, 255} }},
	{{ {460, -120, -960}, 0, {189, 189}, {0, 127, 0, 255} }},
	{{ {340, -120, -840}, 0, {-16, 394}, {0, 127, 0, 255} }},
	{{ {460, -120, -840}, 0, {189, 394}, {0, 127, 0, 255} }},
	{{ {340, -120, -720}, 0, {-16, 598}, {0, 127, 0, 255} }},
	{{ {460, -120, -720}, 0, {189, 598}, {0, 127, 0, 255} }},
	{{ {340, -120, -600}, 0, {-16, 803}, {0, 127, 0, 255} }},
	{{ {460, -120, -600}, 0, {189, 803}, {0, 127, 0, 255} }},
	{{ {340, -120, -480}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {460, -120, -480}, 0, {189, 1008}, {0, 127, 0, 255} }},
	{{ {580, -120, -600}, 0, {394, 803}, {0, 127, 0, 255} }},
	{{ {580, -120, -480}, 0, {394, 1008}, {0, 127, 0, 255} }},
	{{ {700, -120, -600}, 0, {598, 803}, {0, 127, 0, 255} }},
	{{ {700, -120, -480}, 0, {598, 1008}, {0, 127, 0, 255} }},
	{{ {820, -120, -600}, 0, {803, 803}, {0, 127, 0, 255} }},
	{{ {820, -120, -480}, 0, {803, 1008}, {0, 127, 0, 255} }},
	{{ {940, -120, -600}, 0, {1008, 803}, {0, 127, 0, 255} }},
	{{ {940, -120, -480}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {940, -120, -720}, 0, {1008, 598}, {0, 127, 0, 255} }},
	{{ {820, -120, -720}, 0, {803, 598}, {0, 127, 0, 255} }},
	{{ {940, -120, -840}, 0, {1008, 394}, {0, 127, 0, 255} }},
	{{ {820, -120, -840}, 0, {803, 394}, {0, 127, 0, 255} }},
	{{ {940, -120, -960}, 0, {1008, 189}, {0, 127, 0, 255} }},
	{{ {820, -120, -960}, 0, {803, 189}, {0, 127, 0, 255} }},
	{{ {940, -120, -1080}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {820, -120, -1080}, 0, {803, -16}, {0, 127, 0, 255} }},
	{{ {700, -120, -960}, 0, {598, 189}, {0, 127, 0, 255} }},
	{{ {700, -120, -1080}, 0, {598, -16}, {0, 127, 0, 255} }},
	{{ {580, -120, -960}, 0, {394, 189}, {0, 127, 0, 255} }},
	{{ {580, -120, -1080}, 0, {394, -16}, {0, 127, 0, 255} }},
	{{ {580, -120, -840}, 0, {394, 394}, {0, 127, 0, 255} }},
	{{ {700, -120, -960}, 0, {598, 189}, {0, 127, 0, 255} }},
	{{ {580, -120, -960}, 0, {394, 189}, {0, 127, 0, 255} }},
	{{ {700, -120, -840}, 0, {598, 394}, {0, 127, 0, 255} }},
	{{ {700, -120, -600}, 0, {598, 803}, {0, 127, 0, 255} }},
	{{ {820, -120, -600}, 0, {803, 803}, {0, 127, 0, 255} }},
	{{ {820, -120, -720}, 0, {803, 598}, {0, 127, 0, 255} }},
	{{ {700, -120, -720}, 0, {598, 598}, {0, 127, 0, 255} }},
	{{ {820, -120, -720}, 0, {803, 598}, {129, 0, 0, 255} }},
	{{ {820, -130, -840}, 0, {803, 394}, {129, 0, 0, 255} }},
	{{ {820, -130, -720}, 0, {803, 598}, {129, 0, 0, 255} }},
	{{ {820, -120, -840}, 0, {803, 394}, {129, 0, 0, 255} }},
	{{ {820, -130, -960}, 0, {803, 189}, {129, 0, 0, 255} }},
	{{ {820, -120, -960}, 0, {803, 189}, {129, 0, 0, 255} }},
	{{ {580, -120, -600}, 0, {394, 803}, {0, 0, 129, 255} }},
	{{ {700, -120, -600}, 0, {598, 803}, {0, 0, 129, 255} }},
	{{ {700, -130, -600}, 0, {598, 803}, {0, 0, 129, 255} }},
	{{ {580, -130, -600}, 0, {394, 803}, {0, 0, 129, 255} }},
	{{ {460, -120, -600}, 0, {189, 803}, {0, 0, 129, 255} }},
	{{ {460, -130, -600}, 0, {189, 803}, {0, 0, 129, 255} }},
	{{ {580, -120, -960}, 0, {394, 189}, {0, 0, 127, 255} }},
	{{ {460, -120, -960}, 0, {189, 189}, {0, 0, 127, 255} }},
	{{ {460, -130, -960}, 0, {189, 189}, {0, 0, 127, 255} }},
	{{ {580, -130, -960}, 0, {394, 189}, {0, 0, 127, 255} }},
	{{ {820, -120, -960}, 0, {803, 189}, {0, 0, 127, 255} }},
	{{ {700, -120, -960}, 0, {598, 189}, {0, 0, 127, 255} }},
	{{ {700, -130, -960}, 0, {598, 189}, {0, 0, 127, 255} }},
	{{ {820, -130, -960}, 0, {803, 189}, {0, 0, 127, 255} }},
	{{ {700, -120, -960}, 0, {598, 189}, {127, 0, 0, 255} }},
	{{ {700, -120, -840}, 0, {598, 394}, {127, 0, 0, 255} }},
	{{ {700, -130, -840}, 0, {598, 394}, {127, 0, 0, 255} }},
	{{ {700, -130, -960}, 0, {598, 189}, {127, 0, 0, 255} }},
	{{ {460, -120, -960}, 0, {189, 189}, {127, 0, 0, 255} }},
	{{ {460, -130, -840}, 0, {189, 394}, {127, 0, 0, 255} }},
	{{ {460, -130, -960}, 0, {189, 189}, {127, 0, 0, 255} }},
	{{ {460, -120, -840}, 0, {189, 394}, {127, 0, 0, 255} }},
	{{ {460, -130, -720}, 0, {189, 598}, {127, 0, 0, 255} }},
	{{ {460, -120, -720}, 0, {189, 598}, {127, 0, 0, 255} }},
	{{ {460, -130, -600}, 0, {189, 803}, {127, 0, 0, 255} }},
	{{ {460, -120, -600}, 0, {189, 803}, {127, 0, 0, 255} }},
	{{ {700, -120, -720}, 0, {598, 598}, {0, 0, 129, 255} }},
	{{ {820, -120, -720}, 0, {803, 598}, {0, 0, 129, 255} }},
	{{ {820, -130, -720}, 0, {803, 598}, {0, 0, 129, 255} }},
	{{ {700, -130, -720}, 0, {598, 598}, {0, 0, 129, 255} }},
	{{ {700, -130, -720}, 0, {598, 598}, {0, 127, 0, 255} }},
	{{ {820, -130, -720}, 0, {803, 598}, {0, 127, 0, 255} }},
	{{ {820, -130, -840}, 0, {803, 394}, {0, 127, 0, 255} }},
	{{ {700, -130, -840}, 0, {598, 394}, {0, 127, 0, 255} }},
	{{ {820, -130, -960}, 0, {803, 189}, {0, 127, 0, 255} }},
	{{ {700, -130, -960}, 0, {598, 189}, {0, 127, 0, 255} }},
	{{ {580, -130, -720}, 0, {394, 598}, {0, 127, 0, 255} }},
	{{ {580, -130, -600}, 0, {394, 803}, {0, 127, 0, 255} }},
	{{ {460, -130, -600}, 0, {189, 803}, {0, 127, 0, 255} }},
	{{ {460, -130, -720}, 0, {189, 598}, {0, 127, 0, 255} }},
	{{ {580, -130, -840}, 0, {394, 394}, {0, 127, 0, 255} }},
	{{ {460, -130, -840}, 0, {189, 394}, {0, 127, 0, 255} }},
	{{ {580, -130, -960}, 0, {394, 189}, {0, 127, 0, 255} }},
	{{ {460, -130, -960}, 0, {189, 189}, {0, 127, 0, 255} }},
	{{ {700, -130, -600}, 0, {598, 803}, {0, 127, 0, 255} }},
	{{ {580, -120, -840}, 0, {394, 394}, {129, 0, 0, 255} }},
	{{ {580, -120, -960}, 0, {394, 189}, {129, 0, 0, 255} }},
	{{ {580, -130, -960}, 0, {394, 189}, {129, 0, 0, 255} }},
	{{ {580, -130, -840}, 0, {394, 394}, {129, 0, 0, 255} }},
	{{ {700, -120, -840}, 0, {598, 394}, {0, 0, 127, 255} }},
	{{ {580, -120, -840}, 0, {394, 394}, {0, 0, 127, 255} }},
	{{ {580, -130, -840}, 0, {394, 394}, {0, 0, 127, 255} }},
	{{ {700, -130, -840}, 0, {598, 394}, {0, 0, 127, 255} }},
	{{ {700, -120, -600}, 0, {598, 803}, {129, 0, 0, 255} }},
	{{ {700, -120, -720}, 0, {598, 598}, {129, 0, 0, 255} }},
	{{ {700, -130, -720}, 0, {598, 598}, {129, 0, 0, 255} }},
	{{ {700, -130, -600}, 0, {598, 803}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Floor_002_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Floor_002_mesh_layer_Opaque_vtx_0 + 0, 32, 0),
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
	gsSPVertex(ice_sokoban_test_room_2_dl_Floor_002_mesh_layer_Opaque_vtx_0 + 32, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
	gsSP2Triangles(8, 9, 10, 0, 8, 11, 9, 0),
	gsSP2Triangles(11, 12, 9, 0, 11, 13, 12, 0),
	gsSP2Triangles(14, 15, 16, 0, 14, 16, 17, 0),
	gsSP2Triangles(18, 14, 17, 0, 18, 17, 19, 0),
	gsSP2Triangles(20, 21, 22, 0, 20, 22, 23, 0),
	gsSP2Triangles(24, 25, 26, 0, 24, 26, 27, 0),
	gsSP2Triangles(28, 29, 30, 0, 28, 30, 31, 0),
	gsSPVertex(ice_sokoban_test_room_2_dl_Floor_002_mesh_layer_Opaque_vtx_0 + 64, 31, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(3, 4, 1, 0, 3, 5, 4, 0),
	gsSP2Triangles(5, 6, 4, 0, 5, 7, 6, 0),
	gsSP2Triangles(8, 9, 10, 0, 8, 10, 11, 0),
	gsSP2Triangles(12, 13, 14, 0, 12, 14, 15, 0),
	gsSP2Triangles(15, 14, 16, 0, 15, 16, 17, 0),
	gsSP2Triangles(18, 12, 15, 0, 19, 12, 18, 0),
	gsSP2Triangles(20, 19, 18, 0, 20, 18, 21, 0),
	gsSP2Triangles(21, 18, 22, 0, 18, 15, 22, 0),
	gsSP2Triangles(21, 22, 23, 0, 23, 22, 24, 0),
	gsSP2Triangles(23, 24, 25, 0, 19, 26, 12, 0),
	gsSP2Triangles(27, 28, 29, 0, 27, 29, 30, 0),
	gsSPVertex(ice_sokoban_test_room_2_dl_Floor_002_mesh_layer_Opaque_vtx_0 + 95, 8, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Door_wall_002_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {340, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Door_wall_002_mesh_layer_Opaque_vtx_0[12] = {
	{{ {340, -20, -480}, 0, {-16, 496}, {127, 0, 0, 255} }},
	{{ {340, 120, -745}, 0, {240, -16}, {127, 0, 0, 255} }},
	{{ {340, 120, -480}, 0, {-16, -16}, {127, 0, 0, 255} }},
	{{ {340, -20, -750}, 0, {240, 496}, {127, 0, 0, 255} }},
	{{ {340, -120, -480}, 0, {-16, 1008}, {127, 0, 0, 255} }},
	{{ {340, -120, -750}, 0, {240, 1008}, {127, 0, 0, 255} }},
	{{ {340, 120, -815}, 0, {496, -16}, {127, 0, 0, 255} }},
	{{ {340, -20, -810}, 0, {496, 496}, {127, 0, 0, 255} }},
	{{ {340, 120, -1080}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {340, -20, -1080}, 0, {1008, 496}, {127, 0, 0, 255} }},
	{{ {340, -120, -810}, 0, {496, 1008}, {127, 0, 0, 255} }},
	{{ {340, -120, -1080}, 0, {1008, 1008}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Door_wall_002_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Door_wall_002_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Door_wall_003_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {940, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Door_wall_003_mesh_layer_Opaque_vtx_0[12] = {
	{{ {940, -20, -1080}, 0, {-16, 496}, {129, 0, 0, 255} }},
	{{ {940, 120, -815}, 0, {240, -16}, {129, 0, 0, 255} }},
	{{ {940, 120, -1080}, 0, {-16, -16}, {129, 0, 0, 255} }},
	{{ {940, -20, -810}, 0, {240, 496}, {129, 0, 0, 255} }},
	{{ {940, -120, -1080}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {940, -120, -810}, 0, {240, 1008}, {129, 0, 0, 255} }},
	{{ {940, 120, -745}, 0, {496, -16}, {129, 0, 0, 255} }},
	{{ {940, -20, -750}, 0, {496, 496}, {129, 0, 0, 255} }},
	{{ {940, 120, -480}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {940, -20, -480}, 0, {1008, 496}, {129, 0, 0, 255} }},
	{{ {940, -120, -750}, 0, {496, 1008}, {129, 0, 0, 255} }},
	{{ {940, -120, -480}, 0, {1008, 1008}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Door_wall_003_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Door_wall_003_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Wall_east_002_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {940, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, 120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -1080}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Wall_east_002_mesh_layer_Opaque_vtx_0[4] = {
	{{ {340, -120, -1080}, 0, {-16, 1008}, {0, 0, 127, 255} }},
	{{ {940, -120, -1080}, 0, {1008, 1008}, {0, 0, 127, 255} }},
	{{ {940, 120, -1080}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {340, 120, -1080}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Wall_east_002_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Wall_east_002_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_2_dl_Wall_west_002_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {940, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {940, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {340, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_2_dl_Wall_west_002_mesh_layer_Opaque_vtx_0[4] = {
	{{ {940, -120, -480}, 0, {-16, 1008}, {0, 0, 129, 255} }},
	{{ {340, -120, -480}, 0, {1008, 1008}, {0, 0, 129, 255} }},
	{{ {340, 120, -480}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {940, 120, -480}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_2_dl_Wall_west_002_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_2_dl_Wall_west_002_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Ceiling_002_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Ceiling_002_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_2_dl_f3dlite_material_012_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Ceiling_002_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Corridor_ceiling_003_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_ceiling_003_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_ceiling_003_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Corridor_floor_003_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_floor_003_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_floor_003_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Corridor_wall_007_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_wall_007_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_wall_007_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Corridor_wall_008_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_wall_008_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_wall_008_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Corridor_ceiling_005_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_ceiling_005_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_ceiling_005_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Corridor_floor_005_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_floor_005_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_floor_005_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Corridor_wall_005_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_wall_005_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_wall_005_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Corridor_wall_006_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Corridor_wall_006_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Corridor_wall_006_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Floor_002_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Floor_002_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Floor_002_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Door_wall_002_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Door_wall_002_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_009_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Door_wall_002_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Door_wall_003_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Door_wall_003_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_009_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Door_wall_003_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Wall_east_002_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Wall_east_002_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_007_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Wall_east_002_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_2_dl_Wall_west_002_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_2_dl_Wall_west_002_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_007_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_2_dl_Wall_west_002_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};


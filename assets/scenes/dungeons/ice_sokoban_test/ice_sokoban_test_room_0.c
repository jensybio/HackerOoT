#include "ice_sokoban_test_scene.h"

/**
 * Header Child Day (Default)
*/
#define LENGTH_ICE_SOKOBAN_TEST_ROOM_0_HEADER00_OBJECTLIST 1
#define LENGTH_ICE_SOKOBAN_TEST_ROOM_0_HEADER00_ACTORLIST 2
SceneCmd ice_sokoban_test_room_0_header00[] = {
    SCENE_CMD_ROOM_SHAPE(&ice_sokoban_test_room_0_shapeHeader),
    SCENE_CMD_ECHO_SETTINGS(0x00),
    SCENE_CMD_ROOM_BEHAVIOR(0x00, 0x00, false, false),
    SCENE_CMD_SKYBOX_DISABLES(false, false),
    SCENE_CMD_TIME_SETTINGS(255, 255, 0),
    SCENE_CMD_OBJECT_LIST(LENGTH_ICE_SOKOBAN_TEST_ROOM_0_HEADER00_OBJECTLIST, ice_sokoban_test_room_0_header00_objectList),
    SCENE_CMD_ACTOR_LIST(LENGTH_ICE_SOKOBAN_TEST_ROOM_0_HEADER00_ACTORLIST, ice_sokoban_test_room_0_header00_actorList),
    SCENE_CMD_END(),
};

s16 ice_sokoban_test_room_0_header00_objectList[LENGTH_ICE_SOKOBAN_TEST_ROOM_0_HEADER00_OBJECTLIST] = {
    OBJECT_ICE_OBJECTS,
};

ActorEntry ice_sokoban_test_room_0_header00_actorList[LENGTH_ICE_SOKOBAN_TEST_ROOM_0_HEADER00_ACTORLIST] = {
    // Custom Actor
    {
        /* Actor ID   */ ACTOR_BG_ICE_GENERIC,
        /* Position   */ { 0, -130, -140 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0000
    },

    // Dungeon Switches
    {
        /* Actor ID   */ ACTOR_OBJ_SWITCH,
        /* Position   */ { 0, -130, -260 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x120
    },
};

RoomShapeNormal ice_sokoban_test_room_0_shapeHeader = {
    ROOM_SHAPE_TYPE_NORMAL,
    ARRAY_COUNT(ice_sokoban_test_room_0_shapeDListsEntry),
    ice_sokoban_test_room_0_shapeDListsEntry,
    ice_sokoban_test_room_0_shapeDListsEntry + ARRAY_COUNT(ice_sokoban_test_room_0_shapeDListsEntry)
};

RoomShapeDListsEntry ice_sokoban_test_room_0_shapeDListsEntry[1] = {
    { ice_sokoban_test_room_0_shapeHeader_entry_0_opaque, NULL }
};

Gfx ice_sokoban_test_room_0_shapeHeader_entry_0_opaque[] = {
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Ceiling_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_ceiling_002_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_floor_002_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_wall_001_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_wall_002_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_ceiling_010_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_floor_010_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_wall_019_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_wall_020_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Exit_Reception_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Door_wall_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Wall_east_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Wall_south_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Wall_west_mesh_layer_Opaque),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Ceiling_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, 120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Ceiling_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-180, 120, -440}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {180, 120, -440}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {180, 120, 40}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {-180, 120, 40}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Ceiling_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Ceiling_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Corridor_ceiling_002_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, -20, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Corridor_ceiling_002_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, -20, -440}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {-30, -20, -440}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {-30, -20, -460}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {30, -20, -460}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Corridor_ceiling_002_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_ceiling_002_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Corridor_floor_002_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Corridor_floor_002_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, -120, -460}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {-30, -120, -460}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {-30, -120, -440}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {30, -120, -440}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Corridor_floor_002_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_floor_002_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Corridor_wall_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Corridor_wall_001_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, -20, -460}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {30, -120, -460}, 0, {1008, 1008}, {129, 0, 0, 255} }},
	{{ {30, -120, -440}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {30, -20, -440}, 0, {-16, -16}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Corridor_wall_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_wall_001_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Corridor_wall_002_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-30, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -460}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Corridor_wall_002_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-30, -120, -460}, 0, {-16, 1008}, {127, 0, 0, 255} }},
	{{ {-30, -20, -460}, 0, {1008, 1008}, {127, 0, 0, 255} }},
	{{ {-30, -20, -440}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {-30, -120, -440}, 0, {-16, -16}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Corridor_wall_002_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_wall_002_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Corridor_ceiling_010_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, -20, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Corridor_ceiling_010_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, -20, 60}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {-30, -20, 60}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {-30, -20, 40}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {30, -20, 40}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Corridor_ceiling_010_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_ceiling_010_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Corridor_floor_010_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, -120, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Corridor_floor_010_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, -120, 40}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {-30, -120, 40}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {-30, -120, 60}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {30, -120, 60}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Corridor_floor_010_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_floor_010_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Corridor_wall_019_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, -120, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Corridor_wall_019_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, -20, 40}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {30, -120, 40}, 0, {1008, 1008}, {129, 0, 0, 255} }},
	{{ {30, -120, 60}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {30, -20, 60}, 0, {-16, -16}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Corridor_wall_019_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_wall_019_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Corridor_wall_020_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-30, -120, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, 60}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Corridor_wall_020_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-30, -120, 40}, 0, {-16, 1008}, {127, 0, 0, 255} }},
	{{ {-30, -20, 40}, 0, {1008, 1008}, {127, 0, 0, 255} }},
	{{ {-30, -20, 60}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {-30, -120, 60}, 0, {-16, -16}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Corridor_wall_020_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_wall_020_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Exit_Reception_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-60, -120, 160}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-60, -120, 160}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-60, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-60, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {60, -120, 160}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {60, -120, 160}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {60, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {60, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Exit_Reception_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-60, -120, 160}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {60, -120, 160}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {60, -120, 40}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {-60, -120, 40}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Exit_Reception_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Exit_Reception_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, -130, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -130, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -130, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -130, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque_vtx_0[46] = {
	{{ {-180, -120, -320}, 0, {-16, 240}, {0, 127, 0, 255} }},
	{{ {-60, -120, -440}, 0, {325, -16}, {0, 127, 0, 255} }},
	{{ {-180, -120, -440}, 0, {-16, -16}, {0, 127, 0, 255} }},
	{{ {-60, -120, -320}, 0, {325, 240}, {0, 127, 0, 255} }},
	{{ {-180, -120, -200}, 0, {-16, 496}, {0, 127, 0, 255} }},
	{{ {-60, -120, -200}, 0, {325, 496}, {0, 127, 0, 255} }},
	{{ {-180, -120, -80}, 0, {-16, 752}, {0, 127, 0, 255} }},
	{{ {-60, -120, -80}, 0, {325, 752}, {0, 127, 0, 255} }},
	{{ {-180, -120, 40}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {-60, -120, 40}, 0, {325, 1008}, {0, 127, 0, 255} }},
	{{ {60, -120, -80}, 0, {667, 752}, {0, 127, 0, 255} }},
	{{ {60, -120, 40}, 0, {667, 1008}, {0, 127, 0, 255} }},
	{{ {180, -120, -80}, 0, {1008, 752}, {0, 127, 0, 255} }},
	{{ {180, -120, 40}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {180, -120, -200}, 0, {1008, 496}, {0, 127, 0, 255} }},
	{{ {60, -120, -200}, 0, {667, 496}, {0, 127, 0, 255} }},
	{{ {180, -120, -320}, 0, {1008, 240}, {0, 127, 0, 255} }},
	{{ {60, -120, -320}, 0, {667, 240}, {0, 127, 0, 255} }},
	{{ {180, -120, -440}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {60, -120, -440}, 0, {667, -16}, {0, 127, 0, 255} }},
	{{ {-60, -120, -200}, 0, {325, 496}, {127, 0, 0, 255} }},
	{{ {-60, -120, -80}, 0, {325, 752}, {127, 0, 0, 255} }},
	{{ {-60, -130, -80}, 0, {325, 752}, {127, 0, 0, 255} }},
	{{ {-60, -130, -200}, 0, {325, 496}, {127, 0, 0, 255} }},
	{{ {-60, -120, -320}, 0, {325, 240}, {127, 0, 0, 255} }},
	{{ {-60, -130, -320}, 0, {325, 240}, {127, 0, 0, 255} }},
	{{ {60, -120, -200}, 0, {667, 496}, {129, 0, 0, 255} }},
	{{ {60, -120, -320}, 0, {667, 240}, {129, 0, 0, 255} }},
	{{ {60, -130, -320}, 0, {667, 240}, {129, 0, 0, 255} }},
	{{ {60, -130, -200}, 0, {667, 496}, {129, 0, 0, 255} }},
	{{ {60, -120, -80}, 0, {667, 752}, {129, 0, 0, 255} }},
	{{ {60, -130, -80}, 0, {667, 752}, {129, 0, 0, 255} }},
	{{ {-60, -130, -80}, 0, {325, 752}, {0, 127, 0, 255} }},
	{{ {60, -130, -80}, 0, {667, 752}, {0, 127, 0, 255} }},
	{{ {60, -130, -200}, 0, {667, 496}, {0, 127, 0, 255} }},
	{{ {-60, -130, -200}, 0, {325, 496}, {0, 127, 0, 255} }},
	{{ {60, -130, -320}, 0, {667, 240}, {0, 127, 0, 255} }},
	{{ {-60, -130, -320}, 0, {325, 240}, {0, 127, 0, 255} }},
	{{ {60, -120, -320}, 0, {667, 240}, {0, 0, 127, 255} }},
	{{ {-60, -120, -320}, 0, {325, 240}, {0, 0, 127, 255} }},
	{{ {-60, -130, -320}, 0, {325, 240}, {0, 0, 127, 255} }},
	{{ {60, -130, -320}, 0, {667, 240}, {0, 0, 127, 255} }},
	{{ {-60, -120, -80}, 0, {325, 752}, {0, 0, 129, 255} }},
	{{ {60, -120, -80}, 0, {667, 752}, {0, 0, 129, 255} }},
	{{ {60, -130, -80}, 0, {667, 752}, {0, 0, 129, 255} }},
	{{ {-60, -130, -80}, 0, {325, 752}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque_vtx_0 + 0, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(6, 5, 4, 0, 6, 7, 5, 0),
	gsSP2Triangles(8, 7, 6, 0, 8, 9, 7, 0),
	gsSP2Triangles(9, 10, 7, 0, 9, 11, 10, 0),
	gsSP2Triangles(11, 12, 10, 0, 11, 13, 12, 0),
	gsSP2Triangles(10, 12, 14, 0, 10, 14, 15, 0),
	gsSP2Triangles(15, 14, 16, 0, 15, 16, 17, 0),
	gsSP2Triangles(17, 16, 18, 0, 17, 18, 19, 0),
	gsSP2Triangles(3, 17, 19, 0, 3, 19, 1, 0),
	gsSP2Triangles(20, 21, 22, 0, 20, 22, 23, 0),
	gsSP2Triangles(24, 20, 23, 0, 24, 23, 25, 0),
	gsSP2Triangles(26, 27, 28, 0, 26, 28, 29, 0),
	gsSP2Triangles(30, 26, 29, 0, 30, 29, 31, 0),
	gsSPVertex(ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque_vtx_0 + 32, 14, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(3, 2, 4, 0, 3, 4, 5, 0),
	gsSP2Triangles(6, 7, 8, 0, 6, 8, 9, 0),
	gsSP2Triangles(10, 11, 12, 0, 10, 12, 13, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Door_wall_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Door_wall_mesh_layer_Opaque_vtx_0[12] = {
	{{ {-180, -20, -440}, 0, {-16, 496}, {0, 0, 127, 255} }},
	{{ {-35, 120, -440}, 0, {240, -16}, {0, 0, 127, 255} }},
	{{ {-180, 120, -440}, 0, {-16, -16}, {0, 0, 127, 255} }},
	{{ {-30, -20, -440}, 0, {240, 496}, {0, 0, 127, 255} }},
	{{ {-180, -120, -440}, 0, {-16, 1008}, {0, 0, 127, 255} }},
	{{ {-30, -120, -440}, 0, {240, 1008}, {0, 0, 127, 255} }},
	{{ {35, 120, -440}, 0, {496, -16}, {0, 0, 127, 255} }},
	{{ {30, -20, -440}, 0, {496, 496}, {0, 0, 127, 255} }},
	{{ {180, 120, -440}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {180, -20, -440}, 0, {1008, 496}, {0, 0, 127, 255} }},
	{{ {30, -120, -440}, 0, {496, 1008}, {0, 0, 127, 255} }},
	{{ {180, -120, -440}, 0, {1008, 1008}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Door_wall_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Door_wall_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Wall_east_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {180, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Wall_east_mesh_layer_Opaque_vtx_0[4] = {
	{{ {180, -120, -440}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {180, -120, 40}, 0, {1008, 1008}, {129, 0, 0, 255} }},
	{{ {180, 120, 40}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {180, 120, -440}, 0, {-16, -16}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Wall_east_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Wall_east_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Wall_south_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Wall_south_mesh_layer_Opaque_vtx_0[12] = {
	{{ {30, -20, 40}, 0, {667, 496}, {0, 0, 129, 255} }},
	{{ {180, -120, 40}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {30, -120, 40}, 0, {667, -16}, {0, 0, 129, 255} }},
	{{ {180, 0, 40}, 0, {1008, 496}, {0, 0, 129, 255} }},
	{{ {60, 120, 40}, 0, {667, 1008}, {0, 0, 129, 255} }},
	{{ {-60, 120, 40}, 0, {325, 1008}, {0, 0, 129, 255} }},
	{{ {-30, -20, 40}, 0, {325, 496}, {0, 0, 129, 255} }},
	{{ {-180, 120, 40}, 0, {-16, 1008}, {0, 0, 129, 255} }},
	{{ {-180, 0, 40}, 0, {-16, 496}, {0, 0, 129, 255} }},
	{{ {-30, -120, 40}, 0, {325, -16}, {0, 0, 129, 255} }},
	{{ {-180, -120, 40}, 0, {-16, -16}, {0, 0, 129, 255} }},
	{{ {180, 120, 40}, 0, {1008, 1008}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Wall_south_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Wall_south_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 5, 4, 0, 0),
	gsSP2Triangles(5, 0, 6, 0, 7, 5, 6, 0),
	gsSP2Triangles(7, 6, 8, 0, 8, 6, 9, 0),
	gsSP2Triangles(8, 9, 10, 0, 4, 11, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_0_dl_Wall_west_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, 40}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -440}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_0_dl_Wall_west_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-180, -120, 40}, 0, {-16, 1008}, {127, 0, 0, 255} }},
	{{ {-180, -120, -440}, 0, {1008, 1008}, {127, 0, 0, 255} }},
	{{ {-180, 120, -440}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {-180, 120, 40}, 0, {-16, -16}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_0_dl_Wall_west_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_0_dl_Wall_west_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Gfx mat_ice_sokoban_test_room_0_dl_Exit_reception_layerOpaque[] = {
	gsSPLoadGeometryMode(G_SHADING_SMOOTH | G_CULL_BACK | G_FOG | G_SHADE | G_ZBUFFER | G_LIGHTING),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, 1, COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED),
	gsSPSetOtherMode(G_SETOTHERMODE_H, 4, 20, G_TL_TILE | G_TP_PERSP | G_TD_CLAMP | G_CK_NONE | G_CYC_2CYCLE | G_AD_NOISE | G_TF_BILERP | G_CD_MAGICSQ | G_TC_FILT | G_PM_NPRIMITIVE | G_TT_NONE),
	gsSPSetOtherMode(G_SETOTHERMODE_L, 0, 32, G_RM_AA_ZB_OPA_SURF2 | G_AC_NONE | G_RM_FOG_SHADE_A | G_ZS_PIXEL),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Ceiling_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Ceiling_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_008_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Ceiling_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Corridor_ceiling_002_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_ceiling_002_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_ceiling_002_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Corridor_floor_002_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_floor_002_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_floor_002_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Corridor_wall_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_wall_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_wall_001_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Corridor_wall_002_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_wall_002_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_wall_002_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Corridor_ceiling_010_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_ceiling_010_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_ceiling_010_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Corridor_floor_010_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_floor_010_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_floor_010_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Corridor_wall_019_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_wall_019_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_wall_019_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Corridor_wall_020_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Corridor_wall_020_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Corridor_wall_020_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Exit_Reception_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Exit_Reception_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Exit_reception_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Exit_Reception_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Floor_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Door_wall_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Door_wall_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_009_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Door_wall_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Wall_east_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Wall_east_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_007_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Wall_east_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Wall_south_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Wall_south_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_007_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Wall_south_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_0_dl_Wall_west_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_0_dl_Wall_west_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_007_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_0_dl_Wall_west_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};


#include "ice_sokoban_test_scene.h"

/**
 * Header Child Day (Default)
*/
#define LENGTH_ICE_SOKOBAN_TEST_ROOM_9_HEADER00_ACTORLIST 3
SceneCmd ice_sokoban_test_room_9_header00[] = {
    SCENE_CMD_ROOM_SHAPE(&ice_sokoban_test_room_9_shapeHeader),
    SCENE_CMD_ECHO_SETTINGS(0x00),
    SCENE_CMD_ROOM_BEHAVIOR(0x00, 0x00, false, false),
    SCENE_CMD_SKYBOX_DISABLES(false, false),
    SCENE_CMD_TIME_SETTINGS(255, 255, 0),
    SCENE_CMD_ACTOR_LIST(LENGTH_ICE_SOKOBAN_TEST_ROOM_9_HEADER00_ACTORLIST, ice_sokoban_test_room_9_header00_actorList),
    SCENE_CMD_END(),
};

ActorEntry ice_sokoban_test_room_9_header00_actorList[LENGTH_ICE_SOKOBAN_TEST_ROOM_9_HEADER00_ACTORLIST] = {
    // Custom Actor
    {
        /* Actor ID   */ ACTOR_BG_ICE_GENERIC,
        /* Position   */ { 4293, -610, 927 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0000
    },

    // Custom Actor
    {
        /* Actor ID   */ ACTOR_BG_ICE_GENERIC,
        /* Position   */ { 3933, -610, 567 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0000
    },

    // Dungeon Switches
    {
        /* Actor ID   */ ACTOR_OBJ_SWITCH,
        /* Position   */ { 4173, -610, 807 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x720
    },
};

RoomShapeNormal ice_sokoban_test_room_9_shapeHeader = {
    ROOM_SHAPE_TYPE_NORMAL,
    ARRAY_COUNT(ice_sokoban_test_room_9_shapeDListsEntry),
    ice_sokoban_test_room_9_shapeDListsEntry,
    ice_sokoban_test_room_9_shapeDListsEntry + ARRAY_COUNT(ice_sokoban_test_room_9_shapeDListsEntry)
};

RoomShapeDListsEntry ice_sokoban_test_room_9_shapeDListsEntry[1] = {
    { ice_sokoban_test_room_9_shapeHeader_entry_0_opaque, NULL }
};

Gfx ice_sokoban_test_room_9_shapeHeader_entry_0_opaque[] = {
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Ceiling_007_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_ceiling_016_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_floor_016_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_wall_031_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_wall_032_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_ceiling_017_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_floor_017_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_wall_033_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_wall_034_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Plane_005_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Door_wall_012_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Door_wall_013_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Wall_east_007_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Wall_west_007_mesh_layer_Opaque),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Ceiling_007_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3753, -360, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -360, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -360, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -360, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -360, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -360, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -360, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -360, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Ceiling_007_mesh_layer_Opaque_vtx_0[4] = {
	{{ {4593, -360, 1167}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {3753, -360, 1167}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {3753, -360, 327}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {4593, -360, 327}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Ceiling_007_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Ceiling_007_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Corridor_ceiling_016_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {4473, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4473, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4473, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4473, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Corridor_ceiling_016_mesh_layer_Opaque_vtx_0[4] = {
	{{ {4473, -500, 777}, 0, {-16, 2032}, {0, 129, 0, 255} }},
	{{ {4473, -500, 717}, 0, {1008, 2032}, {0, 129, 0, 255} }},
	{{ {4493, -500, 717}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {4493, -500, 777}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Corridor_ceiling_016_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_ceiling_016_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Corridor_floor_016_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {4473, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4473, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4473, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4473, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Corridor_floor_016_mesh_layer_Opaque_vtx_0[4] = {
	{{ {4493, -600, 777}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {4493, -600, 717}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {4473, -600, 717}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {4473, -600, 777}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Corridor_floor_016_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_floor_016_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Corridor_wall_031_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {4473, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4473, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4473, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4473, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Corridor_wall_031_mesh_layer_Opaque_vtx_0[4] = {
	{{ {4493, -500, 777}, 0, {-16, 2032}, {0, 0, 129, 255} }},
	{{ {4493, -600, 777}, 0, {1008, 2032}, {0, 0, 129, 255} }},
	{{ {4473, -600, 777}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {4473, -500, 777}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Corridor_wall_031_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_wall_031_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Corridor_wall_032_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {4473, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4473, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4473, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4473, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4493, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Corridor_wall_032_mesh_layer_Opaque_vtx_0[4] = {
	{{ {4493, -600, 717}, 0, {-16, 2032}, {0, 0, 127, 255} }},
	{{ {4493, -500, 717}, 0, {1008, 2032}, {0, 0, 127, 255} }},
	{{ {4473, -500, 717}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {4473, -600, 717}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Corridor_wall_032_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_wall_032_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Corridor_ceiling_017_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3733, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3733, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3733, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3733, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Corridor_ceiling_017_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3733, -500, 777}, 0, {-16, 2032}, {0, 129, 0, 255} }},
	{{ {3733, -500, 717}, 0, {1008, 2032}, {0, 129, 0, 255} }},
	{{ {3753, -500, 717}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {3753, -500, 777}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Corridor_ceiling_017_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_ceiling_017_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Corridor_floor_017_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3733, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3733, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3733, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3733, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Corridor_floor_017_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3753, -600, 777}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {3753, -600, 717}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {3733, -600, 717}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {3733, -600, 777}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Corridor_floor_017_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_floor_017_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Corridor_wall_033_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3733, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3733, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3733, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3733, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -500, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 777}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Corridor_wall_033_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3753, -500, 777}, 0, {-16, 2032}, {0, 0, 129, 255} }},
	{{ {3753, -600, 777}, 0, {1008, 2032}, {0, 0, 129, 255} }},
	{{ {3733, -600, 777}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {3733, -500, 777}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Corridor_wall_033_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_wall_033_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Corridor_wall_034_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3733, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3733, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3733, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3733, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -500, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 717}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Corridor_wall_034_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3753, -600, 717}, 0, {-16, 2032}, {0, 0, 127, 255} }},
	{{ {3753, -500, 717}, 0, {1008, 2032}, {0, 0, 127, 255} }},
	{{ {3733, -500, 717}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {3733, -600, 717}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Corridor_wall_034_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_wall_034_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Plane_005_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3753, -600, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -600, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -600, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -600, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -600, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Plane_005_mesh_layer_Opaque_vtx_0[93] = {
	{{ {3753, -600, 447}, 0, {-16, 130}, {0, 127, 0, 255} }},
	{{ {3873, -600, 327}, 0, {130, -16}, {0, 127, 0, 255} }},
	{{ {3753, -600, 327}, 0, {-16, -16}, {0, 127, 0, 255} }},
	{{ {3873, -600, 447}, 0, {130, 130}, {0, 127, 0, 255} }},
	{{ {3753, -600, 567}, 0, {-16, 277}, {0, 127, 0, 255} }},
	{{ {3873, -600, 567}, 0, {130, 277}, {0, 127, 0, 255} }},
	{{ {3753, -600, 687}, 0, {-16, 423}, {0, 127, 0, 255} }},
	{{ {3873, -600, 687}, 0, {130, 423}, {0, 127, 0, 255} }},
	{{ {3753, -600, 807}, 0, {-16, 569}, {0, 127, 0, 255} }},
	{{ {3873, -600, 807}, 0, {130, 569}, {0, 127, 0, 255} }},
	{{ {3753, -600, 927}, 0, {-16, 715}, {0, 127, 0, 255} }},
	{{ {3873, -600, 927}, 0, {130, 715}, {0, 127, 0, 255} }},
	{{ {3753, -600, 1047}, 0, {-16, 862}, {0, 127, 0, 255} }},
	{{ {3873, -600, 1047}, 0, {130, 862}, {0, 127, 0, 255} }},
	{{ {3753, -600, 1167}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {3873, -600, 1167}, 0, {130, 1008}, {0, 127, 0, 255} }},
	{{ {3993, -600, 1047}, 0, {277, 862}, {0, 127, 0, 255} }},
	{{ {3993, -600, 1167}, 0, {277, 1008}, {0, 127, 0, 255} }},
	{{ {4113, -600, 1047}, 0, {423, 862}, {0, 127, 0, 255} }},
	{{ {4113, -600, 1167}, 0, {423, 1008}, {0, 127, 0, 255} }},
	{{ {4233, -600, 1047}, 0, {569, 862}, {0, 127, 0, 255} }},
	{{ {4233, -600, 1167}, 0, {569, 1008}, {0, 127, 0, 255} }},
	{{ {4353, -600, 1047}, 0, {715, 862}, {0, 127, 0, 255} }},
	{{ {4353, -600, 1167}, 0, {715, 1008}, {0, 127, 0, 255} }},
	{{ {4473, -600, 1047}, 0, {862, 862}, {0, 127, 0, 255} }},
	{{ {4473, -600, 1167}, 0, {862, 1008}, {0, 127, 0, 255} }},
	{{ {4593, -600, 1047}, 0, {1008, 862}, {0, 127, 0, 255} }},
	{{ {4593, -600, 1167}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {4593, -600, 927}, 0, {1008, 715}, {0, 127, 0, 255} }},
	{{ {4473, -600, 927}, 0, {862, 715}, {0, 127, 0, 255} }},
	{{ {4593, -600, 807}, 0, {1008, 569}, {0, 127, 0, 255} }},
	{{ {4473, -600, 807}, 0, {862, 569}, {0, 127, 0, 255} }},
	{{ {4473, -600, 807}, 0, {862, 569}, {0, 127, 0, 255} }},
	{{ {4593, -600, 807}, 0, {1008, 569}, {0, 127, 0, 255} }},
	{{ {4593, -600, 687}, 0, {1008, 423}, {0, 127, 0, 255} }},
	{{ {4473, -600, 687}, 0, {862, 423}, {0, 127, 0, 255} }},
	{{ {4593, -600, 567}, 0, {1008, 277}, {0, 127, 0, 255} }},
	{{ {4473, -600, 567}, 0, {862, 277}, {0, 127, 0, 255} }},
	{{ {4593, -600, 447}, 0, {1008, 130}, {0, 127, 0, 255} }},
	{{ {4473, -600, 447}, 0, {862, 130}, {0, 127, 0, 255} }},
	{{ {4593, -600, 327}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {4473, -600, 327}, 0, {862, -16}, {0, 127, 0, 255} }},
	{{ {4353, -600, 447}, 0, {715, 130}, {0, 127, 0, 255} }},
	{{ {4353, -600, 327}, 0, {715, -16}, {0, 127, 0, 255} }},
	{{ {4233, -600, 447}, 0, {569, 130}, {0, 127, 0, 255} }},
	{{ {4233, -600, 327}, 0, {569, -16}, {0, 127, 0, 255} }},
	{{ {4113, -600, 447}, 0, {423, 130}, {0, 127, 0, 255} }},
	{{ {4113, -600, 327}, 0, {423, -16}, {0, 127, 0, 255} }},
	{{ {3993, -600, 447}, 0, {277, 130}, {0, 127, 0, 255} }},
	{{ {3993, -600, 327}, 0, {277, -16}, {0, 127, 0, 255} }},
	{{ {3873, -600, 447}, 0, {130, 130}, {0, 127, 0, 255} }},
	{{ {3873, -600, 327}, 0, {130, -16}, {0, 127, 0, 255} }},
	{{ {3873, -600, 567}, 0, {130, 277}, {0, 127, 0, 255} }},
	{{ {3993, -600, 567}, 0, {277, 277}, {0, 127, 0, 255} }},
	{{ {3873, -600, 687}, 0, {130, 423}, {0, 127, 0, 255} }},
	{{ {3993, -600, 687}, 0, {277, 423}, {0, 127, 0, 255} }},
	{{ {3873, -600, 807}, 0, {130, 569}, {0, 127, 0, 255} }},
	{{ {3993, -600, 807}, 0, {277, 569}, {0, 127, 0, 255} }},
	{{ {3873, -600, 927}, 0, {130, 715}, {0, 127, 0, 255} }},
	{{ {3993, -600, 927}, 0, {277, 715}, {0, 127, 0, 255} }},
	{{ {3873, -600, 1047}, 0, {130, 862}, {0, 127, 0, 255} }},
	{{ {3993, -600, 1047}, 0, {277, 862}, {0, 127, 0, 255} }},
	{{ {4113, -600, 927}, 0, {423, 715}, {0, 127, 0, 255} }},
	{{ {4113, -600, 1047}, 0, {423, 862}, {0, 127, 0, 255} }},
	{{ {4113, -600, 1047}, 0, {423, 862}, {0, 127, 0, 255} }},
	{{ {4233, -600, 927}, 0, {569, 715}, {0, 127, 0, 255} }},
	{{ {4113, -600, 927}, 0, {423, 715}, {0, 127, 0, 255} }},
	{{ {4233, -600, 1047}, 0, {569, 862}, {0, 127, 0, 255} }},
	{{ {4353, -600, 927}, 0, {715, 715}, {0, 127, 0, 255} }},
	{{ {4353, -600, 1047}, 0, {715, 862}, {0, 127, 0, 255} }},
	{{ {4473, -600, 927}, 0, {862, 715}, {0, 127, 0, 255} }},
	{{ {4473, -600, 1047}, 0, {862, 862}, {0, 127, 0, 255} }},
	{{ {4473, -600, 807}, 0, {862, 569}, {0, 127, 0, 255} }},
	{{ {4353, -600, 807}, 0, {715, 569}, {0, 127, 0, 255} }},
	{{ {4473, -600, 687}, 0, {862, 423}, {0, 127, 0, 255} }},
	{{ {4353, -600, 687}, 0, {715, 423}, {0, 127, 0, 255} }},
	{{ {4473, -600, 567}, 0, {862, 277}, {0, 127, 0, 255} }},
	{{ {4353, -600, 567}, 0, {715, 277}, {0, 127, 0, 255} }},
	{{ {4473, -600, 447}, 0, {862, 130}, {0, 127, 0, 255} }},
	{{ {4353, -600, 447}, 0, {715, 130}, {0, 127, 0, 255} }},
	{{ {4233, -600, 567}, 0, {569, 277}, {0, 127, 0, 255} }},
	{{ {4233, -600, 447}, 0, {569, 130}, {0, 127, 0, 255} }},
	{{ {4113, -600, 567}, 0, {423, 277}, {0, 127, 0, 255} }},
	{{ {4113, -600, 447}, 0, {423, 130}, {0, 127, 0, 255} }},
	{{ {3993, -600, 567}, 0, {277, 277}, {0, 127, 0, 255} }},
	{{ {3993, -600, 447}, 0, {277, 130}, {0, 127, 0, 255} }},
	{{ {3993, -600, 687}, 0, {277, 423}, {0, 127, 0, 255} }},
	{{ {4113, -600, 687}, 0, {423, 423}, {0, 127, 0, 255} }},
	{{ {3993, -600, 807}, 0, {277, 569}, {0, 127, 0, 255} }},
	{{ {4113, -600, 807}, 0, {423, 569}, {0, 127, 0, 255} }},
	{{ {3993, -600, 927}, 0, {277, 715}, {0, 127, 0, 255} }},
	{{ {4233, -600, 807}, 0, {569, 569}, {0, 127, 0, 255} }},
	{{ {4233, -600, 687}, 0, {569, 423}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Plane_005_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Plane_005_mesh_layer_Opaque_vtx_0 + 0, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(6, 5, 4, 0, 6, 7, 5, 0),
	gsSP2Triangles(8, 7, 6, 0, 8, 9, 7, 0),
	gsSP2Triangles(10, 9, 8, 0, 10, 11, 9, 0),
	gsSP2Triangles(12, 11, 10, 0, 12, 13, 11, 0),
	gsSP2Triangles(14, 13, 12, 0, 14, 15, 13, 0),
	gsSP2Triangles(15, 16, 13, 0, 15, 17, 16, 0),
	gsSP2Triangles(17, 18, 16, 0, 17, 19, 18, 0),
	gsSP2Triangles(19, 20, 18, 0, 19, 21, 20, 0),
	gsSP2Triangles(21, 22, 20, 0, 21, 23, 22, 0),
	gsSP2Triangles(23, 24, 22, 0, 23, 25, 24, 0),
	gsSP2Triangles(25, 26, 24, 0, 25, 27, 26, 0),
	gsSP2Triangles(24, 26, 28, 0, 24, 28, 29, 0),
	gsSP2Triangles(29, 28, 30, 0, 29, 30, 31, 0),
	gsSPVertex(ice_sokoban_test_room_9_dl_Plane_005_mesh_layer_Opaque_vtx_0 + 32, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(3, 2, 4, 0, 3, 4, 5, 0),
	gsSP2Triangles(5, 4, 6, 0, 5, 6, 7, 0),
	gsSP2Triangles(7, 6, 8, 0, 7, 8, 9, 0),
	gsSP2Triangles(10, 7, 9, 0, 10, 9, 11, 0),
	gsSP2Triangles(12, 10, 11, 0, 12, 11, 13, 0),
	gsSP2Triangles(14, 12, 13, 0, 14, 13, 15, 0),
	gsSP2Triangles(16, 14, 15, 0, 16, 15, 17, 0),
	gsSP2Triangles(18, 16, 17, 0, 18, 17, 19, 0),
	gsSP2Triangles(20, 16, 18, 0, 20, 21, 16, 0),
	gsSP2Triangles(22, 21, 20, 0, 22, 23, 21, 0),
	gsSP2Triangles(24, 23, 22, 0, 24, 25, 23, 0),
	gsSP2Triangles(26, 25, 24, 0, 26, 27, 25, 0),
	gsSP2Triangles(28, 27, 26, 0, 28, 29, 27, 0),
	gsSP2Triangles(29, 30, 27, 0, 29, 31, 30, 0),
	gsSPVertex(ice_sokoban_test_room_9_dl_Plane_005_mesh_layer_Opaque_vtx_0 + 64, 29, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(3, 4, 1, 0, 3, 5, 4, 0),
	gsSP2Triangles(5, 6, 4, 0, 5, 7, 6, 0),
	gsSP2Triangles(4, 6, 8, 0, 4, 8, 9, 0),
	gsSP2Triangles(9, 8, 10, 0, 9, 10, 11, 0),
	gsSP2Triangles(11, 10, 12, 0, 11, 12, 13, 0),
	gsSP2Triangles(13, 12, 14, 0, 13, 14, 15, 0),
	gsSP2Triangles(16, 13, 15, 0, 16, 15, 17, 0),
	gsSP2Triangles(18, 16, 17, 0, 18, 17, 19, 0),
	gsSP2Triangles(20, 18, 19, 0, 20, 19, 21, 0),
	gsSP2Triangles(22, 18, 20, 0, 22, 23, 18, 0),
	gsSP2Triangles(24, 23, 22, 0, 24, 25, 23, 0),
	gsSP2Triangles(26, 25, 24, 0, 26, 2, 25, 0),
	gsSP2Triangles(2, 27, 25, 0, 2, 1, 27, 0),
	gsSP2Triangles(1, 9, 27, 0, 1, 4, 9, 0),
	gsSP2Triangles(27, 9, 11, 0, 27, 11, 28, 0),
	gsSP2Triangles(28, 11, 13, 0, 28, 13, 16, 0),
	gsSP2Triangles(23, 28, 16, 0, 23, 16, 18, 0),
	gsSP2Triangles(25, 28, 23, 0, 25, 27, 28, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Door_wall_012_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3753, -600, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -360, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -360, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -360, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -360, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Door_wall_012_mesh_layer_Opaque_vtx_0[12] = {
	{{ {3753, -500, 1167}, 0, {-16, 1008}, {127, 0, 0, 255} }},
	{{ {3753, -360, 782}, 0, {240, -16}, {127, 0, 0, 255} }},
	{{ {3753, -360, 1167}, 0, {-16, -16}, {127, 0, 0, 255} }},
	{{ {3753, -500, 777}, 0, {240, 1008}, {127, 0, 0, 255} }},
	{{ {3753, -600, 1167}, 0, {-16, 2032}, {127, 0, 0, 255} }},
	{{ {3753, -600, 777}, 0, {240, 2032}, {127, 0, 0, 255} }},
	{{ {3753, -360, 712}, 0, {496, -16}, {127, 0, 0, 255} }},
	{{ {3753, -500, 717}, 0, {496, 1008}, {127, 0, 0, 255} }},
	{{ {3753, -360, 327}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {3753, -500, 327}, 0, {1008, 1008}, {127, 0, 0, 255} }},
	{{ {3753, -600, 717}, 0, {496, 2032}, {127, 0, 0, 255} }},
	{{ {3753, -600, 327}, 0, {1008, 2032}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Door_wall_012_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Door_wall_012_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Door_wall_013_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {4593, -600, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -360, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -360, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -600, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -600, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -360, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -360, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -600, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Door_wall_013_mesh_layer_Opaque_vtx_0[12] = {
	{{ {4593, -500, 327}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {4593, -360, 712}, 0, {240, -16}, {129, 0, 0, 255} }},
	{{ {4593, -360, 327}, 0, {-16, -16}, {129, 0, 0, 255} }},
	{{ {4593, -500, 717}, 0, {240, 1008}, {129, 0, 0, 255} }},
	{{ {4593, -600, 327}, 0, {-16, 2032}, {129, 0, 0, 255} }},
	{{ {4593, -600, 717}, 0, {240, 2032}, {129, 0, 0, 255} }},
	{{ {4593, -360, 782}, 0, {496, -16}, {129, 0, 0, 255} }},
	{{ {4593, -500, 777}, 0, {496, 1008}, {129, 0, 0, 255} }},
	{{ {4593, -360, 1167}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {4593, -500, 1167}, 0, {1008, 1008}, {129, 0, 0, 255} }},
	{{ {4593, -600, 777}, 0, {496, 2032}, {129, 0, 0, 255} }},
	{{ {4593, -600, 1167}, 0, {1008, 2032}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Door_wall_013_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Door_wall_013_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Wall_east_007_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {4593, -600, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -360, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -360, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -600, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -360, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -360, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 327}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Wall_east_007_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3753, -600, 327}, 0, {-16, 2032}, {255, 255, 255, 255} }},
	{{ {4593, -600, 327}, 0, {2032, 2032}, {255, 255, 255, 255} }},
	{{ {4593, -360, 327}, 0, {2032, -16}, {255, 255, 255, 255} }},
	{{ {3753, -360, 327}, 0, {-16, -16}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Wall_east_007_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Wall_east_007_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_9_dl_Wall_west_007_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {4593, -600, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -360, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -360, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -600, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {4593, -360, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -360, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3753, -600, 1167}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_9_dl_Wall_west_007_mesh_layer_Opaque_vtx_0[4] = {
	{{ {4593, -600, 1167}, 0, {-16, 2032}, {255, 255, 255, 255} }},
	{{ {3753, -600, 1167}, 0, {2032, 2032}, {255, 255, 255, 255} }},
	{{ {3753, -360, 1167}, 0, {2032, -16}, {255, 255, 255, 255} }},
	{{ {4593, -360, 1167}, 0, {-16, -16}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_9_dl_Wall_west_007_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_9_dl_Wall_west_007_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Ceiling_007_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Ceiling_007_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ceilings_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Ceiling_007_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Corridor_ceiling_016_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_ceiling_016_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_ceiling_016_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Corridor_floor_016_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_floor_016_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_floor_016_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Corridor_wall_031_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_wall_031_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_wall_031_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Corridor_wall_032_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_wall_032_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_wall_032_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Corridor_ceiling_017_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_ceiling_017_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_ceiling_017_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Corridor_floor_017_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_floor_017_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_floor_017_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Corridor_wall_033_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_wall_033_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_wall_033_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Corridor_wall_034_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Corridor_wall_034_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Corridor_wall_034_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Plane_005_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Plane_005_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Plane_005_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Door_wall_012_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Door_wall_012_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Puzzle_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Door_wall_012_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Door_wall_013_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Door_wall_013_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Puzzle_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Door_wall_013_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Wall_east_007_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Wall_east_007_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Wall_east_007_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_9_dl_Wall_west_007_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_9_dl_Wall_west_007_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_9_dl_Wall_west_007_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};


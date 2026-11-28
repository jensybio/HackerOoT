#include "ice_sokoban_test_scene.h"

/**
 * Header Child Day (Default)
*/
#define LENGTH_ICE_SOKOBAN_TEST_ROOM_6_HEADER00_OBJECTLIST 2
#define LENGTH_ICE_SOKOBAN_TEST_ROOM_6_HEADER00_ACTORLIST 8
SceneCmd ice_sokoban_test_room_6_header00[] = {
    SCENE_CMD_ROOM_SHAPE(&ice_sokoban_test_room_6_shapeHeader),
    SCENE_CMD_ECHO_SETTINGS(0x00),
    SCENE_CMD_ROOM_BEHAVIOR(0x00, 0x00, false, false),
    SCENE_CMD_SKYBOX_DISABLES(false, false),
    SCENE_CMD_TIME_SETTINGS(255, 255, 0),
    SCENE_CMD_OBJECT_LIST(LENGTH_ICE_SOKOBAN_TEST_ROOM_6_HEADER00_OBJECTLIST, ice_sokoban_test_room_6_header00_objectList),
    SCENE_CMD_ACTOR_LIST(LENGTH_ICE_SOKOBAN_TEST_ROOM_6_HEADER00_ACTORLIST, ice_sokoban_test_room_6_header00_actorList),
    SCENE_CMD_END(),
};

s16 ice_sokoban_test_room_6_header00_objectList[LENGTH_ICE_SOKOBAN_TEST_ROOM_6_HEADER00_OBJECTLIST] = {
    OBJECT_ICE_OBJECTS,
    OBJECT_BOX,
};

ActorEntry ice_sokoban_test_room_6_header00_actorList[LENGTH_ICE_SOKOBAN_TEST_ROOM_6_HEADER00_ACTORLIST] = {
    // Custom Actor
    {
        /* Actor ID   */ ACTOR_BG_ICE_GENERIC,
        /* Position   */ { 1040, -610, -600 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0000
    },

    // Custom Actor
    {
        /* Actor ID   */ ACTOR_BG_ICE_GENERIC,
        /* Position   */ { 680, -610, -960 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0000
    },

    // Custom Actor
    {
        /* Actor ID   */ ACTOR_BG_ICE_GENERIC,
        /* Position   */ { 2960, -610, -2790 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0000
    },

    // Custom Actor
    {
        /* Actor ID   */ ACTOR_BG_ICE_GENERIC,
        /* Position   */ { 2720, -610, -2790 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0000
    },

    // Treasure Chest
    {
        /* Actor ID   */ ACTOR_EN_BOX,
        /* Position   */ { 2960, -600, -3340 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(180.000), 0x0 },
        /* Parameters */ (0x5000 | (((0x4E << 5) & 0x0FE0)))
    },

    // Dungeon Switches
    {
        /* Actor ID   */ ACTOR_OBJ_SWITCH,
        /* Position   */ { 920, -610, -720 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x620
    },

    // Dungeon Switches
    {
        /* Actor ID   */ ACTOR_OBJ_SWITCH,
        /* Position   */ { 3200, -610, -2790 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x720
    },

    // Dungeon Switches
    {
        /* Actor ID   */ ACTOR_OBJ_SWITCH,
        /* Position   */ { 3080, -610, -2670 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x820
    },
};

RoomShapeNormal ice_sokoban_test_room_6_shapeHeader = {
    ROOM_SHAPE_TYPE_NORMAL,
    ARRAY_COUNT(ice_sokoban_test_room_6_shapeDListsEntry),
    ice_sokoban_test_room_6_shapeDListsEntry,
    ice_sokoban_test_room_6_shapeDListsEntry + ARRAY_COUNT(ice_sokoban_test_room_6_shapeDListsEntry)
};

RoomShapeDListsEntry ice_sokoban_test_room_6_shapeDListsEntry[1] = {
    { ice_sokoban_test_room_6_shapeHeader_entry_0_opaque, NULL }
};

Gfx ice_sokoban_test_room_6_shapeHeader_entry_0_opaque[] = {
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Ceiling_005_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Ceiling_006_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_ceiling_012_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_floor_012_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_023_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_024_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_ceiling_013_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_floor_013_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_025_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_026_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_ceiling_014_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_floor_014_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_027_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_028_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_ceiling_015_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_floor_015_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_029_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_030_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_ceiling_018_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_floor_018_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_035_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_036_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_ceiling_019_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_floor_019_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_037_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_038_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Floor_006_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_006_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_007_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_008_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_009_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_010_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_011_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Door_wall_008_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Door_wall_009_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Wall_east_005_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Wall_west_005_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Door_wall_010_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Door_wall_011_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Wall_east_006_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Wall_west_006_mesh_layer_Opaque),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Ceiling_005_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {500, -360, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -360, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -360, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -360, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -360, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -360, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -360, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -360, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Ceiling_005_mesh_layer_Opaque_vtx_0[4] = {
	{{ {1220, -360, -420}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {500, -360, -420}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {500, -360, -1140}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {1220, -360, -1140}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Ceiling_005_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Ceiling_005_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Ceiling_006_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2540, -360, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -360, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -360, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -360, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -360, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -360, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -360, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -360, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Ceiling_006_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3380, -360, -2370}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {2540, -360, -2370}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {2540, -360, -3210}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {3380, -360, -3210}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Ceiling_006_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Ceiling_006_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_ceiling_012_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1220, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_ceiling_012_mesh_layer_Opaque_vtx_0[4] = {
	{{ {1220, -500, -750}, 0, {-16, 2032}, {0, 129, 0, 255} }},
	{{ {1220, -500, -810}, 0, {1008, 2032}, {0, 129, 0, 255} }},
	{{ {1240, -500, -810}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {1240, -500, -750}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_ceiling_012_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_ceiling_012_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_floor_012_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1220, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_floor_012_mesh_layer_Opaque_vtx_0[4] = {
	{{ {1240, -600, -750}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {1240, -600, -810}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {1220, -600, -810}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {1220, -600, -750}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_floor_012_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_floor_012_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_023_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1220, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_023_mesh_layer_Opaque_vtx_0[4] = {
	{{ {1240, -500, -750}, 0, {-16, 2032}, {0, 0, 129, 255} }},
	{{ {1240, -600, -750}, 0, {1008, 2032}, {0, 0, 129, 255} }},
	{{ {1220, -600, -750}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {1220, -500, -750}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_023_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_023_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_024_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1220, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1240, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_024_mesh_layer_Opaque_vtx_0[4] = {
	{{ {1240, -600, -810}, 0, {-16, 2032}, {0, 0, 127, 255} }},
	{{ {1240, -500, -810}, 0, {1008, 2032}, {0, 0, 127, 255} }},
	{{ {1220, -500, -810}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {1220, -600, -810}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_024_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_024_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_ceiling_013_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {480, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_ceiling_013_mesh_layer_Opaque_vtx_0[4] = {
	{{ {480, -500, -750}, 0, {-16, 2032}, {0, 129, 0, 255} }},
	{{ {480, -500, -810}, 0, {1008, 2032}, {0, 129, 0, 255} }},
	{{ {500, -500, -810}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {500, -500, -750}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_ceiling_013_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_ceiling_013_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_floor_013_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {480, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_floor_013_mesh_layer_Opaque_vtx_0[4] = {
	{{ {500, -600, -750}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {500, -600, -810}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {480, -600, -810}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {480, -600, -750}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_floor_013_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_floor_013_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_025_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {480, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -500, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -750}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_025_mesh_layer_Opaque_vtx_0[4] = {
	{{ {500, -500, -750}, 0, {-16, 2032}, {0, 0, 129, 255} }},
	{{ {500, -600, -750}, 0, {1008, 2032}, {0, 0, 129, 255} }},
	{{ {480, -600, -750}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {480, -500, -750}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_025_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_025_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_026_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {480, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -500, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -810}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_026_mesh_layer_Opaque_vtx_0[4] = {
	{{ {500, -600, -810}, 0, {-16, 2032}, {0, 0, 127, 255} }},
	{{ {500, -500, -810}, 0, {1008, 2032}, {0, 0, 127, 255} }},
	{{ {480, -500, -810}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {480, -600, -810}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_026_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_026_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_ceiling_014_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3380, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_ceiling_014_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3380, -500, -2760}, 0, {-16, 2032}, {0, 129, 0, 255} }},
	{{ {3380, -500, -2820}, 0, {1008, 2032}, {0, 129, 0, 255} }},
	{{ {3400, -500, -2820}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {3400, -500, -2760}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_ceiling_014_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_ceiling_014_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_floor_014_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3380, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_floor_014_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3400, -600, -2760}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {3400, -600, -2820}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {3380, -600, -2820}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {3380, -600, -2760}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_floor_014_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_floor_014_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_027_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3380, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_027_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3400, -500, -2760}, 0, {-16, 2032}, {0, 0, 129, 255} }},
	{{ {3400, -600, -2760}, 0, {1008, 2032}, {0, 0, 129, 255} }},
	{{ {3380, -600, -2760}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {3380, -500, -2760}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_027_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_027_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_028_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3380, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3400, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_028_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3400, -600, -2820}, 0, {-16, 2032}, {0, 0, 127, 255} }},
	{{ {3400, -500, -2820}, 0, {1008, 2032}, {0, 0, 127, 255} }},
	{{ {3380, -500, -2820}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {3380, -600, -2820}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_028_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_028_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_ceiling_015_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2520, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2520, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2520, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2520, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_ceiling_015_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2520, -500, -2760}, 0, {-16, 2032}, {0, 129, 0, 255} }},
	{{ {2520, -500, -2820}, 0, {1008, 2032}, {0, 129, 0, 255} }},
	{{ {2540, -500, -2820}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {2540, -500, -2760}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_ceiling_015_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_ceiling_015_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_floor_015_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2520, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2520, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2520, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2520, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_floor_015_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2540, -600, -2760}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {2540, -600, -2820}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {2520, -600, -2820}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {2520, -600, -2760}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_floor_015_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_floor_015_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_029_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2520, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2520, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2520, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2520, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -500, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -2760}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_029_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2540, -500, -2760}, 0, {-16, 2032}, {0, 0, 129, 255} }},
	{{ {2540, -600, -2760}, 0, {1008, 2032}, {0, 0, 129, 255} }},
	{{ {2520, -600, -2760}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {2520, -500, -2760}, 0, {-16, -16}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_029_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_029_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_030_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2520, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2520, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2520, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2520, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -500, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -2820}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_030_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2540, -600, -2820}, 0, {-16, 2032}, {0, 0, 127, 255} }},
	{{ {2540, -500, -2820}, 0, {1008, 2032}, {0, 0, 127, 255} }},
	{{ {2520, -500, -2820}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {2520, -600, -2820}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_030_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_030_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_ceiling_018_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2930, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_ceiling_018_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2930, -500, -3230}, 0, {-16, 2032}, {0, 129, 0, 255} }},
	{{ {2990, -500, -3230}, 0, {1008, 2032}, {0, 129, 0, 255} }},
	{{ {2990, -500, -3210}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {2930, -500, -3210}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_ceiling_018_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_ceiling_018_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_floor_018_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2930, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_floor_018_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2930, -600, -3210}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {2990, -600, -3210}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {2990, -600, -3230}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {2930, -600, -3230}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_floor_018_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_floor_018_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_035_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2930, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_035_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2930, -500, -3210}, 0, {-16, 2032}, {127, 0, 0, 255} }},
	{{ {2930, -600, -3210}, 0, {1008, 2032}, {127, 0, 0, 255} }},
	{{ {2930, -600, -3230}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {2930, -500, -3230}, 0, {-16, -16}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_035_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_035_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_036_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2990, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_036_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2990, -600, -3210}, 0, {-16, 2032}, {129, 0, 0, 255} }},
	{{ {2990, -500, -3210}, 0, {1008, 2032}, {129, 0, 0, 255} }},
	{{ {2990, -500, -3230}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {2990, -600, -3230}, 0, {-16, -16}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_036_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_036_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_ceiling_019_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2930, -500, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_ceiling_019_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2930, -500, -3250}, 0, {-16, 2032}, {0, 129, 0, 255} }},
	{{ {2990, -500, -3250}, 0, {1008, 2032}, {0, 129, 0, 255} }},
	{{ {2990, -500, -3230}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {2930, -500, -3230}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_ceiling_019_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_ceiling_019_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_floor_019_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2930, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_floor_019_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2930, -600, -3230}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {2990, -600, -3230}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {2990, -600, -3250}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {2930, -600, -3250}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_floor_019_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_floor_019_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_037_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2930, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2930, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_037_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2930, -500, -3230}, 0, {-16, 2032}, {127, 0, 0, 255} }},
	{{ {2930, -600, -3230}, 0, {1008, 2032}, {127, 0, 0, 255} }},
	{{ {2930, -600, -3250}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {2930, -500, -3250}, 0, {-16, -16}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_037_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_037_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_038_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2990, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -500, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2990, -600, -3230}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Corridor_wall_038_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2990, -600, -3230}, 0, {-16, 2032}, {129, 0, 0, 255} }},
	{{ {2990, -500, -3230}, 0, {1008, 2032}, {129, 0, 0, 255} }},
	{{ {2990, -500, -3250}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {2990, -600, -3250}, 0, {-16, -16}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_038_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_038_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Floor_006_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1780, -610, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1780, -600, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1780, -600, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1780, -610, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2500, -610, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2500, -600, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2500, -600, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2500, -610, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Floor_006_mesh_layer_Opaque_vtx_0[135] = {
	{{ {2380, -600, -420}, 0, {837, 1008}, {0, 127, 0, 255} }},
	{{ {2500, -600, -420}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {2500, -600, -540}, 0, {1008, 837}, {0, 127, 0, 255} }},
	{{ {2380, -600, -540}, 0, {837, 837}, {0, 127, 0, 255} }},
	{{ {2500, -600, -660}, 0, {1008, 667}, {0, 127, 0, 255} }},
	{{ {2380, -600, -660}, 0, {837, 667}, {0, 127, 0, 255} }},
	{{ {2500, -600, -780}, 0, {1008, 496}, {0, 127, 0, 255} }},
	{{ {2380, -600, -780}, 0, {837, 496}, {0, 127, 0, 255} }},
	{{ {2500, -600, -900}, 0, {1008, 325}, {0, 127, 0, 255} }},
	{{ {2380, -600, -900}, 0, {837, 325}, {0, 127, 0, 255} }},
	{{ {2500, -600, -1020}, 0, {1008, 155}, {0, 127, 0, 255} }},
	{{ {2380, -600, -1020}, 0, {837, 155}, {0, 127, 0, 255} }},
	{{ {2500, -600, -1140}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {2380, -600, -1140}, 0, {837, -16}, {0, 127, 0, 255} }},
	{{ {2260, -600, -1020}, 0, {667, 155}, {0, 127, 0, 255} }},
	{{ {2260, -600, -1140}, 0, {667, -16}, {0, 127, 0, 255} }},
	{{ {2140, -600, -1020}, 0, {496, 155}, {0, 127, 0, 255} }},
	{{ {2140, -600, -1140}, 0, {496, -16}, {0, 127, 0, 255} }},
	{{ {2020, -600, -1020}, 0, {325, 155}, {0, 127, 0, 255} }},
	{{ {2020, -600, -1140}, 0, {325, -16}, {0, 127, 0, 255} }},
	{{ {1900, -600, -1020}, 0, {155, 155}, {0, 127, 0, 255} }},
	{{ {1900, -600, -1140}, 0, {155, -16}, {0, 127, 0, 255} }},
	{{ {1780, -600, -1020}, 0, {-16, 155}, {0, 127, 0, 255} }},
	{{ {1780, -600, -1140}, 0, {-16, -16}, {0, 127, 0, 255} }},
	{{ {1780, -600, -900}, 0, {-16, 325}, {0, 127, 0, 255} }},
	{{ {1900, -600, -900}, 0, {155, 325}, {0, 127, 0, 255} }},
	{{ {1780, -600, -780}, 0, {-16, 496}, {0, 127, 0, 255} }},
	{{ {1900, -600, -780}, 0, {155, 496}, {0, 127, 0, 255} }},
	{{ {1780, -600, -660}, 0, {-16, 667}, {0, 127, 0, 255} }},
	{{ {1900, -600, -660}, 0, {155, 667}, {0, 127, 0, 255} }},
	{{ {1780, -600, -540}, 0, {-16, 837}, {0, 127, 0, 255} }},
	{{ {1900, -600, -540}, 0, {155, 837}, {0, 127, 0, 255} }},
	{{ {1780, -600, -420}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {1900, -600, -540}, 0, {155, 837}, {0, 127, 0, 255} }},
	{{ {1780, -600, -540}, 0, {-16, 837}, {0, 127, 0, 255} }},
	{{ {1900, -600, -420}, 0, {155, 1008}, {0, 127, 0, 255} }},
	{{ {2020, -600, -540}, 0, {325, 837}, {0, 127, 0, 255} }},
	{{ {2020, -600, -420}, 0, {325, 1008}, {0, 127, 0, 255} }},
	{{ {2140, -600, -540}, 0, {496, 837}, {0, 127, 0, 255} }},
	{{ {2140, -600, -420}, 0, {496, 1008}, {0, 127, 0, 255} }},
	{{ {2260, -600, -540}, 0, {667, 837}, {0, 127, 0, 255} }},
	{{ {2260, -600, -420}, 0, {667, 1008}, {0, 127, 0, 255} }},
	{{ {2380, -600, -540}, 0, {837, 837}, {0, 127, 0, 255} }},
	{{ {2380, -600, -420}, 0, {837, 1008}, {0, 127, 0, 255} }},
	{{ {1900, -600, -660}, 0, {155, 667}, {127, 0, 0, 255} }},
	{{ {1900, -600, -540}, 0, {155, 837}, {127, 0, 0, 255} }},
	{{ {1900, -610, -540}, 0, {155, 837}, {127, 0, 0, 255} }},
	{{ {1900, -610, -660}, 0, {155, 667}, {127, 0, 0, 255} }},
	{{ {1900, -600, -780}, 0, {155, 496}, {127, 0, 0, 255} }},
	{{ {1900, -610, -780}, 0, {155, 496}, {127, 0, 0, 255} }},
	{{ {1900, -600, -900}, 0, {155, 325}, {127, 0, 0, 255} }},
	{{ {1900, -610, -900}, 0, {155, 325}, {127, 0, 0, 255} }},
	{{ {1900, -600, -1020}, 0, {155, 155}, {127, 0, 0, 255} }},
	{{ {1900, -610, -1020}, 0, {155, 155}, {127, 0, 0, 255} }},
	{{ {2020, -600, -1020}, 0, {325, 155}, {0, 0, 127, 255} }},
	{{ {1900, -600, -1020}, 0, {155, 155}, {0, 0, 127, 255} }},
	{{ {1900, -610, -1020}, 0, {155, 155}, {0, 0, 127, 255} }},
	{{ {2020, -610, -1020}, 0, {325, 155}, {0, 0, 127, 255} }},
	{{ {2140, -600, -1020}, 0, {496, 155}, {0, 0, 127, 255} }},
	{{ {2140, -610, -1020}, 0, {496, 155}, {0, 0, 127, 255} }},
	{{ {2260, -600, -1020}, 0, {667, 155}, {0, 0, 127, 255} }},
	{{ {2260, -610, -1020}, 0, {667, 155}, {0, 0, 127, 255} }},
	{{ {2380, -600, -1020}, 0, {837, 155}, {0, 0, 127, 255} }},
	{{ {2380, -610, -1020}, 0, {837, 155}, {0, 0, 127, 255} }},
	{{ {2260, -600, -540}, 0, {667, 837}, {0, 0, 129, 255} }},
	{{ {2380, -600, -540}, 0, {837, 837}, {0, 0, 129, 255} }},
	{{ {2380, -610, -540}, 0, {837, 837}, {0, 0, 129, 255} }},
	{{ {2260, -610, -540}, 0, {667, 837}, {0, 0, 129, 255} }},
	{{ {2140, -600, -540}, 0, {496, 837}, {0, 0, 129, 255} }},
	{{ {2140, -610, -540}, 0, {496, 837}, {0, 0, 129, 255} }},
	{{ {2020, -600, -540}, 0, {325, 837}, {0, 0, 129, 255} }},
	{{ {2020, -610, -540}, 0, {325, 837}, {0, 0, 129, 255} }},
	{{ {1900, -600, -540}, 0, {155, 837}, {0, 0, 129, 255} }},
	{{ {1900, -610, -540}, 0, {155, 837}, {0, 0, 129, 255} }},
	{{ {2380, -600, -540}, 0, {837, 837}, {129, 0, 0, 255} }},
	{{ {2380, -610, -660}, 0, {837, 667}, {129, 0, 0, 255} }},
	{{ {2380, -610, -540}, 0, {837, 837}, {129, 0, 0, 255} }},
	{{ {2380, -600, -660}, 0, {837, 667}, {129, 0, 0, 255} }},
	{{ {2380, -610, -780}, 0, {837, 496}, {129, 0, 0, 255} }},
	{{ {2380, -600, -780}, 0, {837, 496}, {129, 0, 0, 255} }},
	{{ {2380, -610, -900}, 0, {837, 325}, {129, 0, 0, 255} }},
	{{ {2380, -600, -900}, 0, {837, 325}, {129, 0, 0, 255} }},
	{{ {2380, -610, -1020}, 0, {837, 155}, {129, 0, 0, 255} }},
	{{ {2380, -600, -1020}, 0, {837, 155}, {129, 0, 0, 255} }},
	{{ {1900, -610, -900}, 0, {155, 325}, {0, 127, 0, 255} }},
	{{ {2020, -610, -1020}, 0, {325, 155}, {0, 127, 0, 255} }},
	{{ {1900, -610, -1020}, 0, {155, 155}, {0, 127, 0, 255} }},
	{{ {2020, -610, -900}, 0, {325, 325}, {0, 127, 0, 255} }},
	{{ {1900, -610, -780}, 0, {155, 496}, {0, 127, 0, 255} }},
	{{ {2020, -610, -780}, 0, {325, 496}, {0, 127, 0, 255} }},
	{{ {1900, -610, -660}, 0, {155, 667}, {0, 127, 0, 255} }},
	{{ {2020, -610, -660}, 0, {325, 667}, {0, 127, 0, 255} }},
	{{ {1900, -610, -540}, 0, {155, 837}, {0, 127, 0, 255} }},
	{{ {2020, -610, -540}, 0, {325, 837}, {0, 127, 0, 255} }},
	{{ {2140, -610, -660}, 0, {496, 667}, {0, 127, 0, 255} }},
	{{ {2140, -610, -540}, 0, {496, 837}, {0, 127, 0, 255} }},
	{{ {2140, -610, -540}, 0, {496, 837}, {0, 127, 0, 255} }},
	{{ {2260, -610, -660}, 0, {667, 667}, {0, 127, 0, 255} }},
	{{ {2140, -610, -660}, 0, {496, 667}, {0, 127, 0, 255} }},
	{{ {2260, -610, -540}, 0, {667, 837}, {0, 127, 0, 255} }},
	{{ {2380, -610, -660}, 0, {837, 667}, {0, 127, 0, 255} }},
	{{ {2380, -610, -540}, 0, {837, 837}, {0, 127, 0, 255} }},
	{{ {2260, -610, -780}, 0, {667, 496}, {0, 127, 0, 255} }},
	{{ {2140, -610, -780}, 0, {496, 496}, {0, 127, 0, 255} }},
	{{ {2260, -610, -900}, 0, {667, 325}, {0, 127, 0, 255} }},
	{{ {2380, -610, -900}, 0, {837, 325}, {0, 127, 0, 255} }},
	{{ {2380, -610, -780}, 0, {837, 496}, {0, 127, 0, 255} }},
	{{ {2380, -610, -1020}, 0, {837, 155}, {0, 127, 0, 255} }},
	{{ {2260, -610, -1020}, 0, {667, 155}, {0, 127, 0, 255} }},
	{{ {2140, -610, -900}, 0, {496, 325}, {0, 127, 0, 255} }},
	{{ {2140, -610, -1020}, 0, {496, 155}, {0, 127, 0, 255} }},
	{{ {2020, -610, -900}, 0, {325, 325}, {0, 127, 0, 255} }},
	{{ {2020, -610, -1020}, 0, {325, 155}, {0, 127, 0, 255} }},
	{{ {2020, -610, -780}, 0, {325, 496}, {0, 127, 0, 255} }},
	{{ {2020, -610, -660}, 0, {325, 667}, {0, 127, 0, 255} }},
	{{ {2380, -610, -780}, 0, {837, 496}, {0, 0, 129, 255} }},
	{{ {2260, -610, -780}, 0, {667, 496}, {0, 0, 129, 255} }},
	{{ {2260, -600, -780}, 0, {667, 496}, {0, 0, 129, 255} }},
	{{ {2380, -600, -780}, 0, {837, 496}, {0, 0, 129, 255} }},
	{{ {2260, -600, -660}, 0, {667, 667}, {0, 127, 0, 255} }},
	{{ {2380, -600, -660}, 0, {837, 667}, {0, 127, 0, 255} }},
	{{ {2380, -600, -780}, 0, {837, 496}, {0, 127, 0, 255} }},
	{{ {2260, -600, -780}, 0, {667, 496}, {0, 127, 0, 255} }},
	{{ {2260, -610, -660}, 0, {667, 667}, {0, 0, 127, 255} }},
	{{ {2380, -610, -660}, 0, {837, 667}, {0, 0, 127, 255} }},
	{{ {2380, -600, -660}, 0, {837, 667}, {0, 0, 127, 255} }},
	{{ {2260, -600, -660}, 0, {667, 667}, {0, 0, 127, 255} }},
	{{ {2260, -610, -780}, 0, {667, 496}, {129, 0, 0, 255} }},
	{{ {2260, -610, -660}, 0, {667, 667}, {129, 0, 0, 255} }},
	{{ {2260, -600, -660}, 0, {667, 667}, {129, 0, 0, 255} }},
	{{ {2260, -600, -780}, 0, {667, 496}, {129, 0, 0, 255} }},
	{{ {2380, -610, -660}, 0, {837, 667}, {127, 0, 0, 255} }},
	{{ {2380, -610, -780}, 0, {837, 496}, {127, 0, 0, 255} }},
	{{ {2380, -600, -780}, 0, {837, 496}, {127, 0, 0, 255} }},
	{{ {2380, -600, -660}, 0, {837, 667}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Floor_006_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Floor_006_mesh_layer_Opaque_vtx_0 + 0, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(3, 2, 4, 0, 3, 4, 5, 0),
	gsSP2Triangles(5, 4, 6, 0, 5, 6, 7, 0),
	gsSP2Triangles(7, 6, 8, 0, 7, 8, 9, 0),
	gsSP2Triangles(9, 8, 10, 0, 9, 10, 11, 0),
	gsSP2Triangles(11, 10, 12, 0, 11, 12, 13, 0),
	gsSP2Triangles(14, 11, 13, 0, 14, 13, 15, 0),
	gsSP2Triangles(16, 14, 15, 0, 16, 15, 17, 0),
	gsSP2Triangles(18, 16, 17, 0, 18, 17, 19, 0),
	gsSP2Triangles(20, 18, 19, 0, 20, 19, 21, 0),
	gsSP2Triangles(22, 20, 21, 0, 22, 21, 23, 0),
	gsSP2Triangles(24, 20, 22, 0, 24, 25, 20, 0),
	gsSP2Triangles(26, 25, 24, 0, 26, 27, 25, 0),
	gsSP2Triangles(28, 27, 26, 0, 28, 29, 27, 0),
	gsSP2Triangles(30, 29, 28, 0, 30, 31, 29, 0),
	gsSPVertex(ice_sokoban_test_room_6_dl_Floor_006_mesh_layer_Opaque_vtx_0 + 32, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(3, 4, 1, 0, 3, 5, 4, 0),
	gsSP2Triangles(5, 6, 4, 0, 5, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(9, 10, 8, 0, 9, 11, 10, 0),
	gsSP2Triangles(12, 13, 14, 0, 12, 14, 15, 0),
	gsSP2Triangles(16, 12, 15, 0, 16, 15, 17, 0),
	gsSP2Triangles(18, 16, 17, 0, 18, 17, 19, 0),
	gsSP2Triangles(20, 18, 19, 0, 20, 19, 21, 0),
	gsSP2Triangles(22, 23, 24, 0, 22, 24, 25, 0),
	gsSP2Triangles(26, 22, 25, 0, 26, 25, 27, 0),
	gsSP2Triangles(28, 26, 27, 0, 28, 27, 29, 0),
	gsSP2Triangles(30, 28, 29, 0, 30, 29, 31, 0),
	gsSPVertex(ice_sokoban_test_room_6_dl_Floor_006_mesh_layer_Opaque_vtx_0 + 64, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 0, 3, 0, 4, 3, 5, 0),
	gsSP2Triangles(6, 4, 5, 0, 6, 5, 7, 0),
	gsSP2Triangles(8, 6, 7, 0, 8, 7, 9, 0),
	gsSP2Triangles(10, 11, 12, 0, 10, 13, 11, 0),
	gsSP2Triangles(13, 14, 11, 0, 13, 15, 14, 0),
	gsSP2Triangles(15, 16, 14, 0, 15, 17, 16, 0),
	gsSP2Triangles(17, 18, 16, 0, 17, 19, 18, 0),
	gsSP2Triangles(20, 21, 22, 0, 20, 23, 21, 0),
	gsSP2Triangles(24, 23, 20, 0, 24, 25, 23, 0),
	gsSP2Triangles(26, 25, 24, 0, 26, 27, 25, 0),
	gsSP2Triangles(28, 27, 26, 0, 28, 29, 27, 0),
	gsSP2Triangles(29, 30, 27, 0, 29, 31, 30, 0),
	gsSPVertex(ice_sokoban_test_room_6_dl_Floor_006_mesh_layer_Opaque_vtx_0 + 96, 31, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(3, 4, 1, 0, 3, 5, 4, 0),
	gsSP2Triangles(2, 1, 6, 0, 2, 6, 7, 0),
	gsSP2Triangles(7, 6, 8, 0, 6, 9, 8, 0),
	gsSP2Triangles(6, 10, 9, 0, 8, 9, 11, 0),
	gsSP2Triangles(8, 11, 12, 0, 13, 8, 12, 0),
	gsSP2Triangles(13, 12, 14, 0, 15, 13, 14, 0),
	gsSP2Triangles(15, 14, 16, 0, 17, 13, 15, 0),
	gsSP2Triangles(17, 7, 13, 0, 18, 7, 17, 0),
	gsSP2Triangles(18, 2, 7, 0, 7, 8, 13, 0),
	gsSP2Triangles(19, 20, 21, 0, 19, 21, 22, 0),
	gsSP2Triangles(23, 24, 25, 0, 23, 25, 26, 0),
	gsSP2Triangles(27, 28, 29, 0, 27, 29, 30, 0),
	gsSPVertex(ice_sokoban_test_room_6_dl_Floor_006_mesh_layer_Opaque_vtx_0 + 127, 8, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2540, -610, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -610, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -610, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -600, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -610, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque_vtx_0[206] = {
	{{ {2540, -600, -3090}, 0, {-16, 130}, {0, 127, 0, 255} }},
	{{ {2660, -600, -3210}, 0, {130, -16}, {0, 127, 0, 255} }},
	{{ {2540, -600, -3210}, 0, {-16, -16}, {0, 127, 0, 255} }},
	{{ {2660, -600, -3090}, 0, {130, 130}, {0, 127, 0, 255} }},
	{{ {2540, -600, -2970}, 0, {-16, 277}, {0, 127, 0, 255} }},
	{{ {2660, -600, -2970}, 0, {130, 277}, {0, 127, 0, 255} }},
	{{ {2540, -600, -2850}, 0, {-16, 423}, {0, 127, 0, 255} }},
	{{ {2660, -600, -2850}, 0, {130, 423}, {0, 127, 0, 255} }},
	{{ {2540, -600, -2730}, 0, {-16, 569}, {0, 127, 0, 255} }},
	{{ {2660, -600, -2730}, 0, {130, 569}, {0, 127, 0, 255} }},
	{{ {2540, -600, -2610}, 0, {-16, 715}, {0, 127, 0, 255} }},
	{{ {2660, -600, -2610}, 0, {130, 715}, {0, 127, 0, 255} }},
	{{ {2540, -600, -2490}, 0, {-16, 862}, {0, 127, 0, 255} }},
	{{ {2660, -600, -2490}, 0, {130, 862}, {0, 127, 0, 255} }},
	{{ {2540, -600, -2370}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {2660, -600, -2370}, 0, {130, 1008}, {0, 127, 0, 255} }},
	{{ {2780, -600, -2490}, 0, {277, 862}, {0, 127, 0, 255} }},
	{{ {2780, -600, -2370}, 0, {277, 1008}, {0, 127, 0, 255} }},
	{{ {2900, -600, -2490}, 0, {423, 862}, {0, 127, 0, 255} }},
	{{ {2900, -600, -2370}, 0, {423, 1008}, {0, 127, 0, 255} }},
	{{ {3020, -600, -2490}, 0, {569, 862}, {0, 127, 0, 255} }},
	{{ {3020, -600, -2370}, 0, {569, 1008}, {0, 127, 0, 255} }},
	{{ {3140, -600, -2490}, 0, {715, 862}, {0, 127, 0, 255} }},
	{{ {3140, -600, -2370}, 0, {715, 1008}, {0, 127, 0, 255} }},
	{{ {3260, -600, -2490}, 0, {862, 862}, {0, 127, 0, 255} }},
	{{ {3260, -600, -2370}, 0, {862, 1008}, {0, 127, 0, 255} }},
	{{ {3380, -600, -2490}, 0, {1008, 862}, {0, 127, 0, 255} }},
	{{ {3380, -600, -2370}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {3380, -600, -2610}, 0, {1008, 715}, {0, 127, 0, 255} }},
	{{ {3260, -600, -2610}, 0, {862, 715}, {0, 127, 0, 255} }},
	{{ {3380, -600, -2730}, 0, {1008, 569}, {0, 127, 0, 255} }},
	{{ {3260, -600, -2730}, 0, {862, 569}, {0, 127, 0, 255} }},
	{{ {3260, -600, -2730}, 0, {862, 569}, {0, 127, 0, 255} }},
	{{ {3380, -600, -2730}, 0, {1008, 569}, {0, 127, 0, 255} }},
	{{ {3380, -600, -2850}, 0, {1008, 423}, {0, 127, 0, 255} }},
	{{ {3260, -600, -2850}, 0, {862, 423}, {0, 127, 0, 255} }},
	{{ {3380, -600, -2970}, 0, {1008, 277}, {0, 127, 0, 255} }},
	{{ {3260, -600, -2970}, 0, {862, 277}, {0, 127, 0, 255} }},
	{{ {3380, -600, -3090}, 0, {1008, 130}, {0, 127, 0, 255} }},
	{{ {3260, -600, -3090}, 0, {862, 130}, {0, 127, 0, 255} }},
	{{ {3380, -600, -3210}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {3260, -600, -3210}, 0, {862, -16}, {0, 127, 0, 255} }},
	{{ {3140, -600, -3090}, 0, {715, 130}, {0, 127, 0, 255} }},
	{{ {3140, -600, -3210}, 0, {715, -16}, {0, 127, 0, 255} }},
	{{ {3020, -600, -3090}, 0, {569, 130}, {0, 127, 0, 255} }},
	{{ {3020, -600, -3210}, 0, {569, -16}, {0, 127, 0, 255} }},
	{{ {2900, -600, -3090}, 0, {423, 130}, {0, 127, 0, 255} }},
	{{ {2900, -600, -3210}, 0, {423, -16}, {0, 127, 0, 255} }},
	{{ {2780, -600, -3090}, 0, {277, 130}, {0, 127, 0, 255} }},
	{{ {2780, -600, -3210}, 0, {277, -16}, {0, 127, 0, 255} }},
	{{ {2660, -600, -3090}, 0, {130, 130}, {0, 127, 0, 255} }},
	{{ {2660, -600, -3210}, 0, {130, -16}, {0, 127, 0, 255} }},
	{{ {3140, -600, -2490}, 0, {715, 862}, {0, 127, 0, 255} }},
	{{ {3260, -600, -2490}, 0, {862, 862}, {0, 127, 0, 255} }},
	{{ {3260, -600, -2610}, 0, {862, 715}, {0, 127, 0, 255} }},
	{{ {3140, -600, -2610}, 0, {715, 715}, {0, 127, 0, 255} }},
	{{ {2660, -600, -2610}, 0, {130, 715}, {127, 0, 0, 255} }},
	{{ {2660, -600, -2490}, 0, {130, 862}, {127, 0, 0, 255} }},
	{{ {2660, -610, -2490}, 0, {130, 862}, {127, 0, 0, 255} }},
	{{ {2660, -610, -2610}, 0, {130, 715}, {127, 0, 0, 255} }},
	{{ {2660, -600, -2730}, 0, {130, 569}, {127, 0, 0, 255} }},
	{{ {2660, -610, -2730}, 0, {130, 569}, {127, 0, 0, 255} }},
	{{ {2660, -600, -2850}, 0, {130, 423}, {127, 0, 0, 255} }},
	{{ {2660, -610, -2850}, 0, {130, 423}, {127, 0, 0, 255} }},
	{{ {2660, -600, -2970}, 0, {130, 277}, {127, 0, 0, 255} }},
	{{ {2660, -600, -2850}, 0, {130, 423}, {127, 0, 0, 255} }},
	{{ {2660, -610, -2850}, 0, {130, 423}, {127, 0, 0, 255} }},
	{{ {2660, -610, -2970}, 0, {130, 277}, {127, 0, 0, 255} }},
	{{ {2660, -600, -3090}, 0, {130, 130}, {127, 0, 0, 255} }},
	{{ {2660, -610, -3090}, 0, {130, 130}, {127, 0, 0, 255} }},
	{{ {3260, -600, -3090}, 0, {862, 130}, {0, 0, 127, 255} }},
	{{ {3140, -610, -3090}, 0, {715, 130}, {0, 0, 127, 255} }},
	{{ {3260, -610, -3090}, 0, {862, 130}, {0, 0, 127, 255} }},
	{{ {3140, -600, -3090}, 0, {715, 130}, {0, 0, 127, 255} }},
	{{ {3020, -610, -3090}, 0, {569, 130}, {0, 0, 127, 255} }},
	{{ {3020, -600, -3090}, 0, {569, 130}, {0, 0, 127, 255} }},
	{{ {2900, -610, -3090}, 0, {423, 130}, {0, 0, 127, 255} }},
	{{ {2900, -600, -3090}, 0, {423, 130}, {0, 0, 127, 255} }},
	{{ {2780, -610, -3090}, 0, {277, 130}, {0, 0, 127, 255} }},
	{{ {2780, -600, -3090}, 0, {277, 130}, {0, 0, 127, 255} }},
	{{ {2660, -610, -3090}, 0, {130, 130}, {0, 0, 127, 255} }},
	{{ {2660, -600, -3090}, 0, {130, 130}, {0, 0, 127, 255} }},
	{{ {2900, -600, -2730}, 0, {423, 569}, {127, 0, 0, 255} }},
	{{ {2900, -600, -2610}, 0, {423, 715}, {127, 0, 0, 255} }},
	{{ {2900, -610, -2610}, 0, {423, 715}, {127, 0, 0, 255} }},
	{{ {2900, -610, -2730}, 0, {423, 569}, {127, 0, 0, 255} }},
	{{ {2780, -600, -2490}, 0, {277, 862}, {0, 0, 129, 255} }},
	{{ {2900, -600, -2490}, 0, {423, 862}, {0, 0, 129, 255} }},
	{{ {2900, -610, -2490}, 0, {423, 862}, {0, 0, 129, 255} }},
	{{ {2780, -610, -2490}, 0, {277, 862}, {0, 0, 129, 255} }},
	{{ {2660, -600, -2490}, 0, {130, 862}, {0, 0, 129, 255} }},
	{{ {2660, -610, -2490}, 0, {130, 862}, {0, 0, 129, 255} }},
	{{ {2900, -600, -2490}, 0, {423, 862}, {129, 0, 0, 255} }},
	{{ {2900, -600, -2610}, 0, {423, 715}, {129, 0, 0, 255} }},
	{{ {2900, -610, -2610}, 0, {423, 715}, {129, 0, 0, 255} }},
	{{ {2900, -610, -2490}, 0, {423, 862}, {129, 0, 0, 255} }},
	{{ {2900, -600, -2970}, 0, {423, 277}, {0, 0, 129, 255} }},
	{{ {3020, -600, -2970}, 0, {569, 277}, {0, 0, 129, 255} }},
	{{ {3020, -610, -2970}, 0, {569, 277}, {0, 0, 129, 255} }},
	{{ {2900, -610, -2970}, 0, {423, 277}, {0, 0, 129, 255} }},
	{{ {3140, -600, -2490}, 0, {715, 862}, {129, 0, 0, 255} }},
	{{ {3140, -600, -2610}, 0, {715, 715}, {129, 0, 0, 255} }},
	{{ {3140, -610, -2610}, 0, {715, 715}, {129, 0, 0, 255} }},
	{{ {3140, -610, -2490}, 0, {715, 862}, {129, 0, 0, 255} }},
	{{ {2900, -600, -2490}, 0, {423, 862}, {0, 127, 0, 255} }},
	{{ {3020, -600, -2490}, 0, {569, 862}, {0, 127, 0, 255} }},
	{{ {3020, -600, -2610}, 0, {569, 715}, {0, 127, 0, 255} }},
	{{ {2900, -600, -2610}, 0, {423, 715}, {0, 127, 0, 255} }},
	{{ {3020, -600, -2850}, 0, {569, 423}, {0, 0, 127, 255} }},
	{{ {2900, -600, -2850}, 0, {423, 423}, {0, 0, 127, 255} }},
	{{ {2900, -610, -2850}, 0, {423, 423}, {0, 0, 127, 255} }},
	{{ {3020, -610, -2850}, 0, {569, 423}, {0, 0, 127, 255} }},
	{{ {3140, -600, -2610}, 0, {715, 715}, {0, 0, 129, 255} }},
	{{ {3260, -600, -2610}, 0, {862, 715}, {0, 0, 129, 255} }},
	{{ {3260, -610, -2610}, 0, {862, 715}, {0, 0, 129, 255} }},
	{{ {3140, -610, -2610}, 0, {715, 715}, {0, 0, 129, 255} }},
	{{ {2900, -600, -2850}, 0, {423, 423}, {0, 127, 0, 255} }},
	{{ {3020, -600, -2850}, 0, {569, 423}, {0, 127, 0, 255} }},
	{{ {3020, -600, -2970}, 0, {569, 277}, {0, 127, 0, 255} }},
	{{ {2900, -600, -2970}, 0, {423, 277}, {0, 127, 0, 255} }},
	{{ {2900, -600, -2610}, 0, {423, 715}, {0, 0, 129, 255} }},
	{{ {3020, -600, -2610}, 0, {569, 715}, {0, 0, 129, 255} }},
	{{ {3020, -610, -2610}, 0, {569, 715}, {0, 0, 129, 255} }},
	{{ {2900, -610, -2610}, 0, {423, 715}, {0, 0, 129, 255} }},
	{{ {3020, -600, -2970}, 0, {569, 277}, {127, 0, 0, 255} }},
	{{ {3020, -600, -2850}, 0, {569, 423}, {127, 0, 0, 255} }},
	{{ {3020, -610, -2850}, 0, {569, 423}, {127, 0, 0, 255} }},
	{{ {3020, -610, -2970}, 0, {569, 277}, {127, 0, 0, 255} }},
	{{ {2780, -600, -2610}, 0, {277, 715}, {0, 127, 0, 255} }},
	{{ {2900, -600, -2610}, 0, {423, 715}, {0, 127, 0, 255} }},
	{{ {2900, -600, -2730}, 0, {423, 569}, {0, 127, 0, 255} }},
	{{ {2780, -600, -2730}, 0, {277, 569}, {0, 127, 0, 255} }},
	{{ {3260, -600, -2970}, 0, {862, 277}, {129, 0, 0, 255} }},
	{{ {3260, -600, -3090}, 0, {862, 130}, {129, 0, 0, 255} }},
	{{ {3260, -610, -3090}, 0, {862, 130}, {129, 0, 0, 255} }},
	{{ {3260, -610, -2970}, 0, {862, 277}, {129, 0, 0, 255} }},
	{{ {3260, -600, -2850}, 0, {862, 423}, {129, 0, 0, 255} }},
	{{ {3260, -610, -2850}, 0, {862, 423}, {129, 0, 0, 255} }},
	{{ {3260, -600, -2730}, 0, {862, 569}, {129, 0, 0, 255} }},
	{{ {3260, -610, -2730}, 0, {862, 569}, {129, 0, 0, 255} }},
	{{ {3260, -600, -2610}, 0, {862, 715}, {129, 0, 0, 255} }},
	{{ {3260, -610, -2610}, 0, {862, 715}, {129, 0, 0, 255} }},
	{{ {2780, -600, -2610}, 0, {277, 715}, {129, 0, 0, 255} }},
	{{ {2780, -600, -2730}, 0, {277, 569}, {129, 0, 0, 255} }},
	{{ {2780, -610, -2730}, 0, {277, 569}, {129, 0, 0, 255} }},
	{{ {2780, -610, -2610}, 0, {277, 715}, {129, 0, 0, 255} }},
	{{ {3020, -600, -2610}, 0, {569, 715}, {127, 0, 0, 255} }},
	{{ {3020, -600, -2490}, 0, {569, 862}, {127, 0, 0, 255} }},
	{{ {3020, -610, -2490}, 0, {569, 862}, {127, 0, 0, 255} }},
	{{ {3020, -610, -2610}, 0, {569, 715}, {127, 0, 0, 255} }},
	{{ {3140, -610, -2610}, 0, {715, 715}, {0, 127, 0, 255} }},
	{{ {3260, -610, -2610}, 0, {862, 715}, {0, 127, 0, 255} }},
	{{ {3260, -610, -2730}, 0, {862, 569}, {0, 127, 0, 255} }},
	{{ {3140, -610, -2730}, 0, {715, 569}, {0, 127, 0, 255} }},
	{{ {3260, -610, -2850}, 0, {862, 423}, {0, 127, 0, 255} }},
	{{ {3140, -610, -2850}, 0, {715, 423}, {0, 127, 0, 255} }},
	{{ {3260, -610, -2970}, 0, {862, 277}, {0, 127, 0, 255} }},
	{{ {3140, -610, -2970}, 0, {715, 277}, {0, 127, 0, 255} }},
	{{ {3260, -610, -3090}, 0, {862, 130}, {0, 127, 0, 255} }},
	{{ {3140, -610, -3090}, 0, {715, 130}, {0, 127, 0, 255} }},
	{{ {3020, -610, -2970}, 0, {569, 277}, {0, 127, 0, 255} }},
	{{ {3140, -610, -2970}, 0, {715, 277}, {0, 127, 0, 255} }},
	{{ {3140, -610, -3090}, 0, {715, 130}, {0, 127, 0, 255} }},
	{{ {3020, -610, -3090}, 0, {569, 130}, {0, 127, 0, 255} }},
	{{ {2900, -610, -2970}, 0, {423, 277}, {0, 127, 0, 255} }},
	{{ {2900, -610, -3090}, 0, {423, 130}, {0, 127, 0, 255} }},
	{{ {2780, -610, -2970}, 0, {277, 277}, {0, 127, 0, 255} }},
	{{ {2780, -610, -3090}, 0, {277, 130}, {0, 127, 0, 255} }},
	{{ {2660, -610, -2970}, 0, {130, 277}, {0, 127, 0, 255} }},
	{{ {2660, -610, -3090}, 0, {130, 130}, {0, 127, 0, 255} }},
	{{ {2660, -610, -2850}, 0, {130, 423}, {0, 127, 0, 255} }},
	{{ {2780, -610, -2850}, 0, {277, 423}, {0, 127, 0, 255} }},
	{{ {2660, -610, -2730}, 0, {130, 569}, {0, 127, 0, 255} }},
	{{ {2780, -610, -2730}, 0, {277, 569}, {0, 127, 0, 255} }},
	{{ {2660, -610, -2610}, 0, {130, 715}, {0, 127, 0, 255} }},
	{{ {2780, -610, -2610}, 0, {277, 715}, {0, 127, 0, 255} }},
	{{ {2660, -610, -2490}, 0, {130, 862}, {0, 127, 0, 255} }},
	{{ {2780, -610, -2490}, 0, {277, 862}, {0, 127, 0, 255} }},
	{{ {2900, -610, -2610}, 0, {423, 715}, {0, 127, 0, 255} }},
	{{ {2900, -610, -2490}, 0, {423, 862}, {0, 127, 0, 255} }},
	{{ {2900, -610, -2850}, 0, {423, 423}, {0, 127, 0, 255} }},
	{{ {2900, -610, -2730}, 0, {423, 569}, {0, 127, 0, 255} }},
	{{ {3020, -610, -2850}, 0, {569, 423}, {0, 127, 0, 255} }},
	{{ {3020, -610, -2730}, 0, {569, 569}, {0, 127, 0, 255} }},
	{{ {3020, -610, -2610}, 0, {569, 715}, {0, 127, 0, 255} }},
	{{ {3140, -610, -2730}, 0, {715, 569}, {0, 127, 0, 255} }},
	{{ {3140, -610, -2610}, 0, {715, 715}, {0, 127, 0, 255} }},
	{{ {3020, -610, -2490}, 0, {569, 862}, {0, 127, 0, 255} }},
	{{ {3140, -610, -2490}, 0, {715, 862}, {0, 127, 0, 255} }},
	{{ {3140, -610, -2850}, 0, {715, 423}, {0, 127, 0, 255} }},
	{{ {2900, -600, -2610}, 0, {423, 715}, {0, 0, 127, 255} }},
	{{ {2780, -600, -2610}, 0, {277, 715}, {0, 0, 127, 255} }},
	{{ {2780, -610, -2610}, 0, {277, 715}, {0, 0, 127, 255} }},
	{{ {2900, -610, -2610}, 0, {423, 715}, {0, 0, 127, 255} }},
	{{ {3020, -600, -2490}, 0, {569, 862}, {0, 0, 129, 255} }},
	{{ {3140, -600, -2490}, 0, {715, 862}, {0, 0, 129, 255} }},
	{{ {3140, -610, -2490}, 0, {715, 862}, {0, 0, 129, 255} }},
	{{ {3020, -610, -2490}, 0, {569, 862}, {0, 0, 129, 255} }},
	{{ {2780, -600, -2730}, 0, {277, 569}, {0, 0, 129, 255} }},
	{{ {2900, -600, -2730}, 0, {423, 569}, {0, 0, 129, 255} }},
	{{ {2900, -610, -2730}, 0, {423, 569}, {0, 0, 129, 255} }},
	{{ {2780, -610, -2730}, 0, {277, 569}, {0, 0, 129, 255} }},
	{{ {2900, -600, -2850}, 0, {423, 423}, {129, 0, 0, 255} }},
	{{ {2900, -600, -2970}, 0, {423, 277}, {129, 0, 0, 255} }},
	{{ {2900, -610, -2970}, 0, {423, 277}, {129, 0, 0, 255} }},
	{{ {2900, -610, -2850}, 0, {423, 423}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque_vtx_0 + 0, 32, 0),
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
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque_vtx_0 + 32, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(3, 2, 4, 0, 3, 4, 5, 0),
	gsSP2Triangles(5, 4, 6, 0, 5, 6, 7, 0),
	gsSP2Triangles(7, 6, 8, 0, 7, 8, 9, 0),
	gsSP2Triangles(10, 7, 9, 0, 10, 9, 11, 0),
	gsSP2Triangles(12, 10, 11, 0, 12, 11, 13, 0),
	gsSP2Triangles(14, 12, 13, 0, 14, 13, 15, 0),
	gsSP2Triangles(16, 14, 15, 0, 16, 15, 17, 0),
	gsSP2Triangles(18, 16, 17, 0, 18, 17, 19, 0),
	gsSP2Triangles(20, 21, 22, 0, 20, 22, 23, 0),
	gsSP2Triangles(24, 25, 26, 0, 24, 26, 27, 0),
	gsSP2Triangles(28, 24, 27, 0, 28, 27, 29, 0),
	gsSP2Triangles(30, 28, 29, 0, 30, 29, 31, 0),
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque_vtx_0 + 64, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 0, 3, 0, 4, 3, 5, 0),
	gsSP2Triangles(6, 7, 8, 0, 6, 9, 7, 0),
	gsSP2Triangles(9, 10, 7, 0, 9, 11, 10, 0),
	gsSP2Triangles(11, 12, 10, 0, 11, 13, 12, 0),
	gsSP2Triangles(13, 14, 12, 0, 13, 15, 14, 0),
	gsSP2Triangles(15, 16, 14, 0, 15, 17, 16, 0),
	gsSP2Triangles(18, 19, 20, 0, 18, 20, 21, 0),
	gsSP2Triangles(22, 23, 24, 0, 22, 24, 25, 0),
	gsSP2Triangles(26, 22, 25, 0, 26, 25, 27, 0),
	gsSP2Triangles(28, 29, 30, 0, 28, 30, 31, 0),
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque_vtx_0 + 96, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
	gsSP2Triangles(8, 9, 10, 0, 8, 10, 11, 0),
	gsSP2Triangles(12, 13, 14, 0, 12, 14, 15, 0),
	gsSP2Triangles(16, 17, 18, 0, 16, 18, 19, 0),
	gsSP2Triangles(20, 21, 22, 0, 20, 22, 23, 0),
	gsSP2Triangles(24, 25, 26, 0, 24, 26, 27, 0),
	gsSP2Triangles(28, 29, 30, 0, 28, 30, 31, 0),
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque_vtx_0 + 128, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
	gsSP2Triangles(8, 4, 7, 0, 8, 7, 9, 0),
	gsSP2Triangles(10, 8, 9, 0, 10, 9, 11, 0),
	gsSP2Triangles(12, 10, 11, 0, 12, 11, 13, 0),
	gsSP2Triangles(14, 15, 16, 0, 14, 16, 17, 0),
	gsSP2Triangles(18, 19, 20, 0, 18, 20, 21, 0),
	gsSP2Triangles(22, 23, 24, 0, 22, 24, 25, 0),
	gsSP2Triangles(25, 24, 26, 0, 25, 26, 27, 0),
	gsSP2Triangles(27, 26, 28, 0, 27, 28, 29, 0),
	gsSP2Triangles(29, 28, 30, 0, 29, 30, 31, 0),
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque_vtx_0 + 160, 30, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 0, 3, 0, 4, 3, 5, 0),
	gsSP2Triangles(6, 4, 5, 0, 6, 5, 7, 0),
	gsSP2Triangles(8, 6, 7, 0, 8, 7, 9, 0),
	gsSP2Triangles(10, 6, 8, 0, 10, 11, 6, 0),
	gsSP2Triangles(12, 11, 10, 0, 12, 13, 11, 0),
	gsSP2Triangles(14, 13, 12, 0, 14, 15, 13, 0),
	gsSP2Triangles(16, 15, 14, 0, 16, 17, 15, 0),
	gsSP2Triangles(17, 18, 15, 0, 17, 19, 18, 0),
	gsSP2Triangles(13, 20, 11, 0, 13, 21, 20, 0),
	gsSP2Triangles(21, 22, 20, 0, 21, 23, 22, 0),
	gsSP2Triangles(18, 23, 21, 0, 18, 24, 23, 0),
	gsSP2Triangles(24, 25, 23, 0, 24, 26, 25, 0),
	gsSP2Triangles(27, 26, 24, 0, 27, 28, 26, 0),
	gsSP2Triangles(23, 25, 29, 0, 23, 29, 22, 0),
	gsSP2Triangles(22, 29, 1, 0, 22, 1, 0, 0),
	gsSP2Triangles(11, 20, 4, 0, 11, 4, 6, 0),
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque_vtx_0 + 190, 16, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
	gsSP2Triangles(8, 9, 10, 0, 8, 10, 11, 0),
	gsSP2Triangles(12, 13, 14, 0, 12, 14, 15, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Plane_006_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2900, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -600, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -600, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -600, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -600, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Plane_006_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2900, -600, -3250}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {3020, -600, -3250}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {3020, -600, -3370}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {2900, -600, -3370}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Plane_006_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_006_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Plane_007_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2900, -600, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -480, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -480, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -600, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -600, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -480, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -480, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -600, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Plane_007_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2900, -600, -3370}, 0, {-16, 1008}, {0, 0, 127, 255} }},
	{{ {3020, -600, -3370}, 0, {1008, 1008}, {0, 0, 127, 255} }},
	{{ {3020, -480, -3370}, 0, {1008, -16}, {0, 0, 127, 255} }},
	{{ {2900, -480, -3370}, 0, {-16, -16}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Plane_007_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_007_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Plane_008_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3020, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -480, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -480, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -600, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -480, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -480, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -600, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Plane_008_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3020, -600, -3370}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {3020, -600, -3250}, 0, {1008, 1008}, {129, 0, 0, 255} }},
	{{ {3020, -480, -3250}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {3020, -480, -3370}, 0, {-16, -16}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Plane_008_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_008_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Plane_009_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2900, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -480, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -480, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -600, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -480, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -480, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -600, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Plane_009_mesh_layer_Opaque_vtx_0[4] = {
	{{ {2900, -600, -3250}, 0, {-16, 1008}, {127, 0, 0, 255} }},
	{{ {2900, -600, -3370}, 0, {1008, 1008}, {127, 0, 0, 255} }},
	{{ {2900, -480, -3370}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {2900, -480, -3250}, 0, {-16, -16}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Plane_009_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_009_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Plane_010_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2900, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -480, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -480, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -480, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -480, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -600, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Plane_010_mesh_layer_Opaque_vtx_0[12] = {
	{{ {2930, -600, -3250}, 0, {752, 1008}, {0, 0, 129, 255} }},
	{{ {2900, -600, -3250}, 0, {1008, 1008}, {0, 0, 129, 255} }},
	{{ {2900, -500, -3250}, 0, {1008, 496}, {0, 0, 129, 255} }},
	{{ {2930, -500, -3250}, 0, {752, 496}, {0, 0, 129, 255} }},
	{{ {2900, -480, -3250}, 0, {1008, -16}, {0, 0, 129, 255} }},
	{{ {2930, -480, -3250}, 0, {752, -16}, {0, 0, 129, 255} }},
	{{ {2990, -500, -3250}, 0, {496, 496}, {0, 0, 129, 255} }},
	{{ {2990, -480, -3250}, 0, {496, -16}, {0, 0, 129, 255} }},
	{{ {3020, -500, -3250}, 0, {-16, 496}, {0, 0, 129, 255} }},
	{{ {3020, -480, -3250}, 0, {-16, -16}, {0, 0, 129, 255} }},
	{{ {3020, -600, -3250}, 0, {-16, 1008}, {0, 0, 129, 255} }},
	{{ {2990, -600, -3250}, 0, {496, 1008}, {0, 0, 129, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Plane_010_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_010_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(3, 2, 4, 0, 3, 4, 5, 0),
	gsSP2Triangles(6, 3, 5, 0, 6, 5, 7, 0),
	gsSP2Triangles(8, 6, 7, 0, 8, 7, 9, 0),
	gsSP2Triangles(10, 6, 8, 0, 10, 11, 6, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Plane_011_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2900, -480, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -480, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -480, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2900, -480, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -480, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -480, -3250}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -480, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3020, -480, -3370}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Plane_011_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3020, -480, -3370}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {3020, -480, -3250}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {2900, -480, -3250}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {2900, -480, -3370}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Plane_011_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_011_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Door_wall_008_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {500, -600, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -360, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -360, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -360, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -360, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Door_wall_008_mesh_layer_Opaque_vtx_0[12] = {
	{{ {500, -500, -420}, 0, {-16, 1008}, {127, 0, 0, 255} }},
	{{ {500, -360, -745}, 0, {240, -16}, {127, 0, 0, 255} }},
	{{ {500, -360, -420}, 0, {-16, -16}, {127, 0, 0, 255} }},
	{{ {500, -500, -750}, 0, {240, 1008}, {127, 0, 0, 255} }},
	{{ {500, -600, -420}, 0, {-16, 2032}, {127, 0, 0, 255} }},
	{{ {500, -600, -750}, 0, {240, 2032}, {127, 0, 0, 255} }},
	{{ {500, -360, -815}, 0, {496, -16}, {127, 0, 0, 255} }},
	{{ {500, -500, -810}, 0, {496, 1008}, {127, 0, 0, 255} }},
	{{ {500, -360, -1140}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {500, -500, -1140}, 0, {1008, 1008}, {127, 0, 0, 255} }},
	{{ {500, -600, -810}, 0, {496, 2032}, {127, 0, 0, 255} }},
	{{ {500, -600, -1140}, 0, {1008, 2032}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Door_wall_008_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Door_wall_008_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Door_wall_009_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1220, -600, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -360, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -360, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -600, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -600, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -360, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -360, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -600, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Door_wall_009_mesh_layer_Opaque_vtx_0[12] = {
	{{ {1220, -500, -1140}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {1220, -360, -815}, 0, {240, -16}, {129, 0, 0, 255} }},
	{{ {1220, -360, -1140}, 0, {-16, -16}, {129, 0, 0, 255} }},
	{{ {1220, -500, -810}, 0, {240, 1008}, {129, 0, 0, 255} }},
	{{ {1220, -600, -1140}, 0, {-16, 2032}, {129, 0, 0, 255} }},
	{{ {1220, -600, -810}, 0, {240, 2032}, {129, 0, 0, 255} }},
	{{ {1220, -360, -745}, 0, {496, -16}, {129, 0, 0, 255} }},
	{{ {1220, -500, -750}, 0, {496, 1008}, {129, 0, 0, 255} }},
	{{ {1220, -360, -420}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {1220, -500, -420}, 0, {1008, 1008}, {129, 0, 0, 255} }},
	{{ {1220, -600, -750}, 0, {496, 2032}, {129, 0, 0, 255} }},
	{{ {1220, -600, -420}, 0, {1008, 2032}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Door_wall_009_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Door_wall_009_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Wall_east_005_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1220, -600, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -360, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -360, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -600, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -360, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -360, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -1140}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Wall_east_005_mesh_layer_Opaque_vtx_0[4] = {
	{{ {500, -600, -1140}, 0, {-16, 2032}, {255, 255, 255, 255} }},
	{{ {1220, -600, -1140}, 0, {2032, 2032}, {255, 255, 255, 255} }},
	{{ {1220, -360, -1140}, 0, {2032, -16}, {255, 255, 255, 255} }},
	{{ {500, -360, -1140}, 0, {-16, -16}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Wall_east_005_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Wall_east_005_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Wall_west_005_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {1220, -600, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -360, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -360, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -600, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {1220, -360, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -360, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {500, -600, -420}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Wall_west_005_mesh_layer_Opaque_vtx_0[4] = {
	{{ {1220, -600, -420}, 0, {-16, 2032}, {255, 255, 255, 255} }},
	{{ {500, -600, -420}, 0, {2032, 2032}, {255, 255, 255, 255} }},
	{{ {500, -360, -420}, 0, {2032, -16}, {255, 255, 255, 255} }},
	{{ {1220, -360, -420}, 0, {-16, -16}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Wall_west_005_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Wall_west_005_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Door_wall_010_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {2540, -600, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -360, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -360, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -360, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -360, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Door_wall_010_mesh_layer_Opaque_vtx_0[12] = {
	{{ {2540, -500, -2370}, 0, {-16, 1008}, {127, 0, 0, 255} }},
	{{ {2540, -360, -2755}, 0, {240, -16}, {127, 0, 0, 255} }},
	{{ {2540, -360, -2370}, 0, {-16, -16}, {127, 0, 0, 255} }},
	{{ {2540, -500, -2760}, 0, {240, 1008}, {127, 0, 0, 255} }},
	{{ {2540, -600, -2370}, 0, {-16, 2032}, {127, 0, 0, 255} }},
	{{ {2540, -600, -2760}, 0, {240, 2032}, {127, 0, 0, 255} }},
	{{ {2540, -360, -2825}, 0, {496, -16}, {127, 0, 0, 255} }},
	{{ {2540, -500, -2820}, 0, {496, 1008}, {127, 0, 0, 255} }},
	{{ {2540, -360, -3210}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {2540, -500, -3210}, 0, {1008, 1008}, {127, 0, 0, 255} }},
	{{ {2540, -600, -2820}, 0, {496, 2032}, {127, 0, 0, 255} }},
	{{ {2540, -600, -3210}, 0, {1008, 2032}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Door_wall_010_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Door_wall_010_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Door_wall_011_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3380, -600, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -360, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -360, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -600, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -360, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -360, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Door_wall_011_mesh_layer_Opaque_vtx_0[12] = {
	{{ {3380, -500, -3210}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {3380, -360, -2825}, 0, {240, -16}, {129, 0, 0, 255} }},
	{{ {3380, -360, -3210}, 0, {-16, -16}, {129, 0, 0, 255} }},
	{{ {3380, -500, -2820}, 0, {240, 1008}, {129, 0, 0, 255} }},
	{{ {3380, -600, -3210}, 0, {-16, 2032}, {129, 0, 0, 255} }},
	{{ {3380, -600, -2820}, 0, {240, 2032}, {129, 0, 0, 255} }},
	{{ {3380, -360, -2755}, 0, {496, -16}, {129, 0, 0, 255} }},
	{{ {3380, -500, -2760}, 0, {496, 1008}, {129, 0, 0, 255} }},
	{{ {3380, -360, -2370}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {3380, -500, -2370}, 0, {1008, 1008}, {129, 0, 0, 255} }},
	{{ {3380, -600, -2760}, 0, {496, 2032}, {129, 0, 0, 255} }},
	{{ {3380, -600, -2370}, 0, {1008, 2032}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Door_wall_011_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Door_wall_011_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Wall_east_006_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3380, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -360, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -360, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -360, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -360, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -3210}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Wall_east_006_mesh_layer_Opaque_vtx_0[12] = {
	{{ {2540, -500, -3210}, 0, {-16, 1008}, {255, 255, 255, 255} }},
	{{ {2930, -360, -3210}, 0, {496, -16}, {255, 255, 255, 255} }},
	{{ {2540, -360, -3210}, 0, {-16, -16}, {255, 255, 255, 255} }},
	{{ {2930, -500, -3210}, 0, {496, 1008}, {255, 255, 255, 255} }},
	{{ {2540, -600, -3210}, 0, {-16, 2032}, {255, 255, 255, 255} }},
	{{ {2930, -600, -3210}, 0, {496, 2032}, {255, 255, 255, 255} }},
	{{ {2990, -360, -3210}, 0, {1008, -16}, {255, 255, 255, 255} }},
	{{ {2990, -500, -3210}, 0, {1008, 1008}, {255, 255, 255, 255} }},
	{{ {3380, -360, -3210}, 0, {2032, -16}, {255, 255, 255, 255} }},
	{{ {3380, -500, -3210}, 0, {2032, 1008}, {255, 255, 255, 255} }},
	{{ {2990, -600, -3210}, 0, {1008, 2032}, {255, 255, 255, 255} }},
	{{ {3380, -600, -3210}, 0, {2032, 2032}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Wall_east_006_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Wall_east_006_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 4, 5, 3, 0),
	gsSP2Triangles(3, 6, 1, 0, 3, 7, 6, 0),
	gsSP2Triangles(7, 8, 6, 0, 7, 9, 8, 0),
	gsSP2Triangles(10, 9, 7, 0, 10, 11, 9, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_6_dl_Wall_west_006_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {3380, -600, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -360, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -360, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -600, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {3380, -360, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -360, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {2540, -600, -2370}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_6_dl_Wall_west_006_mesh_layer_Opaque_vtx_0[4] = {
	{{ {3380, -600, -2370}, 0, {-16, 2032}, {255, 255, 255, 255} }},
	{{ {2540, -600, -2370}, 0, {2032, 2032}, {255, 255, 255, 255} }},
	{{ {2540, -360, -2370}, 0, {2032, -16}, {255, 255, 255, 255} }},
	{{ {3380, -360, -2370}, 0, {-16, -16}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_6_dl_Wall_west_006_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_6_dl_Wall_west_006_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Ceiling_005_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Ceiling_005_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ceilings_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Ceiling_005_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Ceiling_006_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Ceiling_006_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ceilings_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Ceiling_006_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_ceiling_012_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_ceiling_012_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_ceiling_012_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_floor_012_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_floor_012_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_floor_012_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_023_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_023_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_023_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_024_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_024_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_024_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_ceiling_013_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_ceiling_013_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_ceiling_013_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_floor_013_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_floor_013_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_floor_013_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_025_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_025_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_025_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_026_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_026_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_026_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_ceiling_014_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_ceiling_014_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_ceiling_014_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_floor_014_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_floor_014_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_floor_014_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_027_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_027_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_027_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_028_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_028_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_028_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_ceiling_015_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_ceiling_015_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_ceiling_015_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_floor_015_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_floor_015_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_floor_015_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_029_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_029_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_029_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_030_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_030_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_030_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_ceiling_018_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_ceiling_018_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_ceiling_018_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_floor_018_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_floor_018_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_floor_018_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_035_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_035_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_035_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_036_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_036_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_036_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_ceiling_019_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_ceiling_019_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_ceiling_019_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_floor_019_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_floor_019_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_floor_019_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_037_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_037_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_037_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Corridor_wall_038_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Corridor_wall_038_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Corridor_wall_038_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Floor_006_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Floor_006_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Floor_006_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_004_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Plane_006_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_006_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_006_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Plane_007_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_007_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_007_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Plane_008_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_008_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_008_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Plane_009_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_009_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_009_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Plane_010_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_010_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_010_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Plane_011_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Plane_011_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Plane_011_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Door_wall_008_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Door_wall_008_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Puzzle_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Door_wall_008_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Door_wall_009_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Door_wall_009_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Puzzle_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Door_wall_009_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Wall_east_005_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Wall_east_005_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Wall_east_005_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Wall_west_005_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Wall_west_005_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Wall_west_005_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Door_wall_010_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Door_wall_010_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Puzzle_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Door_wall_010_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Door_wall_011_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Door_wall_011_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Puzzle_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Door_wall_011_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Wall_east_006_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Wall_east_006_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Wall_east_006_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_6_dl_Wall_west_006_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_6_dl_Wall_west_006_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_6_dl_Wall_west_006_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};


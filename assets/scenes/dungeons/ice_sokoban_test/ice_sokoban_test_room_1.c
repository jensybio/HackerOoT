#include "ice_sokoban_test_scene.h"

/**
 * Header Child Day (Default)
*/
#define LENGTH_ICE_SOKOBAN_TEST_ROOM_1_HEADER00_OBJECTLIST 1
#define LENGTH_ICE_SOKOBAN_TEST_ROOM_1_HEADER00_ACTORLIST 1
SceneCmd ice_sokoban_test_room_1_header00[] = {
    SCENE_CMD_ROOM_SHAPE(&ice_sokoban_test_room_1_shapeHeader),
    SCENE_CMD_ECHO_SETTINGS(0x00),
    SCENE_CMD_ROOM_BEHAVIOR(0x00, 0x00, false, false),
    SCENE_CMD_SKYBOX_DISABLES(false, true),
    SCENE_CMD_TIME_SETTINGS(255, 255, 10),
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
	{{ {180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-180, 120, -960}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {180, 120, -960}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {180, 120, -480}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {-180, 120, -480}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Ceiling_001_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, -130, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -130, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -130, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -130, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_vtx_0[46] = {
	{{ {-180, -120, -840}, 0, {-16, 240}, {0, 127, 0, 255} }},
	{{ {-60, -120, -960}, 0, {325, -16}, {0, 127, 0, 255} }},
	{{ {-180, -120, -960}, 0, {-16, -16}, {0, 127, 0, 255} }},
	{{ {-60, -120, -840}, 0, {325, 240}, {0, 127, 0, 255} }},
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
	{{ {180, -120, -720}, 0, {1008, 496}, {0, 127, 0, 255} }},
	{{ {60, -120, -720}, 0, {667, 496}, {0, 127, 0, 255} }},
	{{ {180, -120, -840}, 0, {1008, 240}, {0, 127, 0, 255} }},
	{{ {60, -120, -840}, 0, {667, 240}, {0, 127, 0, 255} }},
	{{ {180, -120, -960}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {60, -120, -960}, 0, {667, -16}, {0, 127, 0, 255} }},
	{{ {-60, -120, -720}, 0, {325, 496}, {127, 0, 0, 255} }},
	{{ {-60, -120, -600}, 0, {325, 752}, {127, 0, 0, 255} }},
	{{ {-60, -130, -600}, 0, {325, 752}, {127, 0, 0, 255} }},
	{{ {-60, -130, -720}, 0, {325, 496}, {127, 0, 0, 255} }},
	{{ {-60, -120, -840}, 0, {325, 240}, {127, 0, 0, 255} }},
	{{ {-60, -130, -840}, 0, {325, 240}, {127, 0, 0, 255} }},
	{{ {60, -120, -720}, 0, {667, 496}, {129, 0, 0, 255} }},
	{{ {60, -120, -840}, 0, {667, 240}, {129, 0, 0, 255} }},
	{{ {60, -130, -840}, 0, {667, 240}, {129, 0, 0, 255} }},
	{{ {60, -130, -720}, 0, {667, 496}, {129, 0, 0, 255} }},
	{{ {60, -120, -600}, 0, {667, 752}, {129, 0, 0, 255} }},
	{{ {60, -130, -600}, 0, {667, 752}, {129, 0, 0, 255} }},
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
};

Gfx ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_vtx_0 + 0, 32, 0),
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
	gsSPVertex(ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_vtx_0 + 32, 14, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(3, 2, 4, 0, 3, 4, 5, 0),
	gsSP2Triangles(6, 7, 8, 0, 6, 8, 9, 0),
	gsSP2Triangles(10, 11, 12, 0, 10, 12, 13, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Door_wall_001_mesh_layer_Opaque_vtx_0[12] = {
	{{ {180, -20, -480}, 0, {-16, 496}, {0, 0, 129, 255} }},
	{{ {35, 120, -480}, 0, {240, -16}, {0, 0, 129, 255} }},
	{{ {180, 120, -480}, 0, {-16, -16}, {0, 0, 129, 255} }},
	{{ {30, -20, -480}, 0, {240, 496}, {0, 0, 129, 255} }},
	{{ {180, -120, -480}, 0, {-16, 1008}, {0, 0, 129, 255} }},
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
	{{ {180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque_vtx_0[4] = {
	{{ {180, -120, -960}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {180, -120, -480}, 0, {1008, 1008}, {129, 0, 0, 255} }},
	{{ {180, 120, -480}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {180, 120, -960}, 0, {-16, -16}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_1_dl_Wall_east_001_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, 120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {180, -120, -960}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_1_dl_Wall_north_001_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-180, -120, -960}, 0, {-16, 1008}, {0, 0, 127, 255} }},
	{{ {180, -120, -960}, 0, {1008, 1008}, {0, 0, 127, 255} }},
	{{ {180, 120, -960}, 0, {1008, -16}, {0, 0, 127, 255} }},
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

Gfx ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_1_dl_Floor_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_f3dlite_material_006_layerOpaque),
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


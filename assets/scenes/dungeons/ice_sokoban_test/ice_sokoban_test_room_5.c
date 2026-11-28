#include "ice_sokoban_test_scene.h"

/**
 * Header Child Day (Default)
*/
#define LENGTH_ICE_SOKOBAN_TEST_ROOM_5_HEADER00_OBJECTLIST 1
SceneCmd ice_sokoban_test_room_5_header00[] = {
    SCENE_CMD_ROOM_SHAPE(&ice_sokoban_test_room_5_shapeHeader),
    SCENE_CMD_ECHO_SETTINGS(0x00),
    SCENE_CMD_ROOM_BEHAVIOR(0x00, 0x00, false, false),
    SCENE_CMD_SKYBOX_DISABLES(false, false),
    SCENE_CMD_TIME_SETTINGS(255, 255, 0),
    SCENE_CMD_OBJECT_LIST(LENGTH_ICE_SOKOBAN_TEST_ROOM_5_HEADER00_OBJECTLIST, ice_sokoban_test_room_5_header00_objectList),
    SCENE_CMD_END(),
};

s16 ice_sokoban_test_room_5_header00_objectList[LENGTH_ICE_SOKOBAN_TEST_ROOM_5_HEADER00_OBJECTLIST] = {
    OBJECT_ICE_OBJECTS,
};

RoomShapeNormal ice_sokoban_test_room_5_shapeHeader = {
    ROOM_SHAPE_TYPE_NORMAL,
    ARRAY_COUNT(ice_sokoban_test_room_5_shapeDListsEntry),
    ice_sokoban_test_room_5_shapeDListsEntry,
    ice_sokoban_test_room_5_shapeDListsEntry + ARRAY_COUNT(ice_sokoban_test_room_5_shapeDListsEntry)
};

RoomShapeDListsEntry ice_sokoban_test_room_5_shapeDListsEntry[1] = {
    { ice_sokoban_test_room_5_shapeHeader_entry_0_opaque, NULL }
};

Gfx ice_sokoban_test_room_5_shapeHeader_entry_0_opaque[] = {
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Ceiling_004_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Wall_with_door_hole_010_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Wall_010_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Wall_011_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Wall_012_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_frame_ceiling_010_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_frame_floor_010_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_frame_wall_020_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_frame_wall_021_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_hole_ceiling_011_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_hole_door_011_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_hole_floor_010_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_hole_wall_023_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_hole_wall_024_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Warp_exit_mesh_layer_Opaque),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Ceiling_004_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-660, -200, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -200, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -200, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -200, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -200, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -200, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -200, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -200, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Ceiling_004_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-660, -200, -5120}, 0, {-101, 1008}, {0, 129, 0, 255} }},
	{{ {-300, -200, -5120}, 0, {1093, 1008}, {0, 129, 0, 255} }},
	{{ {-300, -200, -4760}, 0, {1093, -16}, {0, 129, 0, 255} }},
	{{ {-660, -200, -4760}, 0, {-101, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Ceiling_004_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Ceiling_004_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-660, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -540, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -540, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -600, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -540, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -540, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -600, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_vtx_0[52] = {
	{{ {-540, -600, -5120}, 0, {-1552, 10736}, {0, 127, 0, 255} }},
	{{ {-660, -600, -5120}, 0, {2544, 10736}, {0, 127, 0, 255} }},
	{{ {-660, -600, -5000}, 0, {2544, 6640}, {0, 127, 0, 255} }},
	{{ {-540, -600, -5000}, 0, {-1552, 6640}, {0, 127, 0, 255} }},
	{{ {-660, -600, -4976}, 0, {2544, 5821}, {0, 127, 0, 255} }},
	{{ {-540, -600, -4976}, 0, {-1552, 5821}, {0, 127, 0, 255} }},
	{{ {-660, -600, -4952}, 0, {2544, 5002}, {0, 127, 0, 255} }},
	{{ {-540, -600, -4952}, 0, {-1552, 5002}, {0, 127, 0, 255} }},
	{{ {-660, -600, -4928}, 0, {2544, 4182}, {0, 127, 0, 255} }},
	{{ {-540, -600, -4928}, 0, {-1552, 4182}, {0, 127, 0, 255} }},
	{{ {-660, -600, -4904}, 0, {2544, 3363}, {0, 127, 0, 255} }},
	{{ {-540, -600, -4904}, 0, {-1552, 3363}, {0, 127, 0, 255} }},
	{{ {-660, -600, -4880}, 0, {2544, 2544}, {0, 127, 0, 255} }},
	{{ {-540, -600, -4880}, 0, {-1552, 2544}, {0, 127, 0, 255} }},
	{{ {-660, -600, -4760}, 0, {2544, -1552}, {0, 127, 0, 255} }},
	{{ {-540, -600, -4760}, 0, {-1552, -1552}, {0, 127, 0, 255} }},
	{{ {-420, -600, -4880}, 0, {-5648, 2544}, {0, 127, 0, 255} }},
	{{ {-420, -600, -4760}, 0, {-5648, -1552}, {0, 127, 0, 255} }},
	{{ {-300, -600, -4880}, 0, {-9744, 2544}, {0, 127, 0, 255} }},
	{{ {-300, -600, -4760}, 0, {-9744, -1552}, {0, 127, 0, 255} }},
	{{ {-300, -600, -4904}, 0, {-9744, 3363}, {0, 127, 0, 255} }},
	{{ {-420, -600, -4904}, 0, {-5648, 3363}, {0, 127, 0, 255} }},
	{{ {-300, -600, -4928}, 0, {-9744, 4182}, {0, 127, 0, 255} }},
	{{ {-420, -600, -4928}, 0, {-5648, 4182}, {0, 127, 0, 255} }},
	{{ {-300, -600, -4952}, 0, {-9744, 5002}, {0, 127, 0, 255} }},
	{{ {-420, -600, -4952}, 0, {-5648, 5002}, {0, 127, 0, 255} }},
	{{ {-300, -600, -4976}, 0, {-9744, 5821}, {0, 127, 0, 255} }},
	{{ {-420, -600, -4976}, 0, {-5648, 5821}, {0, 127, 0, 255} }},
	{{ {-300, -600, -5000}, 0, {-9744, 6640}, {0, 127, 0, 255} }},
	{{ {-420, -600, -5000}, 0, {-5648, 6640}, {0, 127, 0, 255} }},
	{{ {-300, -600, -5120}, 0, {-9744, 10736}, {0, 127, 0, 255} }},
	{{ {-420, -600, -5120}, 0, {-5648, 10736}, {0, 127, 0, 255} }},
	{{ {-420, -590, -4904}, 0, {-5648, 3363}, {0, 127, 0, 255} }},
	{{ {-540, -590, -4904}, 0, {-1552, 3363}, {0, 127, 0, 255} }},
	{{ {-540, -590, -4880}, 0, {-1552, 2544}, {0, 127, 0, 255} }},
	{{ {-420, -590, -4880}, 0, {-5648, 2544}, {0, 127, 0, 255} }},
	{{ {-420, -580, -4928}, 0, {-5648, 4182}, {0, 127, 0, 255} }},
	{{ {-540, -580, -4928}, 0, {-1552, 4182}, {0, 127, 0, 255} }},
	{{ {-540, -580, -4904}, 0, {-1552, 3363}, {0, 127, 0, 255} }},
	{{ {-420, -580, -4904}, 0, {-5648, 3363}, {0, 127, 0, 255} }},
	{{ {-420, -570, -4952}, 0, {-5648, 5002}, {0, 127, 0, 255} }},
	{{ {-540, -570, -4952}, 0, {-1552, 5002}, {0, 127, 0, 255} }},
	{{ {-540, -570, -4928}, 0, {-1552, 4182}, {0, 127, 0, 255} }},
	{{ {-420, -570, -4928}, 0, {-5648, 4182}, {0, 127, 0, 255} }},
	{{ {-420, -560, -4976}, 0, {-5648, 5821}, {0, 127, 0, 255} }},
	{{ {-540, -560, -4976}, 0, {-1552, 5821}, {0, 127, 0, 255} }},
	{{ {-540, -560, -4952}, 0, {-1552, 5002}, {0, 127, 0, 255} }},
	{{ {-420, -560, -4952}, 0, {-5648, 5002}, {0, 127, 0, 255} }},
	{{ {-420, -550, -5000}, 0, {-5648, 6640}, {0, 127, 0, 255} }},
	{{ {-540, -550, -5000}, 0, {-1552, 6640}, {0, 127, 0, 255} }},
	{{ {-540, -550, -4976}, 0, {-1552, 5821}, {0, 127, 0, 255} }},
	{{ {-420, -550, -4976}, 0, {-5648, 5821}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_vtx_0 + 0, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(3, 2, 4, 0, 3, 4, 5, 0),
	gsSP2Triangles(5, 4, 6, 0, 5, 6, 7, 0),
	gsSP2Triangles(7, 6, 8, 0, 7, 8, 9, 0),
	gsSP2Triangles(9, 8, 10, 0, 9, 10, 11, 0),
	gsSP2Triangles(11, 10, 12, 0, 11, 12, 13, 0),
	gsSP2Triangles(13, 12, 14, 0, 13, 14, 15, 0),
	gsSP2Triangles(16, 13, 15, 0, 16, 15, 17, 0),
	gsSP2Triangles(18, 16, 17, 0, 18, 17, 19, 0),
	gsSP2Triangles(20, 16, 18, 0, 20, 21, 16, 0),
	gsSP2Triangles(22, 21, 20, 0, 22, 23, 21, 0),
	gsSP2Triangles(24, 23, 22, 0, 24, 25, 23, 0),
	gsSP2Triangles(26, 25, 24, 0, 26, 27, 25, 0),
	gsSP2Triangles(28, 27, 26, 0, 28, 29, 27, 0),
	gsSP2Triangles(30, 29, 28, 0, 30, 31, 29, 0),
	gsSPVertex(ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_vtx_0 + 32, 20, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
	gsSP2Triangles(8, 9, 10, 0, 8, 10, 11, 0),
	gsSP2Triangles(12, 13, 14, 0, 12, 14, 15, 0),
	gsSP2Triangles(16, 17, 18, 0, 16, 18, 19, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_vtx_1[72] = {
	{{ {-540, -600, -4904}, 0, {-945, 345}, {129, 0, 0, 255} }},
	{{ {-540, -600, -4880}, 0, {-1355, 345}, {129, 0, 0, 255} }},
	{{ {-540, -590, -4880}, 0, {-1355, 4}, {129, 0, 0, 255} }},
	{{ {-540, -590, -4904}, 0, {-945, 4}, {129, 0, 0, 255} }},
	{{ {-420, -600, -5000}, 0, {693, 2028}, {127, 0, 0, 255} }},
	{{ {-420, -600, -5120}, 0, {2741, 2028}, {127, 0, 0, 255} }},
	{{ {-420, -540, -5120}, 0, {2741, -20}, {127, 0, 0, 255} }},
	{{ {-420, -540, -5000}, 0, {693, -20}, {127, 0, 0, 255} }},
	{{ {-540, -600, -5120}, 0, {2741, 2028}, {129, 0, 0, 255} }},
	{{ {-540, -600, -5000}, 0, {693, 2028}, {129, 0, 0, 255} }},
	{{ {-540, -540, -5000}, 0, {693, -20}, {129, 0, 0, 255} }},
	{{ {-540, -540, -5120}, 0, {2741, -20}, {129, 0, 0, 255} }},
	{{ {-540, -600, -4976}, 0, {283, 1342}, {129, 0, 0, 255} }},
	{{ {-540, -600, -4952}, 0, {-126, 1342}, {129, 0, 0, 255} }},
	{{ {-540, -560, -4952}, 0, {-126, -23}, {129, 0, 0, 255} }},
	{{ {-540, -560, -4976}, 0, {283, -23}, {129, 0, 0, 255} }},
	{{ {-540, -600, -4880}, 0, {-1119, 333}, {0, 0, 127, 255} }},
	{{ {-420, -600, -4880}, 0, {929, 333}, {0, 0, 127, 255} }},
	{{ {-420, -590, -4880}, 0, {929, -9}, {0, 0, 127, 255} }},
	{{ {-540, -590, -4880}, 0, {-1119, -9}, {0, 0, 127, 255} }},
	{{ {-420, -600, -4880}, 0, {-1355, 339}, {127, 0, 0, 255} }},
	{{ {-420, -600, -4904}, 0, {-945, 339}, {127, 0, 0, 255} }},
	{{ {-420, -590, -4904}, 0, {-945, -2}, {127, 0, 0, 255} }},
	{{ {-420, -590, -4880}, 0, {-1355, -2}, {127, 0, 0, 255} }},
	{{ {-540, -600, -4928}, 0, {-536, 663}, {129, 0, 0, 255} }},
	{{ {-540, -600, -4904}, 0, {-945, 663}, {129, 0, 0, 255} }},
	{{ {-540, -580, -4904}, 0, {-945, -20}, {129, 0, 0, 255} }},
	{{ {-540, -580, -4928}, 0, {-536, -20}, {129, 0, 0, 255} }},
	{{ {-420, -600, -4904}, 0, {-945, 676}, {127, 0, 0, 255} }},
	{{ {-420, -600, -4928}, 0, {-536, 676}, {127, 0, 0, 255} }},
	{{ {-420, -580, -4928}, 0, {-536, -7}, {127, 0, 0, 255} }},
	{{ {-420, -580, -4904}, 0, {-945, -7}, {127, 0, 0, 255} }},
	{{ {-540, -600, -4952}, 0, {-126, 1012}, {129, 0, 0, 255} }},
	{{ {-540, -600, -4928}, 0, {-536, 1012}, {129, 0, 0, 255} }},
	{{ {-540, -570, -4928}, 0, {-536, -12}, {129, 0, 0, 255} }},
	{{ {-540, -570, -4952}, 0, {-126, -12}, {129, 0, 0, 255} }},
	{{ {-420, -600, -4928}, 0, {-536, 1025}, {127, 0, 0, 255} }},
	{{ {-420, -600, -4952}, 0, {-126, 1025}, {127, 0, 0, 255} }},
	{{ {-420, -570, -4952}, 0, {-126, 1}, {127, 0, 0, 255} }},
	{{ {-420, -570, -4928}, 0, {-536, 1}, {127, 0, 0, 255} }},
	{{ {-420, -600, -4952}, 0, {-126, 1349}, {127, 0, 0, 255} }},
	{{ {-420, -600, -4976}, 0, {283, 1349}, {127, 0, 0, 255} }},
	{{ {-420, -560, -4976}, 0, {283, -17}, {127, 0, 0, 255} }},
	{{ {-420, -560, -4952}, 0, {-126, -17}, {127, 0, 0, 255} }},
	{{ {-540, -600, -5000}, 0, {693, 1685}, {129, 0, 0, 255} }},
	{{ {-540, -600, -4976}, 0, {283, 1685}, {129, 0, 0, 255} }},
	{{ {-540, -550, -4976}, 0, {283, -22}, {129, 0, 0, 255} }},
	{{ {-540, -550, -5000}, 0, {693, -22}, {129, 0, 0, 255} }},
	{{ {-420, -600, -4976}, 0, {283, 1691}, {127, 0, 0, 255} }},
	{{ {-420, -600, -5000}, 0, {693, 1691}, {127, 0, 0, 255} }},
	{{ {-420, -550, -5000}, 0, {693, -15}, {127, 0, 0, 255} }},
	{{ {-420, -550, -4976}, 0, {283, -15}, {127, 0, 0, 255} }},
	{{ {-540, -590, -4904}, 0, {-1119, 322}, {0, 0, 127, 255} }},
	{{ {-420, -590, -4904}, 0, {929, 322}, {0, 0, 127, 255} }},
	{{ {-420, -580, -4904}, 0, {929, -20}, {0, 0, 127, 255} }},
	{{ {-540, -580, -4904}, 0, {-1119, -20}, {0, 0, 127, 255} }},
	{{ {-540, -580, -4928}, 0, {-1119, 322}, {0, 0, 127, 255} }},
	{{ {-420, -580, -4928}, 0, {929, 322}, {0, 0, 127, 255} }},
	{{ {-420, -570, -4928}, 0, {929, -20}, {0, 0, 127, 255} }},
	{{ {-540, -570, -4928}, 0, {-1119, -20}, {0, 0, 127, 255} }},
	{{ {-540, -570, -4952}, 0, {-1119, 322}, {0, 0, 127, 255} }},
	{{ {-420, -570, -4952}, 0, {929, 322}, {0, 0, 127, 255} }},
	{{ {-420, -560, -4952}, 0, {929, -20}, {0, 0, 127, 255} }},
	{{ {-540, -560, -4952}, 0, {-1119, -20}, {0, 0, 127, 255} }},
	{{ {-540, -560, -4976}, 0, {-1119, 322}, {0, 0, 127, 255} }},
	{{ {-420, -560, -4976}, 0, {929, 322}, {0, 0, 127, 255} }},
	{{ {-420, -550, -4976}, 0, {929, -20}, {0, 0, 127, 255} }},
	{{ {-540, -550, -4976}, 0, {-1119, -20}, {0, 0, 127, 255} }},
	{{ {-540, -550, -5000}, 0, {-1119, 322}, {0, 0, 127, 255} }},
	{{ {-420, -550, -5000}, 0, {929, 322}, {0, 0, 127, 255} }},
	{{ {-420, -540, -5000}, 0, {929, -20}, {0, 0, 127, 255} }},
	{{ {-540, -540, -5000}, 0, {-1119, -20}, {0, 0, 127, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_tri_1[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_vtx_1 + 0, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
	gsSP2Triangles(8, 9, 10, 0, 8, 10, 11, 0),
	gsSP2Triangles(12, 13, 14, 0, 12, 14, 15, 0),
	gsSP2Triangles(16, 17, 18, 0, 16, 18, 19, 0),
	gsSP2Triangles(20, 21, 22, 0, 20, 22, 23, 0),
	gsSP2Triangles(24, 25, 26, 0, 24, 26, 27, 0),
	gsSP2Triangles(28, 29, 30, 0, 28, 30, 31, 0),
	gsSPVertex(ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_vtx_1 + 32, 32, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
	gsSP2Triangles(8, 9, 10, 0, 8, 10, 11, 0),
	gsSP2Triangles(12, 13, 14, 0, 12, 14, 15, 0),
	gsSP2Triangles(16, 17, 18, 0, 16, 18, 19, 0),
	gsSP2Triangles(20, 21, 22, 0, 20, 22, 23, 0),
	gsSP2Triangles(24, 25, 26, 0, 24, 26, 27, 0),
	gsSP2Triangles(28, 29, 30, 0, 28, 30, 31, 0),
	gsSPVertex(ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_vtx_1 + 64, 8, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Wall_with_door_hole_010_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-660, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -200, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -200, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -200, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -200, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Wall_with_door_hole_010_mesh_layer_Opaque_vtx_0[12] = {
	{{ {-420, -400, -4760}, 0, {5104, 1764}, {255, 255, 255, 255} }},
	{{ {-300, -600, -4760}, 0, {13296, 15417}, {255, 255, 255, 255} }},
	{{ {-420, -600, -4760}, 0, {5104, 15417}, {255, 255, 255, 255} }},
	{{ {-300, -400, -4760}, 0, {13296, 1764}, {255, 255, 255, 255} }},
	{{ {-420, -200, -4760}, 0, {5104, -11890}, {0, 0, 0, 255} }},
	{{ {-540, -200, -4760}, 0, {-3088, -11890}, {0, 0, 0, 255} }},
	{{ {-540, -400, -4760}, 0, {-3088, 1764}, {255, 255, 255, 255} }},
	{{ {-660, -200, -4760}, 0, {-11280, -11890}, {0, 0, 0, 255} }},
	{{ {-660, -400, -4760}, 0, {-11280, 1764}, {255, 255, 255, 255} }},
	{{ {-540, -600, -4760}, 0, {-3088, 15417}, {255, 255, 255, 255} }},
	{{ {-660, -600, -4760}, 0, {-11280, 15417}, {255, 255, 255, 255} }},
	{{ {-300, -200, -4760}, 0, {13296, -11890}, {0, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Wall_with_door_hole_010_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Wall_with_door_hole_010_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 5, 4, 0, 0),
	gsSP2Triangles(5, 0, 6, 0, 7, 5, 6, 0),
	gsSP2Triangles(7, 6, 8, 0, 8, 6, 9, 0),
	gsSP2Triangles(8, 9, 10, 0, 4, 11, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Wall_010_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-660, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -200, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -200, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -600, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -200, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -200, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -600, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Wall_010_mesh_layer_Opaque_vtx_0[6] = {
	{{ {-660, -400, -4760}, 0, {-19472, -313}, {255, 255, 255, 255} }},
	{{ {-660, -600, -4760}, 0, {-19472, 13341}, {255, 255, 255, 255} }},
	{{ {-660, -600, -5120}, 0, {5104, 13341}, {255, 255, 255, 255} }},
	{{ {-660, -400, -5120}, 0, {5104, -313}, {255, 255, 255, 255} }},
	{{ {-660, -200, -4760}, 0, {-19472, -13966}, {0, 0, 0, 255} }},
	{{ {-660, -200, -5120}, 0, {5104, -13966}, {0, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Wall_010_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Wall_010_mesh_layer_Opaque_vtx_0 + 0, 6, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 0, 3, 0, 4, 3, 5, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Wall_011_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-300, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -200, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -200, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -600, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -200, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -200, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -600, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Wall_011_mesh_layer_Opaque_vtx_0[6] = {
	{{ {-300, -400, -4760}, 0, {-19472, -313}, {255, 255, 255, 255} }},
	{{ {-300, -200, -4760}, 0, {-19472, -13966}, {0, 0, 0, 255} }},
	{{ {-300, -200, -5120}, 0, {5104, -13966}, {0, 0, 0, 255} }},
	{{ {-300, -400, -5120}, 0, {5104, -313}, {255, 255, 255, 255} }},
	{{ {-300, -600, -4760}, 0, {-19472, 13341}, {255, 255, 255, 255} }},
	{{ {-300, -600, -5120}, 0, {5104, 13341}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Wall_011_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Wall_011_mesh_layer_Opaque_vtx_0 + 0, 6, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 0, 3, 0, 4, 3, 5, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Wall_012_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-660, -600, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -200, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -200, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-660, -600, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -600, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -200, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -200, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-300, -600, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Wall_012_mesh_layer_Opaque_vtx_0[6] = {
	{{ {-660, -400, -5120}, 0, {-19472, -313}, {255, 255, 255, 255} }},
	{{ {-660, -600, -5120}, 0, {-19472, 13341}, {255, 255, 255, 255} }},
	{{ {-300, -600, -5120}, 0, {5104, 13341}, {255, 255, 255, 255} }},
	{{ {-300, -400, -5120}, 0, {5104, -313}, {255, 255, 255, 255} }},
	{{ {-660, -200, -5120}, 0, {-19472, -13966}, {0, 0, 0, 255} }},
	{{ {-300, -200, -5120}, 0, {5104, -13966}, {0, 0, 0, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Wall_012_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Wall_012_mesh_layer_Opaque_vtx_0 + 0, 6, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 0, 3, 0, 4, 3, 5, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Door_frame_ceiling_010_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-510, -500, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -500, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -500, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -500, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -500, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -500, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -500, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -500, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Door_frame_ceiling_010_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-510, -500, -4640}, 0, {617, 3026}, {255, 255, 255, 255} }},
	{{ {-450, -500, -4640}, 0, {617, -1070}, {255, 255, 255, 255} }},
	{{ {-450, -500, -4620}, 0, {1641, -1070}, {255, 255, 255, 255} }},
	{{ {-510, -500, -4620}, 0, {1641, 3026}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Door_frame_ceiling_010_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_frame_ceiling_010_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Door_frame_floor_010_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-510, -600, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -600, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -600, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -600, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Door_frame_floor_010_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-510, -600, -4620}, 0, {-14, 1008}, {0, 127, 0, 255} }},
	{{ {-450, -600, -4620}, 0, {2034, 1008}, {0, 127, 0, 255} }},
	{{ {-450, -600, -4640}, 0, {2034, -16}, {0, 127, 0, 255} }},
	{{ {-510, -600, -4640}, 0, {-14, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Door_frame_floor_010_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_frame_floor_010_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Door_frame_wall_020_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-510, -600, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -500, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -500, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -600, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -500, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -500, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-510, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Door_frame_wall_020_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-510, -500, -4620}, 0, {2064, -1670}, {255, 255, 255, 255} }},
	{{ {-510, -600, -4620}, 0, {2064, 5157}, {255, 255, 255, 255} }},
	{{ {-510, -600, -4640}, 0, {1040, 5157}, {255, 255, 255, 255} }},
	{{ {-510, -500, -4640}, 0, {1040, -1670}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Door_frame_wall_020_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_frame_wall_020_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Door_frame_wall_021_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-450, -600, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -500, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -500, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -600, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -500, -4620}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -500, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-450, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Door_frame_wall_021_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-450, -600, -4620}, 0, {2074, 5167}, {255, 255, 255, 255} }},
	{{ {-450, -500, -4620}, 0, {2074, -1659}, {255, 255, 255, 255} }},
	{{ {-450, -500, -4640}, 0, {1050, -1659}, {255, 255, 255, 255} }},
	{{ {-450, -600, -4640}, 0, {1050, 5167}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Door_frame_wall_021_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_frame_wall_021_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Door_hole_ceiling_011_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-540, -400, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -400, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -400, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -400, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -400, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -400, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -400, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -400, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Door_hole_ceiling_011_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-540, -400, -4760}, 0, {5104, 5104}, {255, 255, 255, 255} }},
	{{ {-420, -400, -4760}, 0, {-3088, 5104}, {255, 255, 255, 255} }},
	{{ {-420, -400, -4640}, 0, {-3088, -3088}, {255, 255, 255, 255} }},
	{{ {-540, -400, -4640}, 0, {5104, -3088}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Door_hole_ceiling_011_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_hole_ceiling_011_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Door_hole_door_011_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-540, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -400, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -400, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -400, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -400, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Door_hole_door_011_mesh_layer_Opaque_vtx_0[12] = {
	{{ {-450, -500, -4640}, 0, {-1040, 370}, {255, 255, 255, 255} }},
	{{ {-420, -600, -4640}, 0, {-3088, 7197}, {255, 255, 255, 255} }},
	{{ {-450, -600, -4640}, 0, {-1040, 7197}, {255, 255, 255, 255} }},
	{{ {-420, -500, -4640}, 0, {-3088, 370}, {255, 255, 255, 255} }},
	{{ {-450, -400, -4640}, 0, {-1040, -6457}, {255, 255, 255, 255} }},
	{{ {-510, -400, -4640}, 0, {3056, -6457}, {255, 255, 255, 255} }},
	{{ {-510, -500, -4640}, 0, {3056, 370}, {255, 255, 255, 255} }},
	{{ {-540, -400, -4640}, 0, {5104, -6457}, {255, 255, 255, 255} }},
	{{ {-540, -500, -4640}, 0, {5104, 370}, {255, 255, 255, 255} }},
	{{ {-510, -600, -4640}, 0, {3056, 7197}, {255, 255, 255, 255} }},
	{{ {-540, -600, -4640}, 0, {5104, 7197}, {255, 255, 255, 255} }},
	{{ {-420, -400, -4640}, 0, {-3088, -6457}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Door_hole_door_011_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_hole_door_011_mesh_layer_Opaque_vtx_0 + 0, 12, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 3, 1, 0),
	gsSP2Triangles(4, 3, 0, 0, 5, 4, 0, 0),
	gsSP2Triangles(5, 0, 6, 0, 7, 5, 6, 0),
	gsSP2Triangles(7, 6, 8, 0, 8, 6, 9, 0),
	gsSP2Triangles(8, 9, 10, 0, 4, 11, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Door_hole_floor_010_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-540, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Door_hole_floor_010_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-420, -600, -4760}, 0, {-1552, 2544}, {0, 127, 0, 255} }},
	{{ {-540, -600, -4760}, 0, {2544, 2544}, {0, 127, 0, 255} }},
	{{ {-540, -600, -4640}, 0, {2544, -1552}, {0, 127, 0, 255} }},
	{{ {-420, -600, -4640}, 0, {-1552, -1552}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Door_hole_floor_010_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_hole_floor_010_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Door_hole_wall_023_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-420, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -400, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -400, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -400, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -400, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Door_hole_wall_023_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-420, -400, -4760}, 0, {-3088, -6428}, {255, 255, 255, 255} }},
	{{ {-420, -600, -4760}, 0, {-3088, 7225}, {255, 255, 255, 255} }},
	{{ {-420, -600, -4640}, 0, {5104, 7225}, {255, 255, 255, 255} }},
	{{ {-420, -400, -4640}, 0, {5104, -6428}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Door_hole_wall_023_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_hole_wall_023_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Door_hole_wall_024_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-540, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -400, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -400, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -600, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -400, -4640}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -400, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -600, -4760}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Door_hole_wall_024_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-540, -400, -4640}, 0, {5104, -6428}, {255, 255, 255, 255} }},
	{{ {-540, -600, -4640}, 0, {5104, 7225}, {255, 255, 255, 255} }},
	{{ {-540, -600, -4760}, 0, {-3088, 7225}, {255, 255, 255, 255} }},
	{{ {-540, -400, -4760}, 0, {-3088, -6428}, {255, 255, 255, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Door_hole_wall_024_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_hole_wall_024_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_test_room_5_dl_Warp_exit_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-540, -540, -5000}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -540, -5000}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -540, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-540, -540, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -540, -5000}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -540, -5000}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -540, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-420, -540, -5120}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_test_room_5_dl_Warp_exit_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-420, -540, -5120}, 0, {-1552, 2544}, {0, 127, 0, 255} }},
	{{ {-540, -540, -5120}, 0, {2544, 2544}, {0, 127, 0, 255} }},
	{{ {-540, -540, -5000}, 0, {2544, -1552}, {0, 127, 0, 255} }},
	{{ {-420, -540, -5000}, 0, {-1552, -1552}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_test_room_5_dl_Warp_exit_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_test_room_5_dl_Warp_exit_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Gfx mat_ice_sokoban_test_room_5_dl_Warp_reception_layerOpaque[] = {
	gsSPLoadGeometryMode(G_ZBUFFER | G_CULL_BACK | G_SHADING_SMOOTH | G_LIGHTING | G_FOG | G_SHADE),
	gsDPPipeSync(),
	gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, 0, 0, 0, 1, COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED),
	gsSPSetOtherMode(G_SETOTHERMODE_H, 4, 20, G_TT_NONE | G_TL_TILE | G_PM_NPRIMITIVE | G_TC_FILT | G_AD_NOISE | G_TF_BILERP | G_CYC_2CYCLE | G_TP_PERSP | G_CK_NONE | G_TD_CLAMP | G_CD_MAGICSQ),
	gsSPSetOtherMode(G_SETOTHERMODE_L, 0, 32, G_RM_FOG_SHADE_A | G_AC_NONE | G_ZS_PIXEL | G_RM_AA_ZB_OPA_SURF2),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
	gsDPSetTextureImage(G_IM_FMT_I, G_IM_SIZ_8b_LOAD_BLOCK, 1, ice_sokoban_test_room_0_dl_ice_doukutu_scene_0000FC10_Tex_i8_i8),
	gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_8b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 511, 512),
	gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_8b, 4, 0, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0),
	gsDPSetTileSize(0, 0, 0, 124, 124),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Ceiling_004_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Ceiling_004_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ceilings_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Ceiling_004_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_tri_0),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Floor_004_mesh_layer_Opaque_tri_1),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Wall_with_door_hole_010_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Wall_with_door_hole_010_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Wall_with_door_hole_010_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Wall_010_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Wall_010_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Wall_010_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Wall_011_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Wall_011_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Wall_011_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Wall_012_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Wall_012_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Wall_012_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Door_frame_ceiling_010_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_frame_ceiling_010_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_frame_ceiling_010_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Door_frame_floor_010_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_frame_floor_010_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_frame_floor_010_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Door_frame_wall_020_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_frame_wall_020_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_frame_wall_020_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Door_frame_wall_021_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_frame_wall_021_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_frame_wall_021_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Door_hole_ceiling_011_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_hole_ceiling_011_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_hole_ceiling_011_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Door_hole_door_011_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_hole_door_011_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_hole_door_011_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Door_hole_floor_010_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_hole_floor_010_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_hole_floor_010_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Door_hole_wall_023_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_hole_wall_023_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_hole_wall_023_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Door_hole_wall_024_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Door_hole_wall_024_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_0_dl_Walls_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Door_hole_wall_024_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_test_room_5_dl_Warp_exit_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_test_room_5_dl_Warp_exit_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_test_room_5_dl_Warp_reception_layerOpaque),
	gsSPDisplayList(ice_sokoban_test_room_5_dl_Warp_exit_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};


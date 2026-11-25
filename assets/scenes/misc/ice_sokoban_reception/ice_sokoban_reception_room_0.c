#include "ice_sokoban_reception_scene.h"

/**
 * Header Child Day (Default)
*/
SceneCmd ice_sokoban_reception_room_0_header00[] = {
    SCENE_CMD_ROOM_SHAPE(&ice_sokoban_reception_room_0_shapeHeader),
    SCENE_CMD_ECHO_SETTINGS(0x00),
    SCENE_CMD_ROOM_BEHAVIOR(0x00, 0x00, false, false),
    SCENE_CMD_SKYBOX_DISABLES(false, false),
    SCENE_CMD_TIME_SETTINGS(255, 255, 10),
    SCENE_CMD_END(),
};

RoomShapeNormal ice_sokoban_reception_room_0_shapeHeader = {
    ROOM_SHAPE_TYPE_NORMAL,
    ARRAY_COUNT(ice_sokoban_reception_room_0_shapeDListsEntry),
    ice_sokoban_reception_room_0_shapeDListsEntry,
    ice_sokoban_reception_room_0_shapeDListsEntry + ARRAY_COUNT(ice_sokoban_reception_room_0_shapeDListsEntry)
};

RoomShapeDListsEntry ice_sokoban_reception_room_0_shapeDListsEntry[1] = {
    { ice_sokoban_reception_room_0_shapeHeader_entry_0_opaque, NULL }
};

Gfx ice_sokoban_reception_room_0_shapeHeader_entry_0_opaque[] = {
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Exit_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, -20, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, -20, -360}, 0, {-16, 1008}, {0, 129, 0, 255} }},
	{{ {-30, -20, -360}, 0, {1008, 1008}, {0, 129, 0, 255} }},
	{{ {-30, -20, -380}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {30, -20, -380}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, -120, -380}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {-30, -120, -380}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {-30, -120, -360}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {30, -120, -360}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -20, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, -120, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, -20, -380}, 0, {-16, 1008}, {129, 0, 0, 255} }},
	{{ {30, -120, -380}, 0, {1008, 1008}, {129, 0, 0, 255} }},
	{{ {30, -120, -360}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {30, -20, -360}, 0, {-16, -16}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-30, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -20, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, -120, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-30, -120, -380}, 0, {-16, 1008}, {127, 0, 0, 255} }},
	{{ {-30, -20, -380}, 0, {1008, 1008}, {127, 0, 0, 255} }},
	{{ {-30, -20, -360}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {-30, -120, -360}, 0, {-16, -16}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Exit_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-60, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-60, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-60, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-60, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {60, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {60, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {60, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {60, -120, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Exit_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-60, -120, -360}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {60, -120, -360}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {60, -120, -480}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {-60, -120, -480}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Exit_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Exit_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-120, -120, 120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-120, -120, 120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-120, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-120, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {840, -120, 120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {840, -120, 120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {840, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {840, -120, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-120, -120, 120}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {840, -120, 120}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {840, -120, -360}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {-120, -120, -360}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Gfx mat_ice_sokoban_reception_room_0_dl_f3dlite_material_010_layerOpaque[] = {
	gsSPLoadGeometryMode(G_SHADING_SMOOTH | G_CULL_BACK | G_FOG | G_SHADE | G_ZBUFFER | G_LIGHTING),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, 1, COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED),
	gsSPSetOtherMode(G_SETOTHERMODE_H, 4, 20, G_TL_TILE | G_TP_PERSP | G_TD_CLAMP | G_CK_NONE | G_CYC_2CYCLE | G_AD_NOISE | G_TF_BILERP | G_CD_MAGICSQ | G_TC_FILT | G_PM_NPRIMITIVE | G_TT_NONE),
	gsSPSetOtherMode(G_SETOTHERMODE_L, 0, 32, G_RM_AA_ZB_OPA_SURF2 | G_AC_NONE | G_RM_FOG_SHADE_A | G_ZS_PIXEL),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
	gsSPEndDisplayList(),
};

Gfx mat_ice_sokoban_reception_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque[] = {
	gsSPLoadGeometryMode(G_SHADING_SMOOTH | G_CULL_BACK | G_FOG | G_SHADE | G_ZBUFFER | G_LIGHTING),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, 1, COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED),
	gsSPSetOtherMode(G_SETOTHERMODE_H, 4, 20, G_TL_TILE | G_TP_PERSP | G_TD_CLAMP | G_CK_NONE | G_CYC_2CYCLE | G_AD_NOISE | G_TF_BILERP | G_CD_MAGICSQ | G_TC_FILT | G_PM_NPRIMITIVE | G_TT_NONE),
	gsSPSetOtherMode(G_SETOTHERMODE_L, 0, 32, G_RM_AA_ZB_OPA_SURF2 | G_AC_NONE | G_RM_FOG_SHADE_A | G_ZS_PIXEL),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
	gsSPEndDisplayList(),
};

Gfx mat_ice_sokoban_reception_room_0_dl_exit_trials_01_10_layerOpaque[] = {
	gsSPLoadGeometryMode(G_SHADING_SMOOTH | G_CULL_BACK | G_FOG | G_SHADE | G_ZBUFFER | G_LIGHTING),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, 1, COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED),
	gsSPSetOtherMode(G_SETOTHERMODE_H, 4, 20, G_TL_TILE | G_TP_PERSP | G_TD_CLAMP | G_CK_NONE | G_CYC_2CYCLE | G_AD_NOISE | G_TF_BILERP | G_CD_MAGICSQ | G_TC_FILT | G_PM_NPRIMITIVE | G_TT_NONE),
	gsSPSetOtherMode(G_SETOTHERMODE_L, 0, 32, G_RM_AA_ZB_OPA_SURF2 | G_AC_NONE | G_RM_FOG_SHADE_A | G_ZS_PIXEL),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_f3dlite_material_010_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Exit_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Exit_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_exit_trials_01_10_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Exit_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Ice_Sokoban_Trials_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};


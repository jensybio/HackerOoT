#include "ice_sokoban_reception_scene.h"

/**
 * Header Child Day (Default)
*/
#define LENGTH_ICE_SOKOBAN_RECEPTION_ROOM_0_HEADER00_OBJECTLIST 8
#define LENGTH_ICE_SOKOBAN_RECEPTION_ROOM_0_HEADER00_ACTORLIST 4
SceneCmd ice_sokoban_reception_room_0_header00[] = {
    SCENE_CMD_ROOM_SHAPE(&ice_sokoban_reception_room_0_shapeHeader),
    SCENE_CMD_ECHO_SETTINGS(0x00),
    SCENE_CMD_ROOM_BEHAVIOR(0x00, 0x00, false, false),
    SCENE_CMD_SKYBOX_DISABLES(false, false),
    SCENE_CMD_TIME_SETTINGS(255, 255, 0),
    SCENE_CMD_OBJECT_LIST(LENGTH_ICE_SOKOBAN_RECEPTION_ROOM_0_HEADER00_OBJECTLIST, ice_sokoban_reception_room_0_header00_objectList),
    SCENE_CMD_ACTOR_LIST(LENGTH_ICE_SOKOBAN_RECEPTION_ROOM_0_HEADER00_ACTORLIST, ice_sokoban_reception_room_0_header00_actorList),
    SCENE_CMD_END(),
};

s16 ice_sokoban_reception_room_0_header00_objectList[LENGTH_ICE_SOKOBAN_RECEPTION_ROOM_0_HEADER00_OBJECTLIST] = {
    OBJECT_ICE_OBJECTS,
    OBJECT_BG,
    OBJECT_ZL2,
    OBJECT_ZL2_ANIME2,
    OBJECT_ZL2_ANIME1,
    OBJECT_RU2,
    OBJECT_MA2,
    OBJECT_ZORABAN_GIRL,
};

ActorEntry ice_sokoban_reception_room_0_header00_actorList[LENGTH_ICE_SOKOBAN_RECEPTION_ROOM_0_HEADER00_ACTORLIST] = {
    // Custom Actor
    {
        /* Actor ID   */ ACTOR_EN_MA3,
        /* Position   */ { 200, 0, -300 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0005
    },

    // Adult Ruto
    {
        /* Actor ID   */ ACTOR_EN_RU2,
        /* Position   */ { 300, 0, -300 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ (0x0005)
    },

    // Adult Zelda
    {
        /* Actor ID   */ ACTOR_EN_ZL3,
        /* Position   */ { 100, 0, -300 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ (0x0004)
    },

    // Custom Actor
    {
        /* Actor ID   */ ACTOR_EN_ZORABAN_GIRL,
        /* Position   */ { 0, 0, -300 },
        /* Rotation   */ { DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000), DEG_TO_BINANG(0.000) },
        /* Parameters */ 0x0000
    },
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
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Exit_Basic_Principles_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_ceiling_001_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_floor_001_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_wall_001_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_wall_002_mesh_layer_Opaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Exit_Test_Scene_mesh_layer_Opaque),
	gsSPEndDisplayList(),
};

u64 ice_sokoban_reception_room_0_dl_ice_doukutu_scene_0000FC10_Tex_i8_i8[] = {
	0xc7ffcaffddf8eda3, 0xcee2daf5fabac8ee, 0xf2fff6fce1d9e7ff, 0xf5e9ffc4e5ffffe7, 0xdeccc8fcbfe9bbff, 0xf1e7ffccdfceeee9, 0xf0c7c2dae8fcf8dd, 0xf2bff5bce5eedadb, 
	0xdaf0cbf8dfefe5f0, 0xb0ffffc3e6fffffe, 0xe9fff5e1ffe3d2f5, 0xdfd3edddffe5d0c0, 0xc3f2d9ebc2fcdde1, 0xffffd3c4fff8b8cc, 0xf6d6ebfff0bcc8ff, 0xfffcf1d7d2f0f5ff, 
	0xeae9feddfffdcfff, 0xd0e7d7fbffeed7ff, 0xd5dff6ddf4e1ffff, 0xc8cbdbcbffe1ced7, 0xd3ffe1b3e6b8dffa, 0xdbf1c0e6f1f0dff6, 0xe1f0e6f4bec8e5d3, 0xc2ffe5fdffd3f9da, 
	0xb0f9befcffe1f2ff, 0xffd9e7ffdde9f1c2, 0xc2ebcbd7d0fadfd6, 0xd9f8b3ccc2c4fff8, 0xe3f0d9fff2cad3ff, 0xcfbceec3ffceb4e5, 0xffffcee3f0dfccf9, 0xfffff4fff1ffe7c7, 
	0xffffe5dbdfd3f9ff, 0xd2d2e5cef8c0e1ff, 0xe3b7c2fff9ffffff, 0xc8e1eeccf8ebddff, 0xc2c8d9f9f4dfd6d0, 0xd3fff5ffe7dad9ff, 0xd2e5feffbce7cfd3, 0xdaffdfe3e9eecebe, 
	0xfffccbcac8fff1e6, 0xcff2c2d9f5ebe1ff, 0xddffd5e9e1d6ddc4, 0xe9f8d2e2d7f4f5ff, 0xd5baccfff4ffcbb6, 0xf1d6ccfff1c0cbff, 0xddbcb8d9dae5f1c2, 0xffe2d9cbf6e9f1cc, 
	0xfcffffced2edc8fd, 0xf6e3ffffc3d9f1ff, 0xe5ffe7f9f4f2f1e7, 0xf1daf2f0ffc0ddf6, 0xe1f8c2dafff0ffed, 0xdfced7f4e6fdf6da, 0xbfb7f4dfeee1ffdf, 0xffe1f8fecbe9fff1, 
	0xfff4cefffffce3ce, 0xffe6e3f4b7c4d9c3, 0xf6faffd2eaf9f0df, 0xffeaf9edbeeadadb, 0xe7e9fff6bbbbbcfc, 0xd3cedefff8f9ffd9, 0xeae7eed7d7f6dbb7, 0xf6f2c7f2daf9e2d6, 
	0xe3f2cec8daf6fffd, 0xe1fff9dfe5cef1bb, 0xffffc7e7eaedc0d2, 0xf0d9bcf8bcd0e5ff, 0xfdedffffdae7e6ca, 0xfff1e6f1e7daffe6, 0xfbbcd3ffd6f2ffff, 0xfff4f1f9cfffedc3, 
	0xf4f6cfb7dadfddd6, 0xded3f4daadffedee, 0xf5fdeedbf1ccd7be, 0xf8d9e9e5c8f4ccff, 0xffdde6daffebffef, 0xe7e1c7daf8ffd2df, 0xd9d2d5ffdfceffff, 0xffeff0f2dff9bcbe, 
	0xe2dbd6bce9cae3df, 0xdad0ffd9f6feebba, 0xdad7e9f1c6ffe9ce, 0xc0c2dae6c3f6e9fa, 0xd2f8b3f9dffee3f5, 0xc2f2dee3f6b8e3c6, 0xe7d3d3e7f4d9c4e5, 0xcefdf5ffe9f0b7c7, 
	0xe1ffd7f8e7e7f6ff, 0xe7eef2f5b3eeead7, 0xffffffffddd6fff5, 0xcffff2ebd2fffaff, 0xffe7d2caf1dee1c8, 0xbfdaffdfd3ffe1ff, 0xebe6f4c0baeac8c7, 0xe7cee3dbf0ddb4d0, 
	0xffd3fbe5ebd6e8ea, 0xffffd5c6e5e6d6eb, 0xdadfd2c0ffedfae5, 0xf8e7fed7ded9ffff, 0xffd2dff9fcfff0e7, 0xe1e1d3f8d0fff6e7, 0xc7eaead9fecbffe3, 0xe9dfdffbd6d6bbaf, 
	0xf6d2dadaf1c0bef0, 0xfcc7f9cfd6feb8e2, 0xf5ffedf8ffd5e5db, 0xdfd3f0f1c8f6dae6, 0xffd6f9ffffbffeff, 0xcfddf0cbffeaf9ff, 0xcedbcee3e5fff9ff, 0xe2e5f5d6f8e2d2ef, 
	0xf9d0f4bfdecbd9f8, 0xf9e5e5ffffe3edcb, 0xe7c8ffe5ddeabbdf, 0xc2dfbfe9e5d6e2e2, 0xd5cacccaf6bfffff, 0xbeb8f1d3cfd7edd2, 0xfff0f4d7d3def6fc, 0xd2f2f4ffd3ceebf5, 
	0xbce3ddd3dae7fcda, 0xe3f4e3e5dce6f2ee, 0xceb4dfe5c8dfffbb, 0xc0eeddf6ddf9e7c4, 0xd3dff4dbdfebeeea, 0xfec4cef1d2fcffe1, 0xe3d7ffb8f0e6e5c8, 0xf0f0e7ffcedbc2e3, 
	
};

u64 ice_sokoban_reception_room_0_dl_ice_doukutu_room_1_00007120_Tex_rgba16_ci8[] = {
	0x0001020304040305, 0x060708090a0b0c0d, 0x0a0e0a0a0f100401, 0x1108121308051401, 0x15011516170f0a18, 0x1219081a0a0b1b03, 0x1c1d1d1d1d1d010f, 0x11091e031f152001, 
	0x150405210401220a, 0x1e0908050a23240a, 0x1d0a1d251d0a040f, 0x11261e1808052001, 0x150105120f040327, 0x28081a0c0a0c090b, 0x1d0b0a0a04211117, 0x11081e0302052922, 
	0x15042a1e170f110c, 0x12082a0c110c2b28, 0x1d11030304280317, 0x112c1e1329150501, 0x290418121717010c, 0x1e2a280c0c281928, 0x1d0a211e0a0c0a17, 0x112d05011415052e, 
	0x0513201517171711, 0x180c041e0c1b070c, 0x1d04280611111117, 0x112f020f302a2a30, 0x05011e0217042231, 0x03310f12271e1a06, 0x031d1e02181d0117, 0x112c05222e023213, 
	0x15302105171d2211, 0x200f0f0528201506, 0x0a0f18020c1d1717, 0x1315203301190804, 0x1511031533330121, 0x050f010228110c06, 0x0f220a1820011733, 0x110214340126352e, 
	0x1e36180233330121, 0x15011d0202030405, 0x2217221120040122, 0x182a0522011f3537, 0x38011e3233340118, 0x0511160232120103, 0x011722040c200422, 0x0305001337351f14, 
	0x2036153233332211, 0x1e032002021e1816, 0x013939011821010f, 0x04050020013a3a20, 0x203b151933332204, 0x1e201e151e161811, 0x0101222221202e01, 0x14151e302e1f1f20, 
	0x202e2a323c331336, 0x2020212916141e30, 0x013701221e213722, 0x3720182e2e3a3d3e, 0x18201f053c011413, 0x2015292013031513, 0x010122011e290133, 0x3618162e37083d16, 
	0x20181f3836041416, 0x3826381820152a2e, 0x361301333821223f, 0x2240403022294142, 0x38302a20333b1440, 0x151911041e3d2a01, 0x2216013318382e22, 0x131630402e423a43, 
	0x44420038333c3038, 0x1f1f303b29260001, 0x2220013c30383045, 0x1340133e37404338, 0x2a404620473c3b30, 0x1919302229321e3b, 0x331e3b3c3729463b, 0x1314222048300042, 
	0x292e384047494514, 0x2a2a140118152e3c, 0x011e224a301e4337, 0x3e4236383e30444b, 0x404c3e164747332e, 0x0015162e30383745, 0x30383b473b401e3b, 0x3e4d45423e3b1542, 
	0x304e3e38474f3636, 0x2a4620372e402e4c, 0x224d134c13132e50, 0x3b2e303e303b5142, 0x483c40383c493013, 0x4615422e3b162e36, 0x3b4d2e3c48363c52, 0x473015382e454638, 
	0x45533e384e4f5430, 0x401542222230373b, 0x3b383b501330494e, 0x505444515550294d, 0x45523040524c1615, 0x48292045452e5636, 0x3b382045483e494e, 0x4f404442494c2957, 
	0x5852404d47583832, 0x562e38454c565655, 0x3b40463b362e5253, 0x4a424b4b5955425a, 0x5852404049491615, 0x545540504a3b3b36, 0x363e40553b48525b, 0x5240424d52505448, 
	0x55523e3058585429, 0x3b505a504945552e, 0x3b2e5a555555494e, 0x4940325752525c48, 0x565d5a5e5b584042, 0x2e55484949585f3b, 0x504f555545485a55, 0x4e3e435a52605554, 
	0x455b485e5b505440, 0x58502e524f3b3e45, 0x5d5b5b4e563e4d2e, 0x494851566059565a, 0x55615e5f5d5d5462, 0x50455560525a403b, 0x605b5b523e575a58, 0x63564b555264555f, 
	0x48495f5e50505a55, 0x523b3b524e3e4d55, 0x60635b4954655458, 0x635862625b665956, 0x675b5e55685d485c, 0x595f484959624d5c, 0x606160554d653e58, 0x6664565a49645c56, 
	0x5d615e6768505668, 0x5b565a68595a4d58, 0x606659564d575568, 0x6661554869595556, 0x685b5f5559696a52, 0x616b3e68595a4058, 0x60665d5e574d5f68, 0x666168555d5d556a, 
	0x6b585f6859695e69, 0x6462575869624055, 0x64665d5c5762565d, 0x6c6d525d6968556a, 0x6a6e5e6069556a5d, 0x5957626a495a656b, 0x596c645d545a6a5d, 0x6c6c6469645d6755, 
	0x5e606869596e5f68, 0x69574d5f5d626556, 0x586c645d62626b67, 0x6c6c695d60596e67, 0x5e696e685d5c6b5c, 0x6956655a5857655a, 0x556c60596b5a5e5e, 0x6f6c695d7070595c, 
	0x6a71725959675f5c, 0x596a4d5a55654b6b, 0x6b6c60606a625a6b, 0x736c6972616c7262, 0x6a6d596d706a6b6e, 0x596a575a6a575a74, 0x625959716e62626b, 0x736c695973757662, 
	0x6b597661735e5e72, 0x69554d625e5f5e57, 0x62696961726b676e, 0x7364686973757674, 0x6b696c75756e6b61, 0x76695762676e7262, 0x57727270685a7271, 0x75776e6978796965, 
	0x6b767879756e7a61, 0x726e576a6e68765f, 0x577259777b7c6e76, 0x75776e726c79727d, 0x5e71787979687a77, 0x7e67576a6e68607b, 0x626976606a6a6867, 0x71766e726c7f724b, 
	0x6776787f79687a77, 0x7b67575c6e6e7772, 0x627676726b6a7772, 0x64617e806d7f7281, 0x7272827f796e6b83, 0x676a57677e846d77, 0x6b7277726b6a7177, 0x72727e6e6d857286, 
	0x728778857f6e8883, 0x7e6a576e6a727873, 0x676e706a7c676c6c, 0x67677e6e71858089, 0x7e74728585808a84, 0x806a7b726a727985, 0x6e728b7a6a76716d, 0x676a7e6e71858c8d, 
	0x8765778585716b71, 0x77676e6a6b727985, 0x726e778e7e797378, 0x6e62678771856e89, 0x8c897e8585717a78, 0x8b728f628a807985, 0x716a728772798585, 0x83906b6782917e89, 
	0x8c86678585716a79, 0x8571766290727185, 0x92938c7277858585, 0x76908a6777916a44, 0x674b8c9491838e95, 0x85787796576e7792, 0x9772807778859485, 0x768e887b82988743, 
	0x6786939898996e71, 0x857982909a677785, 0x8593728b7891798b, 0x8c6788809b71954b, 0x677d8e9898717e8f, 0x9799718a867b7799, 0x7772769979949c8b, 0x8c8c8e8f76777186, 
	0x6a7d679898796e76, 0x9971719086677998, 0x7971957985859878, 0x8c936e8f84769b81, 0x8889939d9d9b678c, 0x927895629e87719c, 0x7999789485959c78, 0x938f728393729b7d, 
	0x869f8f9d9d8f8772, 0x9c799b909e877194, 0x9979789894957985, 0x8f6e93766e878c9e, 0x43628c9c948f6e76, 0x9971848e90879b92, 0x8f77999d94957985, 0x778c939b8787718a, 
	0x89908871958f8c71, 0x9495938c90879b99, 0x9b8f9ca0949b799c, 0x9976849b8c93998c, 0x86886e9b9b93729b, 0x9c9b6b8c8e8e9599, 0x9b939b9d948f999c, 0x9976939b87809c95, 
	0x86878f959593939b, 0x8f8c628c8c8e8f8f, 0x9595729c9d959985, 0x9b8a939b8a939c94, 0x909b8a9b9d9b938f, 0x938e869e958c8f8c, 0x8f958f999d9c9994, 0x958a879b878e9c94, 
	
};

u64 ice_sokoban_reception_room_0_dl_ice_doukutu_room_1_00007120_Tex_rgba16_pal_rgba16[] = {
	0x4a97746542975b9f, 0x6c234ad942d73a55, 0x3211321364235be1, 0x535d4b5d6ca774a7, 0x746763e14b196c21, 0x63df4ad7639f7ce9, 0x5b9d3a533a9542d9, 0x6c676c65531b31d1, 
	0x5b5d535b7ca7539f, 0x3a976c253a135bdf, 0x4b1b531942953253, 0x29cf214b74231909, 0x6be16421425584e9, 0x852b298f7ca57463, 0x5b5b6c6331cf7c65, 0x8d2b3a116bdf8529, 
	0x639d298d5b1b4a95, 0x425384a752d9956d, 0x7421952b8d295b19, 0x84e7635d9dad956b, 0x8ce952d79d6d9daf, 0x6b9f84a57c636b9d, 0x8ce79d6b73e1a5af, 0x8ca7952984657c23, 
	0xa5adadef73dfa5ef, 0xa56d635badf18ca5, 0x94e99d2b84637c21, 0xb631b5f194e7b633, 0xadafb5ef9d29be33, 0x6b5dbe73a56badad, 0xbe31c67384238c65, 0x7be15ad794a7c675, 
	0x9ce95ad9b5afad6d, 0xa52bceb5631994a5, 0x842152957bdfbdf1, 0x9ce752978c63ad6b, 0x739dd6b7c633a529, 0xd6b5bdef739fce75, 0xd6f7c631631bb5ad, 0xce73def76b5b4a53, 
	0xdf39000000000000
};

Vtx ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-480, 0, 120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-480, 0, 120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-480, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-480, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, 0, 120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, 0, 120}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {480, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-480, 0, 120}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {480, 0, 120}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {480, 0, -360}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {-480, 0, -360}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-30, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-30, 100, -360}, 0, {-16, 2032}, {0, 129, 0, 255} }},
	{{ {-90, 100, -360}, 0, {1008, 2032}, {0, 129, 0, 255} }},
	{{ {-90, 100, -380}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {-30, 100, -380}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-30, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-30, 0, -380}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {-90, 0, -380}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {-90, 0, -360}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {-30, 0, -360}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-30, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-30, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-30, 100, -380}, 0, {-16, 2032}, {129, 0, 0, 255} }},
	{{ {-30, 0, -380}, 0, {1008, 2032}, {129, 0, 0, 255} }},
	{{ {-30, 0, -360}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {-30, 100, -360}, 0, {-16, -16}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-90, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-90, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-90, 0, -380}, 0, {-16, 2032}, {127, 0, 0, 255} }},
	{{ {-90, 100, -380}, 0, {1008, 2032}, {127, 0, 0, 255} }},
	{{ {-90, 100, -360}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {-90, 0, -360}, 0, {-16, -16}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Exit_Basic_Principles_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {-120, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-120, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-120, 0, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {-120, 0, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {0, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {0, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {0, 0, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {0, 0, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Exit_Basic_Principles_mesh_layer_Opaque_vtx_0[4] = {
	{{ {-120, 0, -360}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {0, 0, -360}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {0, 0, -480}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {-120, 0, -480}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Exit_Basic_Principles_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Exit_Basic_Principles_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_ceiling_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {90, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_ceiling_001_mesh_layer_Opaque_vtx_0[4] = {
	{{ {90, 100, -360}, 0, {-16, 2032}, {0, 129, 0, 255} }},
	{{ {30, 100, -360}, 0, {1008, 2032}, {0, 129, 0, 255} }},
	{{ {30, 100, -380}, 0, {1008, -16}, {0, 129, 0, 255} }},
	{{ {90, 100, -380}, 0, {-16, -16}, {0, 129, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_ceiling_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_ceiling_001_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_floor_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {90, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_floor_001_mesh_layer_Opaque_vtx_0[4] = {
	{{ {90, 0, -380}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {30, 0, -380}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {30, 0, -360}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {90, 0, -360}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_floor_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_floor_001_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_001_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {90, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {90, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_001_mesh_layer_Opaque_vtx_0[4] = {
	{{ {90, 100, -380}, 0, {-16, 2032}, {129, 0, 0, 255} }},
	{{ {90, 0, -380}, 0, {1008, 2032}, {129, 0, 0, 255} }},
	{{ {90, 0, -360}, 0, {1008, -16}, {129, 0, 0, 255} }},
	{{ {90, 100, -360}, 0, {-16, -16}, {129, 0, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_001_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_wall_001_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_002_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {30, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 100, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 100, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {30, 0, -380}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Corridor_wall_002_mesh_layer_Opaque_vtx_0[4] = {
	{{ {30, 0, -380}, 0, {-16, 2032}, {127, 0, 0, 255} }},
	{{ {30, 100, -380}, 0, {1008, 2032}, {127, 0, 0, 255} }},
	{{ {30, 100, -360}, 0, {1008, -16}, {127, 0, 0, 255} }},
	{{ {30, 0, -360}, 0, {-16, -16}, {127, 0, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_002_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_wall_002_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Vtx ice_sokoban_reception_room_0_dl_Exit_Test_Scene_mesh_layer_Opaque_vtx_cull[8] = {
	{{ {0, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {0, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {0, 0, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {0, 0, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {120, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {120, 0, -360}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {120, 0, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
	{{ {120, 0, -480}, 0, {0, 0}, {0, 0, 0, 0} }},
};

Vtx ice_sokoban_reception_room_0_dl_Exit_Test_Scene_mesh_layer_Opaque_vtx_0[4] = {
	{{ {0, 0, -360}, 0, {-16, 1008}, {0, 127, 0, 255} }},
	{{ {120, 0, -360}, 0, {1008, 1008}, {0, 127, 0, 255} }},
	{{ {120, 0, -480}, 0, {1008, -16}, {0, 127, 0, 255} }},
	{{ {0, 0, -480}, 0, {-16, -16}, {0, 127, 0, 255} }},
};

Gfx ice_sokoban_reception_room_0_dl_Exit_Test_Scene_mesh_layer_Opaque_tri_0[] = {
	gsSPVertex(ice_sokoban_reception_room_0_dl_Exit_Test_Scene_mesh_layer_Opaque_vtx_0 + 0, 4, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSPEndDisplayList(),
};

Gfx mat_ice_sokoban_reception_room_0_dl_Walking_floor_layerOpaque[] = {
	gsSPLoadGeometryMode(G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADE | G_SHADING_SMOOTH | G_ZBUFFER),
	gsDPPipeSync(),
	gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, 0, 0, 0, 1, COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED),
	gsSPSetOtherMode(G_SETOTHERMODE_H, 4, 20, G_AD_NOISE | G_CD_MAGICSQ | G_CK_NONE | G_CYC_2CYCLE | G_PM_NPRIMITIVE | G_TC_FILT | G_TD_CLAMP | G_TF_BILERP | G_TL_TILE | G_TP_PERSP | G_TT_NONE),
	gsSPSetOtherMode(G_SETOTHERMODE_L, 0, 32, G_AC_NONE | G_RM_AA_ZB_OPA_SURF2 | G_RM_FOG_SHADE_A | G_ZS_PIXEL),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
	gsDPSetTextureImage(G_IM_FMT_I, G_IM_SIZ_8b_LOAD_BLOCK, 1, ice_sokoban_reception_room_0_dl_ice_doukutu_scene_0000FC10_Tex_i8_i8),
	gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_8b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 511, 512),
	gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_8b, 4, 0, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0),
	gsDPSetTileSize(0, 0, 0, 124, 124),
	gsSPEndDisplayList(),
};

Gfx mat_ice_sokoban_reception_room_0_dl_Ledge_layerOpaque[] = {
	gsSPLoadGeometryMode(G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADE | G_SHADING_SMOOTH | G_ZBUFFER),
	gsDPPipeSync(),
	gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, 0, 0, 0, 1, COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED),
	gsSPSetOtherMode(G_SETOTHERMODE_H, 4, 20, G_AD_NOISE | G_CD_MAGICSQ | G_CK_NONE | G_CYC_2CYCLE | G_PM_NPRIMITIVE | G_TC_FILT | G_TD_CLAMP | G_TF_BILERP | G_TL_TILE | G_TP_PERSP | G_TT_RGBA16),
	gsSPSetOtherMode(G_SETOTHERMODE_L, 0, 32, G_AC_NONE | G_RM_AA_ZB_OPA_SURF2 | G_RM_FOG_SHADE_A | G_ZS_PIXEL),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
	gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, ice_sokoban_reception_room_0_dl_ice_doukutu_room_1_00007120_Tex_rgba16_pal_rgba16),
	gsDPSetTile(0, 0, 0, 256, 5, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadTLUTCmd(5, 160),
	gsDPSetTextureImage(G_IM_FMT_CI, G_IM_SIZ_8b_LOAD_BLOCK, 1, ice_sokoban_reception_room_0_dl_ice_doukutu_room_1_00007120_Tex_rgba16_ci8),
	gsDPSetTile(G_IM_FMT_CI, G_IM_SIZ_8b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 1023, 512),
	gsDPSetTile(G_IM_FMT_CI, G_IM_SIZ_8b, 4, 0, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 6, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0),
	gsDPSetTileSize(0, 0, 0, 124, 252),
	gsSPEndDisplayList(),
};

Gfx mat_ice_sokoban_reception_room_0_dl_Exit_Basic_Principles_layerOpaque[] = {
	gsSPLoadGeometryMode(G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADE | G_SHADING_SMOOTH | G_ZBUFFER),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, 1, COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED),
	gsSPSetOtherMode(G_SETOTHERMODE_H, 4, 20, G_AD_NOISE | G_CD_MAGICSQ | G_CK_NONE | G_CYC_2CYCLE | G_PM_NPRIMITIVE | G_TC_FILT | G_TD_CLAMP | G_TF_BILERP | G_TL_TILE | G_TP_PERSP | G_TT_NONE),
	gsSPSetOtherMode(G_SETOTHERMODE_L, 0, 32, G_AC_NONE | G_RM_AA_ZB_OPA_SURF2 | G_RM_FOG_SHADE_A | G_ZS_PIXEL),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
	gsSPEndDisplayList(),
};

Gfx mat_ice_sokoban_reception_room_0_dl_Exit_Zoraban_Test_Scene_layerOpaque[] = {
	gsSPLoadGeometryMode(G_CULL_BACK | G_FOG | G_LIGHTING | G_SHADE | G_SHADING_SMOOTH | G_ZBUFFER),
	gsDPPipeSync(),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, 1, COMBINED, 0, PRIMITIVE, 0, 0, 0, 0, COMBINED),
	gsSPSetOtherMode(G_SETOTHERMODE_H, 4, 20, G_AD_NOISE | G_CD_MAGICSQ | G_CK_NONE | G_CYC_2CYCLE | G_PM_NPRIMITIVE | G_TC_FILT | G_TD_CLAMP | G_TF_BILERP | G_TL_TILE | G_TP_PERSP | G_TT_NONE),
	gsSPSetOtherMode(G_SETOTHERMODE_L, 0, 32, G_AC_NONE | G_RM_AA_ZB_OPA_SURF2 | G_RM_FOG_SHADE_A | G_ZS_PIXEL),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Floor_005_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_ceiling_011_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_floor_011_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_wall_021_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_wall_022_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Exit_Basic_Principles_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Exit_Basic_Principles_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Exit_Basic_Principles_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Exit_Basic_Principles_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_ceiling_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_ceiling_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_ceiling_001_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_floor_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_floor_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Walking_floor_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_floor_001_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_001_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_wall_001_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_wall_001_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Corridor_wall_002_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Corridor_wall_002_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Ledge_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Corridor_wall_002_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};

Gfx ice_sokoban_reception_room_0_dl_Exit_Test_Scene_mesh_layer_Opaque[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(ice_sokoban_reception_room_0_dl_Exit_Test_Scene_mesh_layer_Opaque_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_ice_sokoban_reception_room_0_dl_Exit_Zoraban_Test_Scene_layerOpaque),
	gsSPDisplayList(ice_sokoban_reception_room_0_dl_Exit_Test_Scene_mesh_layer_Opaque_tri_0),
	gsSPEndDisplayList(),
};


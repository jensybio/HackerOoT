#include "ice_sokoban_test_scene.h"

/**
 * Header Child Day (Default)
*/
SceneCmd ice_sokoban_test_room_5_header00[] = {
    SCENE_CMD_ROOM_SHAPE(&ice_sokoban_test_room_5_shapeHeader),
    SCENE_CMD_ECHO_SETTINGS(0x00),
    SCENE_CMD_ROOM_BEHAVIOR(0x00, 0x00, false, false),
    SCENE_CMD_SKYBOX_DISABLES(false, false),
    SCENE_CMD_TIME_SETTINGS(255, 255, 0),
    SCENE_CMD_END(),
};

RoomShapeNormal ice_sokoban_test_room_5_shapeHeader = {
    ROOM_SHAPE_TYPE_NORMAL,
    ARRAY_COUNT(ice_sokoban_test_room_5_shapeDListsEntry),
    ice_sokoban_test_room_5_shapeDListsEntry,
    ice_sokoban_test_room_5_shapeDListsEntry + ARRAY_COUNT(ice_sokoban_test_room_5_shapeDListsEntry)
};

RoomShapeDListsEntry ice_sokoban_test_room_5_shapeDListsEntry[0] = {
    
};


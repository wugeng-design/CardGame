cmake_minimum_required(VERSION 3.6)

set(APP_NAME CardGame)

project(${APP_NAME})

set(COCOS2DX_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cocos2d)
set(CMAKE_MODULE_PATH ${COCOS2DX_ROOT_PATH}/cmake/Modules/)

include(CocosBuildSet)
add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos ${ENGINE_BINARY_PATH}/cocos/core)

# 资源文件夹
set(GAME_RES_FOLDER "${CMAKE_CURRENT_SOURCE_DIR}/Resources")
if(APPLE OR WINDOWS)
    cocos_mark_multi_resources(common_res_files RES_TO "Resources" FOLDERS ${GAME_RES_FOLDER})
endif()

# 游戏源文件 - 使用完整路径
set(GAME_SOURCE
    ${CMAKE_CURRENT_SOURCE_DIR}/AppDelegate.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GameScene.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Model/Card.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Model/GameData.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/View/CardView.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/View/GameView.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/View/AnimationManager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Controller/GameController.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Command/Command.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Command/CommandManager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Command/FlipReplaceCommand.cpp
)

set(GAME_HEADER
    ${CMAKE_CURRENT_SOURCE_DIR}/AppDelegate.h
    ${CMAKE_CURRENT_SOURCE_DIR}/GameScene.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Model/Card.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Model/GameData.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/View/CardView.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/View/GameView.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/View/AnimationManager.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Controller/GameController.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Command/Command.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Command/CommandManager.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Command/FlipReplaceCommand.h
)

if(APPLE)
    list(APPEND GAME_SOURCE ${common_res_files})
endif()

set(all_code_files
    ${GAME_HEADER}
    ${GAME_SOURCE}
    )

add_executable(${APP_NAME} ${all_code_files})

target_link_libraries(${APP_NAME} cocos2d)

target_include_directories(${APP_NAME}
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Classes
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Model
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Classes/View
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Controller
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Classes/Command
    PRIVATE ${COCOS2DX_ROOT_PATH}/cocos/audio/include/
)

setup_cocos_app_config(${APP_NAME})

if(APPLE)
    set_target_properties(${APP_NAME} PROPERTIES RESOURCE "${GAME_RES_FOLDER}")
    if(MACOSX)
        set_target_properties(${APP_NAME} PROPERTIES
            MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/proj.ios_mac/mac/Info.plist"
        )
    endif()
endif()

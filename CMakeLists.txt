cmake_minimum_required(VERSION 3.16)

project(AmongUs VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC_SEARCH_PATHS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ui"
)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Network)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network)

set(PROJECT_SOURCES
    src/main.cpp

    src/ui/mainwindow.cpp
    src/ui/StartScreen.cpp
    src/ui/InstructionsScreen.cpp
    src/ui/LobbyScreen.cpp
    src/ui/ChatWidget.cpp
    src/ui/VotingScreen.cpp
    src/ui/GameOverScreen.cpp
    src/ui/PlayerItem.cpp
    src/ui/GameScreen.cpp
    src/ui/TaskDialog.cpp
    src/ui/EmergencyDialog.cpp
    include/ui/mainwindow.h
    include/ui/StartScreen.h
    include/ui/InstructionsScreen.h
    include/ui/LobbyScreen.h
    include/ui/ChatWidget.h
    include/ui/VotingScreen.h
    include/ui/GameOverScreen.h
    include/ui/PlayerItem.h
    include/ui/GameScreen.h
    include/ui/TaskDialog.h
    include/ui/EmergencyDialog.h

    src/network/Client.cpp
    src/network/ClientConnection.cpp
    src/network/ClientController.cpp
    src/network/GameController.cpp
    src/network/Message.cpp
    src/network/Server.cpp
    include/network/Client.h
    include/network/ClientConnection.h
    include/network/ClientController.h
    include/network/GameController.h
    include/network/Message.h
    include/network/MessageType.h
    include/network/Server.h

    src/game/ChatMessage.cpp
    src/game/DeadBody.cpp
    src/game/GameMap.cpp
    src/game/GameState.cpp
        src/game/Player.cpp
    src/game/Task.cpp
    src/game/VotingSession.cpp
    src/game/tasks/WireTask.cpp
    src/game/tasks/ConnectDotsTask.cpp
    src/game/tasks/FuelTask.cpp
    include/game/ChatMessage.h
    include/game/DeadBody.h
    include/game/GameMap.h
    include/game/GameState.h
    include/game/GameTypes.h
        include/game/Player.h
    include/game/Task.h
    include/game/tasks/WireTask.h
    include/game/VotingSession.h
    include/game/tasks/ConnectDotsTask.h
    include/game/tasks/FuelTask.h
        include/network/PlayerNetworkSession.h

    ui.qrc
    resources.qrc
        include/game/tasks/ColorButtonTask.h
        include/ui/ColorButtonTaskWidget.h
        src/ui/ColorButtonTaskWidget.cpp
        src/game/tasks/ColorButtonTask.cpp
        include/game/TaskStation.h
)

if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_add_executable(AmongUs
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        src/ui/TaskWidget.cpp
        include/ui/TaskWidget.h
        include/ui/WireTaskWidget.h
        src/ui/WireTaskWidget.cpp
        include/ui/FuelTaskWidget.h
        src/ui/FuelTaskWidget.cpp
        include/ui/InstructionsScreen.h
        src/ui/InstructionsScreen.cpp
        include/ui/SkinPicker.h
        src/ui/SkinPicker.cpp
        include/ui/ConnectDotsTaskWidget.h
        src/ui/ConnectDotsTaskWidget.cpp
    )
else()
    if(ANDROID)
        add_library(AmongUs SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(AmongUs
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_include_directories(AmongUs PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/ui"
)

target_link_libraries(AmongUs PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Network
)

if(QT_VERSION VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION
        MACOSX_BUNDLE_GUI_IDENTIFIER com.example.AmongUs
    )
endif()

set_target_properties(AmongUs PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING
        ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)

install(TARGETS AmongUs
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(AmongUs)
endif()

find_package(Catch2 3 REQUIRED)

add_executable(AmongUsTests
    src/game/test_player.cpp
    src/game/Player.cpp
    src/game/Task.cpp
    src/game/tasks/WireTask.cpp
    src/game/tasks/FuelTask.cpp
    include/game/Player.h
    include/game/Task.h
    include/game/tasks/WireTask.h
    include/game/tasks/FuelTask.h
)

target_include_directories(AmongUsTests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/ui"
)

target_link_libraries(AmongUsTests PRIVATE
    Catch2::Catch2WithMain
    Qt${QT_VERSION_MAJOR}::Widgets
)
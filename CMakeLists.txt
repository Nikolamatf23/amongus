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

# Modeli taskova

set(TASK_SOURCES

        include/game/Task.h
        src/game/Task.cpp

        include/game/tasks/WireTask.h
        src/game/tasks/WireTask.cpp

        include/game/tasks/ColorButtonTask.h
        src/game/tasks/ColorButtonTask.cpp

        include/game/tasks/ConnectDotsTask.h
        src/game/tasks/ConnectDotsTask.cpp

        include/game/tasks/FuelTask.h
        src/game/tasks/FuelTask.cpp

        include/game/tasks/PotentiometerTask.h
        src/game/tasks/PotentiometerTask.cpp
)

set(PROJECT_SOURCES

        src/main.cpp

        ${TASK_SOURCES}

        # Game

        include/game/TaskStation.h
        include/game/GameTypes.h

        include/game/ChatMessage.h
        src/game/ChatMessage.cpp

        include/game/DeadBody.h
        src/game/DeadBody.cpp

        include/game/GameMap.h
        src/game/GameMap.cpp

        include/game/GameState.h
        src/game/GameState.cpp

        include/game/Player.h
        src/game/Player.cpp

        include/game/VotingSession.h
        src/game/VotingSession.cpp

        # Task widgets

        include/ui/TaskWidget.h
        src/ui/TaskWidget.cpp

        include/ui/TaskDialog.h
        src/ui/TaskDialog.cpp

        include/ui/WireTaskWidget.h
        src/ui/WireTaskWidget.cpp

        include/ui/ColorButtonTaskWidget.h
        src/ui/ColorButtonTaskWidget.cpp

        include/ui/ConnectDotsTaskWidget.h
        src/ui/ConnectDotsTaskWidget.cpp

        include/ui/FuelTaskWidget.h
        src/ui/FuelTaskWidget.cpp

        include/ui/PotentiometerTaskWidget.h
        src/ui/PotentiometerTaskWidget.cpp

        # UI

        include/ui/mainwindow.h
        src/ui/mainwindow.cpp

        include/ui/StartScreen.h
        src/ui/StartScreen.cpp

        include/ui/InstructionsScreen.h
        src/ui/InstructionsScreen.cpp

        include/ui/LobbyScreen.h
        src/ui/LobbyScreen.cpp

        include/ui/ChatWidget.h
        src/ui/ChatWidget.cpp

        include/ui/VotingScreen.h
        src/ui/VotingScreen.cpp

        include/ui/GameOverScreen.h
        src/ui/GameOverScreen.cpp

        include/ui/PlayerItem.h
        src/ui/PlayerItem.cpp

        include/ui/GameScreen.h
        src/ui/GameScreen.cpp

        include/ui/EmergencyDialog.h
        src/ui/EmergencyDialog.cpp

        include/ui/SkinPicker.h
        src/ui/SkinPicker.cpp

        # Network

        include/network/Client.h
        src/network/Client.cpp

        include/network/ClientConnection.h
        src/network/ClientConnection.cpp

        include/network/ClientController.h
        src/network/ClientController.cpp

        include/network/GameController.h
        src/network/GameController.cpp

        include/network/Message.h
        src/network/Message.cpp

        include/network/MessageType.h

        include/network/Server.h
        src/network/Server.cpp

        include/network/PlayerNetworkSession.h

        # Resources

        ui.qrc
        resources.qrc
)

if(QT_VERSION_MAJOR GREATER_EQUAL 6)

    qt_add_executable(AmongUs
            MANUAL_FINALIZATION
            ${PROJECT_SOURCES}
    )

elseif(ANDROID)

    add_library(AmongUs SHARED
            ${PROJECT_SOURCES}
    )

else()

    add_executable(AmongUs
            ${PROJECT_SOURCES}
    )

endif()

target_include_directories(AmongUs PRIVATE
        include
        include/ui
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

# Catch2 testovi

find_package(Catch2 3 REQUIRED)

add_executable(AmongUsTests

        src/game/test_player.cpp
        src/game/test_gamestate.cpp

        include/game/Player.h
        src/game/Player.cpp

        include/game/GameState.h
        src/game/GameState.cpp

        include/game/GameMap.h
        src/game/GameMap.cpp

        include/game/DeadBody.h
        src/game/DeadBody.cpp

        ${TASK_SOURCES}
)

target_include_directories(AmongUsTests PRIVATE
        include
        include/ui
)

target_link_libraries(AmongUsTests PRIVATE
        Catch2::Catch2WithMain
        Qt${QT_VERSION_MAJOR}::Widgets
)

enable_testing()

add_test(
        NAME AmongUsTests
        COMMAND AmongUsTests
)
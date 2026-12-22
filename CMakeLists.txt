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

        src/game/Task.h
        src/game/Task.cpp

        src/game/tasks/WireTask.h
        src/game/tasks/WireTask.cpp

        src/game/tasks/ColorButtonTask.h
        src/game/tasks/ColorButtonTask.cpp

        src/game/tasks/ConnectDotsTask.h
        src/game/tasks/ConnectDotsTask.cpp

        src/game/tasks/FuelTask.h
        src/game/tasks/FuelTask.cpp

        src/game/tasks/PotentiometerTask.h
        src/game/tasks/PotentiometerTask.cpp

        src/game/tasks/HandleTask.h
        src/game/tasks/HandleTask.cpp

        src/game/tasks/DataTask.h
        src/game/tasks/DataTask.cpp
)

set(PROJECT_SOURCES

        src/main.cpp

        ${TASK_SOURCES}

        # Game

        src/game/TaskStation.h
        src/game/GameTypes.h

        src/game/ChatMessage.h
        src/game/ChatMessage.cpp

        src/game/DeadBody.h
        src/game/DeadBody.cpp

        src/game/GameMap.h
        src/game/GameMap.cpp

        src/game/GameState.h
        src/game/GameState.cpp

        src/game/Player.h
        src/game/Player.cpp

        src/game/VotingSession.h
        src/game/VotingSession.cpp

        # Task widgets

        src/ui/TaskWidget.h
        src/ui/TaskWidget.cpp

        src/ui/TaskDialog.h
        src/ui/TaskDialog.cpp

        src/ui/WireTaskWidget.h
        src/ui/WireTaskWidget.cpp

        src/ui/ColorButtonTaskWidget.h
        src/ui/ColorButtonTaskWidget.cpp

        src/ui/ConnectDotsTaskWidget.h
        src/ui/ConnectDotsTaskWidget.cpp

        src/ui/FuelTaskWidget.h
        src/ui/FuelTaskWidget.cpp

        src/ui/PotentiometerTaskWidget.h
        src/ui/PotentiometerTaskWidget.cpp

        src/ui/HandleTaskWidget.h
        src/ui/HandleTaskWidget.cpp

        src/ui/DataTaskWidget.h
        src/ui/DataTaskWidget.cpp

        # UI

        src/ui/RoleRevealScreen.h
        src/ui/RoleRevealScreen.cpp

        src/ui/mainwindow.h
        src/ui/mainwindow.cpp

        src/ui/StartScreen.h
        src/ui/StartScreen.cpp

        src/ui/InstructionsScreen.h
        src/ui/InstructionsScreen.cpp

        src/ui/LobbyScreen.h
        src/ui/LobbyScreen.cpp

        src/ui/ChatWidget.h
        src/ui/ChatWidget.cpp

        src/ui/VotingScreen.h
        src/ui/VotingScreen.cpp

        src/ui/GameOverScreen.h
        src/ui/GameOverScreen.cpp

        src/ui/PlayerItem.h
        src/ui/PlayerItem.cpp

        src/ui/GameScreen.h
        src/ui/GameScreen.cpp

        src/ui/MiniMapDialog.h
        src/ui/MiniMapDialog.cpp

        src/ui/TaskProgressBar.h
        src/ui/TaskProgressBar.cpp

        src/ui/EmergencyDialog.h
        src/ui/EmergencyDialog.cpp

        src/ui/SkinPicker.h
        src/ui/SkinPicker.cpp

        # Network

        src/network/Client.h
        src/network/Client.cpp

        src/network/ClientConnection.h
        src/network/ClientConnection.cpp

        src/network/ClientController.h
        src/network/ClientController.cpp

        src/network/GameController.h
        src/network/GameController.cpp

        src/network/Message.h
        src/network/Message.cpp

        src/network/MessageType.h

        src/network/Server.h
        src/network/Server.cpp

        src/network/PlayerNetworkSession.h

        # Resources

        ui.qrc
        resources.qrc
)

if(QT_VERSION_MAJOR GREATER_EQUAL 6)

    qt_add_executable(AmongUs
            MANUAL_FINALIZATION
            ${PROJECT_SOURCES}
            src/ui/VentMapDialog.h
            src/ui/VentMapDialog.cpp
            src/game/test_chatmessage.cpp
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
        src
        src/ui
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

# Catch2 testovi (preskaču se ako Catch2 nije instaliran)

find_package(Catch2 3 QUIET)

if(Catch2_FOUND)

    add_executable(AmongUsTests

            src/game/test_chatmessage.cpp
            src/game/ChatMessage.cpp
            src/game/ChatMessage.h

            src/game/test_player.cpp
            src/game/test_gamestate.cpp

            src/game/Player.h
            src/game/Player.cpp

            src/game/GameState.h
            src/game/GameState.cpp

            src/game/GameMap.h
            src/game/GameMap.cpp

            src/game/DeadBody.h
            src/game/DeadBody.cpp

            ${TASK_SOURCES}
    )

    target_include_directories(AmongUsTests PRIVATE
            src
            src/ui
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

else()

    message(STATUS "Catch2 nije pronađen - AmongUsTests se preskače")

endif()
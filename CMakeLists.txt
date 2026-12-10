cmake_minimum_required(VERSION 3.16)

project(Laba_7 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        objects.h
        objects.cpp
        figures.h
        figuers.cpp
        factory.h
        factory.cpp
        group.h
        group.cpp
        container.h
        container.cpp
        paintbox.h
        paintbox.cpp
        tools.h
        createcommand.h
        createcommand.cpp
        arrow.h
        arrow.cpp
        geometryobject.h
        geometryobject.cpp
        movecollector.h
        movecollector.cpp
        observer.h
        statebuffer.h
        statebuffer.cpp
        stateindex.h
        stateindex.cpp
        clipboard.h
        clipboard.cpp
        tree.h
        tree.cpp
        propertypanel.h
        propertypanel.cpp
        commands/command.h
        commands/history.h
        commands/history.cpp
        commands/mouse.h
        commands/mouse.cpp
        commands/sizecollect.h
        commands/sizecollect.cpp
        commands/selectcollect.h
        commands/selectcollect.cpp
        commands/select.h
        commands/select.cpp
        commands/createobject.h
        commands/createobject.cpp
        commands/deleteobjects.h
        commands/deleteobjects.cpp
        commands/move.h
        commands/move.cpp
        commands/resize.h
        commands/resize.cpp
        commands/mousemove.h
        commands/mousemove.cpp
        commands/mouseresize.h
        commands/mouseresize.cpp
        commands/setborders.h
        commands/setborders.cpp
        commands/setcolor.h
        commands/setcolor.cpp
        commands/makegroup.h
        commands/makegroup.cpp
        commands/ungroup.h
        commands/ungroup.cpp
        commands/load.h
        commands/load.cpp
        commands/save.h
        commands/save.cpp
        commands/copy.h
        commands/copy.cpp
        commands/createarrow.h
        commands/createarrow.cpp
        commands/cut.h
        commands/cut.cpp
        commands/paste.h
        commands/paste.cpp
        commands/setproperty.h
        commands/setproperty.cpp
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Laba_7
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET Laba_7 APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(Laba_7 SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(Laba_7
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_include_directories(Laba_7 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(Laba_7 PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Laba_7)
endif()
set_target_properties(Laba_7 PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Laba_7
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Laba_7)
endif()

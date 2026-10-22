cmake_minimum_required(VERSION 3.21)

project(ClientApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 CONFIG REQUIRED COMPONENTS 
    Core
    Gui
    Widgets
    OpenGL
    OpenGLWidgets
)
find_package(cpr CONFIG REQUIRED)
find_package(unofficial-enet CONFIG REQUIRED)

file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc"
)

file(GLOB_RECURSE APP_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

#file(GLOB_RECURSE APP_FORMS CONFIGURE_DEPENDS
#    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.ui"
#)

file(GLOB_RECURSE APP_RESOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/*.qrc"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.qrc"
)

qt_add_executable(${PROJECT_NAME}
    ${APP_SOURCES}
    ${APP_HEADERS}
    ${APP_FORMS}
    ${APP_RESOURCES}
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
    cpr::cpr
    unofficial::enet::enet
    $<$<PLATFORM_ID:Windows>:ws2_32>
    $<$<PLATFORM_ID:Windows>:winmm>
)


set_target_properties(${PROJECT_NAME} PROPERTIES
    WIN32_EXECUTABLE TRUE
)

set_property(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME}
)

if(WIN32)
    get_target_property(QT_CORE_DLL
        Qt6::Core
        IMPORTED_LOCATION_DEBUG
    )

    if(NOT QT_CORE_DLL)
        get_target_property(QT_CORE_DLL
            Qt6::Core
            IMPORTED_LOCATION_RELEASE
        )
    endif()

    get_filename_component(QT_BIN_DIR
        "${QT_CORE_DLL}"
        DIRECTORY
    )

    get_filename_component(QT_PREFIX_DIR
        "${QT_BIN_DIR}"
        DIRECTORY
    )

    set(QT_PLATFORMS_DIR
        "${QT_PREFIX_DIR}/Qt6/plugins/platforms"
    )

    if(NOT EXISTS "${QT_PLATFORMS_DIR}")
        message(FATAL_ERROR
            "Qt platforms directory not found: ${QT_PLATFORMS_DIR}"
        )
    endif()

    add_custom_command(TARGET ClientApp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${QT_PLATFORMS_DIR}"
            "$<TARGET_FILE_DIR:ClientApp>/platforms"
        COMMENT "Copying Qt platform plugins"
        VERBATIM
    )
endif()
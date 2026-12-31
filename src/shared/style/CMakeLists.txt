cmake_minimum_required(VERSION 3.21)
project(katerial_style LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)

# launch.sh shows this text to the user.
macro(stop reason)
    message("katerial: ${reason}") # on its own, because FATAL_ERROR breaks long lines
    message(FATAL_ERROR "The skin cannot be built here.")
endmacro()
set(oldest_qt 6.8)
set(oldest_frameworks 6.13)
find_package(Qt6 QUIET COMPONENTS Widgets Qml Quick DBus)
foreach(package Qt6 KF6KirigamiPlatform KF6IconThemes KF6Config KF6CoreAddons KF6KCMUtils KF6I18n KF6WidgetsAddons)
    find_package(${package} QUIET)
    if(NOT ${package}_FOUND)
        stop("The skin needs the development files of ${package} to build itself. Please install them.")
    endif()
endforeach()
if(Qt6_VERSION VERSION_LESS oldest_qt OR KF6IconThemes_VERSION VERSION_LESS oldest_frameworks)
    stop("The skin needs Qt ${oldest_qt} and KDE Frameworks ${oldest_frameworks} or newer. This computer has ${Qt6_VERSION} and ${KF6IconThemes_VERSION}.")
endif()

# The style plugin
add_library(katerial MODULE katerial.cpp basic.h dialogs.h theme.h motion.h quick.h)
target_link_libraries(katerial PRIVATE Qt6::Widgets Qt6::Qml Qt6::DBus KF6::KirigamiPlatform KF6::IconThemes KF6::ConfigGui KF6::I18n KF6::WidgetsAddons)
target_compile_options(katerial PRIVATE -Wall -Wextra)
set_target_properties(katerial PROPERTIES LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins/styles")

# Loads the finished skin once, see launch.sh
add_executable(check check.cpp)
target_link_libraries(check PRIVATE Qt6::Widgets Qt6::Quick)

add_subdirectory(../settings "${CMAKE_BINARY_DIR}/settings")

# The icon themes, drawn from the symbol font
set(icons "${CMAKE_CURRENT_SOURCE_DIR}/../icons")
set(themes "${CMAKE_BINARY_DIR}/share/icons")
set(theme "${themes}/KaterialReskin")
add_executable(draw_icons "${icons}/draw_icons.cpp")
target_link_libraries(draw_icons PRIVATE Qt6::Gui)
add_custom_command(OUTPUT "${theme}/index.theme"
    COMMAND ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=offscreen $<TARGET_FILE:draw_icons> "${icons}" "${themes}" "${icons}/../fonts/KaterialSymbols.ttf"
    COMMAND ${CMAKE_COMMAND} -E copy "${icons}/files.theme" "${theme}Theme/index.theme"
    COMMAND ${CMAKE_COMMAND} -E copy "${icons}/files.theme" "${theme}Kde/index.theme"
    COMMAND ${CMAKE_COMMAND} -E copy "${icons}/files.theme" "${theme}Single/index.theme"
    COMMAND ${CMAKE_COMMAND} -E copy "${icons}/index.theme" "${theme}/index.theme"
    DEPENDS draw_icons "${icons}/icons.txt" "${icons}/files.txt" "${icons}/index.theme" "${icons}/files.theme"
    VERBATIM) # for paths with quotes in them
add_custom_target(icons ALL DEPENDS "${theme}/index.theme")

# Kirigami looks for a platform plugin named after the Quick style, else it uses a basic one
# that ignores KDE's settings. Ours is KDE's own plugin under our style's name.
find_file(kirigami_platform "plugins/kf6/kirigami/platform/org.kde.desktop.so" PATHS "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_PLUGINS}/.." NO_DEFAULT_PATH REQUIRED)
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/plugins/kf6/kirigami/platform")
set(styles Katerial KaterialHaruna) # Haruna's is in skins/haruna/controls
foreach(style ${styles})
    file(CREATE_LINK "${kirigami_platform}" "${CMAKE_BINARY_DIR}/plugins/kf6/kirigami/platform/${style}.so" SYMBOLIC)
endforeach()

# Kirigami looks for restyled parts in styles/<style name>/ of its own folder. So make a
# folder of links to KDE's files, with ours added as styles/Katerial.
find_path(qml_folder "org/kde/kirigami/qmldir" PATHS "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_QML}" NO_DEFAULT_PATH REQUIRED)
set(kirigami "${CMAKE_BINARY_DIR}/qml/org/kde/kirigami")
file(REMOVE_RECURSE "${kirigami}")
file(MAKE_DIRECTORY "${kirigami}/styles")
file(GLOB parts "${qml_folder}/org/kde/kirigami/*" "${qml_folder}/org/kde/kirigami/styles/*")
list(REMOVE_ITEM parts "${qml_folder}/org/kde/kirigami/styles")
foreach(part ${parts})
    file(RELATIVE_PATH name "${qml_folder}/org/kde/kirigami" "${part}")
    file(CREATE_LINK "${part}" "${kirigami}/${name}" SYMBOLIC)
endforeach()
foreach(style ${styles})
    file(CREATE_LINK "${CMAKE_CURRENT_SOURCE_DIR}/../kirigami" "${kirigami}/styles/${style}" SYMBOLIC)
endforeach()

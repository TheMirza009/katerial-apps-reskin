cmake_minimum_required(VERSION 3.21)
project(katerial_style LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
find_package(Qt6 6.7 REQUIRED COMPONENTS Widgets Qml Quick)
find_package(KF6KirigamiPlatform REQUIRED)
find_package(KF6IconThemes REQUIRED)

# The style plugin
add_library(katerial MODULE katerial.cpp theme.h motion.h quick.h)
target_link_libraries(katerial PRIVATE Qt6::Widgets Qt6::Qml KF6::KirigamiPlatform KF6::IconThemes)
target_compile_options(katerial PRIVATE -Wall -Wextra)
set_target_properties(katerial PROPERTIES LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins/styles")

# The icon theme, drawn from the Material Symbols font
set(icons "${CMAKE_CURRENT_SOURCE_DIR}/../icons")
set(theme "${CMAKE_BINARY_DIR}/share/icons/Katerial")
add_executable(draw_icons "${icons}/draw_icons.cpp")
target_link_libraries(draw_icons PRIVATE Qt6::Gui)
add_custom_command(OUTPUT "${theme}/index.theme"
    COMMAND ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=offscreen $<TARGET_FILE:draw_icons> "${icons}/icons.txt" "${theme}"
    COMMAND ${CMAKE_COMMAND} -E copy "${icons}/index.theme" "${theme}/index.theme"
    DEPENDS draw_icons "${icons}/icons.txt" "${icons}/index.theme")
add_custom_target(icons ALL DEPENDS "${theme}/index.theme")

# Kirigami looks for a platform plugin named after the Quick style, else it uses a basic one
# that ignores KDE's settings. Ours is KDE's own plugin under our style's name.
find_file(kirigami_platform "plugins/kf6/kirigami/platform/org.kde.desktop.so" PATHS "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_LIBS}/qt6" /usr/lib/qt6 NO_DEFAULT_PATH REQUIRED)
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/plugins/kf6/kirigami/platform")
file(CREATE_LINK "${kirigami_platform}" "${CMAKE_BINARY_DIR}/plugins/kf6/kirigami/platform/Katerial.so" SYMBOLIC)

# Kirigami looks for restyled parts in styles/<style name>/ of its own folder. So make a
# folder of links to KDE's files, with ours added as styles/Katerial.
find_path(qml_folder "org/kde/kirigami/qmldir" PATHS "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_QML}" /usr/lib/qt6/qml NO_DEFAULT_PATH REQUIRED)
set(kirigami "${CMAKE_BINARY_DIR}/qml/org/kde/kirigami")
file(REMOVE_RECURSE "${kirigami}")
file(MAKE_DIRECTORY "${kirigami}/styles")
file(GLOB parts "${qml_folder}/org/kde/kirigami/*" "${qml_folder}/org/kde/kirigami/styles/*")
list(REMOVE_ITEM parts "${qml_folder}/org/kde/kirigami/styles")
foreach(part ${parts})
    file(RELATIVE_PATH name "${qml_folder}/org/kde/kirigami" "${part}")
    file(CREATE_LINK "${part}" "${kirigami}/${name}" SYMBOLIC)
endforeach()
file(CREATE_LINK "${CMAKE_CURRENT_SOURCE_DIR}/../kirigami" "${kirigami}/styles/Katerial" SYMBOLIC)

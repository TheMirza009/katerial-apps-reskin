# The Katerial Reskin page. It has its own plugin folder, so System Settings can have it without the skin.
# Without KDE's kcmutils_add_qml_kcm() and kconfig_add_kcfg_files(): they break on paths with quotes or "&".
set(CMAKE_INCLUDE_CURRENT_DIR ON) # for the generated settings.h
add_custom_command(OUTPUT settings.h settings.cpp
    COMMAND KF6::kconfig_compiler "${CMAKE_CURRENT_SOURCE_DIR}/settings.kcfg" "${CMAKE_CURRENT_SOURCE_DIR}/settings.kcfgc" -d "${CMAKE_CURRENT_BINARY_DIR}/"
    DEPENDS settings.kcfg settings.kcfgc
    VERBATIM)
qt_add_resources(ui page.qrc)
add_library(kcm_katerialreskin MODULE page.cpp settings.cpp settings.h ${ui})
target_link_libraries(kcm_katerialreskin PRIVATE Qt6::Quick KF6::ConfigGui KF6::CoreAddons KF6::KCMUtilsQuick)
set_target_properties(kcm_katerialreskin PROPERTIES
    PREFIX "" # its file name is its id
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/page/plasma/kcms/systemsettings")

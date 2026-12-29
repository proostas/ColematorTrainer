cmake_minimum_required(VERSION 3.19)
project(ColematorTrainer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Sql Charts)

qt_standard_project_setup()

qt_add_executable(ColematorTrainer
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    model.h model.cpp
    keylabel.h keylabel.cpp
    storage.h storage.cpp
    sessionsmodel.h sessionsmodel.cpp
    sessionsdialog.h sessionsdialog.cpp
    layerselector.h layerselector.cpp
    chartdialog.h chartdialog.cpp
)

target_include_directories(ColematorTrainer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ColematorTrainer
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Sql
        Qt::Charts
)

include(GNUInstallDirs)

install(TARGETS ColematorTrainer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ColematorTrainer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

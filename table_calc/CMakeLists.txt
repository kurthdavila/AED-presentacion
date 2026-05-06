cmake_minimum_required(VERSION 3.19)
project(table_calc LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Gui Qml Quick)

qt_standard_project_setup()

qt_add_executable(table_calc
    WIN32 MACOSX_BUNDLE
    main.cpp


    mainwindow.ui
    SparseMatrix.h
    Table_gui.h
    Table_gui.cpp
)

target_link_libraries(table_calc
    PRIVATE
        Qt::Widgets
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick

)

install(TARGETS table_calc
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET table_calc
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

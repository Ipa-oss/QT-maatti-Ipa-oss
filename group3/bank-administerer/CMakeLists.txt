cmake_minimum_required(VERSION 3.19)
project(bank-administerer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network SerialPort)

qt_standard_project_setup()

qt_add_executable(bank-administerer
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    restapi.h
    restapi.cpp
    kortinlukija.h kortinlukija.cpp
    kortti.h kortti.cpp kortti.ui
    tili.h tili.cpp tili.ui
    menu.h menu.cpp menu.ui
    asiakassearch.h asiakassearch.cpp asiakassearch.ui
    adminwindow.h adminwindow.cpp adminwindow.ui


)

target_link_libraries(bank-administerer
    PRIVATE
        Qt::Core
        Qt::Widgets
	Qt::Network
        Qt::SerialPort
)

install(TARGETS bank-administerer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET bank-administerer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

cmake_minimum_required(VERSION 3.19)
project(bank-automat LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network)
find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets SerialPort) # Kortinlukija


qt_standard_project_setup()

qt_add_executable(bank-automat
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    pin.h pin.cpp pin.ui
    kayttaja.h kayttaja.cpp kayttaja.ui
    nostoui.h nostoui.cpp nostoui.ui
    restapi.h restapi.cpp
    kortinlukija.h kortinlukija.cpp
    saldoui.h saldoui.cpp saldoui.ui
    tilitapahtumat.h tilitapahtumat.cpp tilitapahtumat.ui

)

target_link_libraries(bank-automat
    PRIVATE
        Qt::Core
        Qt::Widgets
	Qt::Network
)
target_link_libraries(bank-automat PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::SerialPort)


include(GNUInstallDirs)

install(TARGETS bank-automat
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET bank-automat
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

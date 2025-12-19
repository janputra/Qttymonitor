set(SOURCES
    main.cpp
    serialmanager.cpp
    ../resources.qrc
)

if(WIN32)
    qt_add_executable(Qttymonitor WIN32
        ${SOURCES}
    )
else()
    qt_add_executable(Qttymonitor
        ${SOURCES}
    )
endif()

target_link_libraries(Qttymonitor
    PRIVATE Qt6::Core Qt6::Quick Qt6::SerialPort
)

# Add QML import path
set_target_properties(Qttymonitor PROPERTIES
    QML_IMPORT_PATH "${CMAKE_SOURCE_DIR}/qml"
)

# Bundle qml and resources
install(TARGETS Qttymonitor)
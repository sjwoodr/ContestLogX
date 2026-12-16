cmake_minimum_required(VERSION 3.16)

project(ContestLogX VERSION 0.9.18 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Widgets
    Network
    Xml
    Multimedia
    SerialPort
)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)

# Source files
set(SOURCES
    src/main.cpp
    src/ui/mainWindow.cpp
    src/ui/mainWindowCloud.cpp
    src/ui/rigControlDialog.cpp
    src/ui/freqModeDialog.cpp
    src/ui/cwWindow.cpp
    src/ui/cwMemoriesDialog.cpp
    src/ui/ssbMemoriesDialog.cpp
    src/ui/ssbKeyingSetupDialog.cpp
    src/ui/ssbMemoriesWidget.cpp
    src/ui/dxClusterPanel.cpp
    src/ui/bandMapWidget.cpp
    src/ui/scoreWidget.cpp
    src/ui/rateWidget.cpp
    src/ui/nextSerialWidget.cpp
    src/ui/multiplierWidget.cpp
    src/ui/preferencesDialog.cpp
    src/stationClassDialog.cpp
    src/contestSelectDialog.cpp
    src/ui/shortcutsDialog.cpp
    src/ui/qsoEditDialog.cpp
    src/ui/cabrilloDialog.cpp
    src/ui/callHistoryDialog.cpp
    src/ui/scpDialog.cpp
    src/ui/scpWidget.cpp
    src/ui/scpLineEdit.cpp
    src/ui/termsDialog.cpp
    src/contestEngine.cpp
    src/core/qsoRecord.cpp
    src/core/qsoListModel.cpp
    src/core/fileHandler.cpp
    src/core/contestInfo.cpp
    src/core/stationInfo.cpp
    src/core/exchangeField.cpp
    src/core/loadingWorker.cpp
    src/core/scoringWorker.cpp
    src/callHistory.cpp
    src/superCheckPartial.cpp
    src/fileformats/clxFile.cpp
    src/fileformats/adifFile.cpp
    src/fileformats/cabrilloFile.cpp
    src/fileformats/csvFile.cpp
    src/rig/flrigClient.cpp
    src/rig/hamlibClient.cpp
    src/rig/mockedRigClient.cpp
    src/rig/winKeyerClient.cpp
    src/utils/settings.cpp
    src/utils/debugLogger.cpp
    src/utils/bandPlan.cpp
    src/utils/callsignUtils.cpp
    src/utils/modeUtils.cpp
    src/utils/contestDefUtils.cpp
    src/utils/iotaUtils.cpp
    src/utils/cabrilloDefaults.cpp
    src/utils/exportFormat.cpp
    src/utils/tuneAwayTracker.cpp
    src/utils/ttsManager.cpp
    src/utils/piperManager.cpp
    src/database/dxccDatabase.cpp
    src/database/eadxDatabase.cpp
    src/qrzcqApi.cpp
    src/qrzApi.cpp
    src/net/onlineScoreClient.cpp
    src/net/wsjtxListener.cpp
    src/net/clxSnapshot.cpp
    src/net/httpServer.cpp
    src/net/s3Signer.cpp
    src/net/s3StorageWorker.cpp
    src/net/s3StorageProvider.cpp
    src/ui/qrCodeWidget.cpp
    third_party/qrcodegen/qrcodegen.cpp
    src/audio/binChannel.cpp
    src/audio/cwDecoder.cpp
    src/audio/audioCapture.cpp
    src/audio/cwDecoderWorker.cpp
    src/audio/morseEncoder.cpp
    src/audio/practiceContentGenerator.cpp
    src/audio/practiceAudioSource.cpp
    src/ui/cwDecoderWidget.cpp
    src/ui/debugLogViewer.cpp
)

set(HEADERS
    include/mainWindow.h
    include/rigControlDialog.h
    include/stationClassDialog.h
    include/contestSelectDialog.h
    include/shortcutsDialog.h
    include/preferencesDialog.h
    include/theme.h
    include/cabrilloDialog.h
    include/cabrilloFile.h
    include/adifFile.h
    include/csvFile.h
    include/callHistoryDialog.h
    include/scpDialog.h
    include/scpWidget.h
    include/scpLineEdit.h
    include/termsDialog.h
    include/qsoEditDialog.h
    include/contestEngine.h
    include/scoreWidget.h
    include/rateWidget.h
    include/nextSerialWidget.h
    include/multiplierWidget.h
    src/ui/freqModeDialog.h
    src/ui/cwWindow.h
    src/ui/cwMemoriesDialog.h
    src/ui/ssbMemoriesDialog.h
    src/ui/ssbKeyingSetupDialog.h
    include/ssbMemoriesWidget.h
    src/ui/dxClusterPanel.h
    include/bandMapWidget.h
    include/qsoRecord.h
    include/qsoListModel.h
    include/fileHandler.h
    include/contestInfo.h
    include/stationInfo.h
    include/exchangeField.h
    include/loadingWorker.h
     include/scoringWorker.h
     include/clxFile.h
     include/rigInterface.h
     include/flrigClient.h
     include/hamlibClient.h
     include/mockedRigClient.h
     include/winKeyerClient.h
     include/cwKeyerInterface.h
     include/settings.h
     include/callHistory.h
     include/superCheckPartial.h
     include/debugLogger.h
     include/debugLogViewer.h
     include/ttsManager.h
     include/piperManager.h
     src/utils/bandPlan.h
     src/utils/callsignUtils.h
     src/utils/modeUtils.h
     src/utils/contestDefUtils.h
     src/utils/iotaUtils.h
     src/utils/cabrilloDefaults.h
     src/utils/exportFormat.h
     src/utils/tuneAwayTracker.h
     include/dxccDatabase.h
     include/eadxDatabase.h
     include/qrzcqApi.h
     include/qrzApi.h
     include/onlineScoreClient.h
     include/wsjtxListener.h
     include/net/clxSnapshot.h
     include/net/httpServer.h
     include/net/cloudStorageTypes.h
     include/net/cloudStorageProvider.h
     include/net/s3Signer.h
     include/net/s3StorageWorker.h
     include/net/s3StorageProvider.h
     include/qrCodeWidget.h
     third_party/qrcodegen/qrcodegen.hpp
     include/audio/audioTypes.h
     include/audio/morseTable.h
     include/audio/spscRingBuffer.h
     include/audio/binChannel.h
     include/audio/cwDecoder.h
     include/audio/audioCapture.h
     include/audio/cwDecoderWorker.h
     include/audio/morseEncoder.h
     include/audio/practiceContentGenerator.h
     include/audio/practiceAudioSource.h
     include/cwDecoderWidget.h
)

# UI files
set(UI_FILES
    ui/mainWindow.ui
)

# Qt resources
set(RESOURCES
    resources/resources.qrc
)

# Windows application icon
if(WIN32)
    set(WIN_RESOURCES resources/contestlogx.rc)
endif()

# Create executable
add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
    ${UI_FILES}
    ${RESOURCES}
    ${WIN_RESOURCES}
)

# Link Qt libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
    Qt6::Xml
    Qt6::Multimedia
    Qt6::SerialPort
)

# macOS: link Qt's microphone permission backend. Qt only pulls it in
# automatically for qt_add_executable targets whose MACOSX_BUNDLE_INFO_PLIST
# declares NSMicrophoneUsageDescription; ours is a plain add_executable and the
# Info.plist is written later by scripts/build-macos-bundle.sh. Without the
# plugin, QCoreApplication::checkPermission(QMicrophonePermission) always
# returns Denied and the CW Decoder refuses to start even when System
# Settings allows ContestLogX.
#
# The plugin's request half (the code that shows the macOS consent prompt) is
# linked separately, only when the target carries the property Qt's Info.plist
# scan would set; without it requestPermission() answers Denied without ever
# prompting. Set that property by hand too.
if(APPLE AND TARGET Qt6::QDarwinMicrophonePermissionPlugin)
    qt_import_plugins(${PROJECT_NAME} INCLUDE Qt6::QDarwinMicrophonePermissionPlugin)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        _qt_has_QDarwinMicrophonePermissionPlugin_usage_description TRUE)
endif()

# Installation
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

install(DIRECTORY contests/
    DESTINATION share/contestlogx/contests
    FILES_MATCHING PATTERN "*.json"
)

install(FILES data/default_layout.json
    DESTINATION share/contestlogx/data
)

install(FILES ContestLogX.desktop
    DESTINATION share/applications
)

install(FILES resources/contestlogx.png
    DESTINATION share/icons/hicolor/256x256/apps
)

# Enable testing
option(BUILD_TESTS "Build unit tests" ON)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

cmake_minimum_required(VERSION 3.20)

project(OpenRGBQtFree LANGUAGES C CXX OBJCXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_OSX_ARCHITECTURES "arm64" CACHE STRING "" FORCE)
set(CMAKE_OSX_DEPLOYMENT_TARGET "14.2" CACHE STRING "" FORCE)

get_filename_component(SRC "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
# Redistributable dependency prefix built from inputs/deps-src at minos 14.2.
# No Homebrew or system-wide package lookup is used here.
if(NOT DEP_PREFIX)
    message(FATAL_ERROR "DEP_PREFIX must point at the staged hidapi/libusb/mbedtls install")
endif()

file(GLOB_RECURSE ALL_CONTROLLER_CPP RELATIVE "${SRC}" "${SRC}/Controllers/*.cpp")
set(CONTROLLER_CPP "")
foreach(ctrl ${ALL_CONTROLLER_CPP})
    get_filename_component(ctrl_name "${ctrl}" NAME)
    if(ctrl_name MATCHES "_Windows|_Linux|_FreeBSD")
        if(NOT ctrl_name MATCHES "_MacOS")
            continue()
        endif()
    endif()
    if(ctrl MATCHES "SinowealthController/GenesisXenon200Controller/GenesisXenon200Controller.cpp")
        continue()
    endif()
    list(APPEND CONTROLLER_CPP "${ctrl}")
endforeach()

file(GLOB_RECURSE CONTROLLER_DIRS LIST_DIRECTORIES true "${SRC}/Controllers/*")
set(CONTROLLER_INCLUDE_DIRS "")
foreach(ctrl_dir ${CONTROLLER_DIRS})
    if(IS_DIRECTORY "${ctrl_dir}")
        list(APPEND CONTROLLER_INCLUDE_DIRS "${ctrl_dir}")
    endif()
endforeach()

set(OPENRGB_SOURCES
    dependencies/hueplusplus-1.2.0/src/Action.cpp
    dependencies/hueplusplus-1.2.0/src/APICache.cpp
    dependencies/hueplusplus-1.2.0/src/BaseDevice.cpp
    dependencies/hueplusplus-1.2.0/src/BaseHttpHandler.cpp
    dependencies/hueplusplus-1.2.0/src/Bridge.cpp
    dependencies/hueplusplus-1.2.0/src/BridgeConfig.cpp
    dependencies/hueplusplus-1.2.0/src/CLIPSensors.cpp
    dependencies/hueplusplus-1.2.0/src/ColorUnits.cpp
    dependencies/hueplusplus-1.2.0/src/EntertainmentMode.cpp
    dependencies/hueplusplus-1.2.0/src/ExtendedColorHueStrategy.cpp
    dependencies/hueplusplus-1.2.0/src/ExtendedColorTemperatureStrategy.cpp
    dependencies/hueplusplus-1.2.0/src/Group.cpp
    dependencies/hueplusplus-1.2.0/src/HueCommandAPI.cpp
    dependencies/hueplusplus-1.2.0/src/HueDeviceTypes.cpp
    dependencies/hueplusplus-1.2.0/src/HueException.cpp
    dependencies/hueplusplus-1.2.0/src/Light.cpp
    dependencies/hueplusplus-1.2.0/src/ModelPictures.cpp
    dependencies/hueplusplus-1.2.0/src/NewDeviceList.cpp
    dependencies/hueplusplus-1.2.0/src/Scene.cpp
    dependencies/hueplusplus-1.2.0/src/Schedule.cpp
    dependencies/hueplusplus-1.2.0/src/Sensor.cpp
    dependencies/hueplusplus-1.2.0/src/SimpleBrightnessStrategy.cpp
    dependencies/hueplusplus-1.2.0/src/SimpleColorHueStrategy.cpp
    dependencies/hueplusplus-1.2.0/src/SimpleColorTemperatureStrategy.cpp
    dependencies/hueplusplus-1.2.0/src/StateTransaction.cpp
    dependencies/hueplusplus-1.2.0/src/TimePattern.cpp
    dependencies/hueplusplus-1.2.0/src/UPnP.cpp
    dependencies/hueplusplus-1.2.0/src/Utils.cpp
    dependencies/hueplusplus-1.2.0/src/ZLLSensors.cpp
    dependencies/libe131/src/e131.c
    qtfree/qtfree_startup.cpp
    cli.cpp
    DetectionManager.cpp
    dmiinfo/dmiinfo.cpp
    JsonUtils.cpp
    LogManager.cpp
    NetworkClient.cpp
    NetworkProtocol.cpp
    NetworkServer.cpp
    ProfileManager.cpp
    ResourceManager.cpp
    SPDAccessor/DDR4DirectAccessor.cpp
    SPDAccessor/DDR5DirectAccessor.cpp
    SPDAccessor/SPDAccessor.cpp
    SPDAccessor/SPDDetector.cpp
    SPDAccessor/SPDWrapper.cpp
    SettingsManager.cpp
    i2c_smbus/i2c_smbus.cpp
    i2c_tools/i2c_tools.cpp
    interop/DeviceGuard.cpp
    interop/DeviceGuardLock.cpp
    interop/DeviceGuardManager.cpp
    net_port/net_port.cpp
    serial_port/serial_port.cpp
    MathUtils.cpp
    StringUtils.cpp
    AutoStart/AutoStart.cpp
    KeyboardLayoutManager/KeyboardLayoutManager.cpp
    RGBController/RGBController.cpp
    RGBController/RGBController_Dummy.cpp
    RGBController/RGBControllerKeyNames.cpp
    RGBController/RGBController_Network.cpp
    RGBController/RGBController_Virtual.cpp
    dependencies/hueplusplus-1.2.0/src/LinHttpHandler.cpp
    serial_port/find_usb_serial_port_macos.cpp
    AutoStart/AutoStart-MacOS.cpp
    qt/macutils.mm
    qt/hsv.cpp
    SuspendResume/SuspendResume_MacOS.cpp
    startup/main_FreeBSD_Linux_MacOS.cpp
    scsiapi/scsiapi_macos.c
    super_io/super_io.cpp
)

list(TRANSFORM OPENRGB_SOURCES PREPEND "${SRC}/")
list(TRANSFORM CONTROLLER_CPP PREPEND "${SRC}/")

add_executable(OpenRGBQtFree ${OPENRGB_SOURCES} ${CONTROLLER_CPP})

target_include_directories(OpenRGBQtFree PRIVATE
    ${SRC}
    ${CONTROLLER_INCLUDE_DIRS}
    ${SRC}/dependencies/ColorWheel
    ${SRC}/dependencies/CRCpp
    ${SRC}/dependencies/hueplusplus-1.2.0/include
    ${SRC}/dependencies/hueplusplus-1.2.0/include/hueplusplus
    ${SRC}/dependencies/httplib
    ${SRC}/dependencies/json
    ${SRC}/dependencies/mdns
    ${SRC}/dmiinfo
    ${SRC}/hidapi_wrapper
    ${SRC}/i2c_smbus
    ${SRC}/i2c_tools
    ${SRC}/interop
    ${SRC}/net_port
    ${SRC}/pci_ids
    ${SRC}/scsiapi
    ${SRC}/serial_port
    ${SRC}/super_io
    ${SRC}/AutoStart
    ${SRC}/KeyboardLayoutManager
    ${SRC}/RGBController
    ${SRC}/qt
    ${SRC}/SPDAccessor
    ${SRC}/SuspendResume
    ${SRC}/startup
    ${SRC}/dependencies/stb
    ${SRC}/dependencies/libe131/src
    ${DEP_PREFIX}/include
    ${DEP_PREFIX}/include/hidapi
    ${DEP_PREFIX}/include/libusb-1.0
)

target_compile_options(OpenRGBQtFree PRIVATE
    -Wno-narrowing
    -mmacosx-version-min=14.2
    -include ${CMAKE_CURRENT_SOURCE_DIR}/qtfree_defines.h
)

target_link_directories(OpenRGBQtFree PRIVATE ${DEP_PREFIX}/lib)
target_link_libraries(OpenRGBQtFree PRIVATE
    hidapi
    usb-1.0
    mbedtls
    mbedx509
    mbedcrypto
    "-framework IOKit"
    "-framework CoreFoundation"
    "-framework Cocoa"
    "-framework Foundation"
)

set_target_properties(OpenRGBQtFree PROPERTIES
    BUILD_RPATH "${DEP_PREFIX}/lib"
    INSTALL_RPATH "@executable_path/../Frameworks"
)

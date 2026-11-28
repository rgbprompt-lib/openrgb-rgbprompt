cmake_minimum_required(VERSION 3.20)

project(OpenRGBQtFreeWindows LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

get_filename_component(SRC "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
if(NOT DEP_PREFIX)
    set(DEP_PREFIX "${SRC}/dependencies")
endif()

# Same selection rule as the upstream qmake win32 build:
# common Controllers/**/*.cpp plus *_Windows* (including _Windows_Linux and
# _Windows_MacOS). Linux/FreeBSD/MacOS-only files are excluded.
file(GLOB_RECURSE ALL_CONTROLLER_CPP RELATIVE "${SRC}" "${SRC}/Controllers/*.cpp")
set(CONTROLLER_CPP "")
foreach(ctrl ${ALL_CONTROLLER_CPP})
    get_filename_component(ctrl_name "${ctrl}" NAME)
    if(ctrl_name MATCHES "_Windows|_Linux|_FreeBSD|_MacOS")
        if(NOT ctrl_name MATCHES "_Windows")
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
    dependencies/hueplusplus-1.2.0/src/WinHttpHandler.cpp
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
    qt/hsv.cpp
    startup/main_Windows.cpp
    serial_port/find_usb_serial_port_win.cpp
    AutoStart/AutoStart-Windows.cpp
    SuspendResume/SuspendResume_Windows.cpp
    scsiapi/scsiapi_windows.c
    super_io/super_io_pawnio.cpp
    i2c_smbus/Windows/i2c_smbus_amdadl.cpp
    i2c_smbus/Windows/i2c_smbus_nvapi.cpp
    i2c_smbus/Windows/i2c_smbus_pawnio.cpp
    wmi/wmi.cpp
    dependencies/NVFC/nvapi.cpp
)

list(TRANSFORM OPENRGB_SOURCES PREPEND "${SRC}/")
list(TRANSFORM CONTROLLER_CPP PREPEND "${SRC}/")

add_executable(OpenRGBQtFreeWin ${OPENRGB_SOURCES} ${CONTROLLER_CPP})
set_target_properties(OpenRGBQtFreeWin PROPERTIES OUTPUT_NAME "OpenRGB")

target_include_directories(OpenRGBQtFreeWin PRIVATE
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
    ${SRC}/dependencies/display-library/include
    ${SRC}/dependencies/hidapi-hotplug-win/include
    ${SRC}/dependencies/libusb-1.0.27/include
    ${SRC}/dependencies/mbedtls-3.2.1/include
    ${SRC}/dependencies/NVFC
    ${SRC}/dependencies/PawnIO
    ${SRC}/i2c_smbus/Windows
    ${SRC}/wmi
)

target_compile_definitions(OpenRGBQtFreeWin PRIVATE
    _MBCS
    WIN32
    _CRT_SECURE_NO_WARNINGS
    _WINSOCK_DEPRECATED_NO_WARNINGS
    WIN32_LEAN_AND_MEAN
    HID_HOTPLUG_ENABLED=1
)

if(MSVC)
    target_compile_options(OpenRGBQtFreeWin PRIVATE
        /utf-8 /EHsc /W3 /wd4996
        "/FI${SRC}/qtfree/qtfree_defines.h"
    )
endif()

target_link_libraries(OpenRGBQtFreeWin PRIVATE
    "${SRC}/dependencies/libusb-1.0.27/VS2019/MS64/dll/libusb-1.0.lib"
    "${SRC}/dependencies/hidapi-hotplug-win/x64/hidapi-hotplug.lib"
    "${SRC}/dependencies/mbedtls-3.2.1/lib/x64/mbedtls.lib"
    "${SRC}/dependencies/mbedtls-3.2.1/lib/x64/mbedx509.lib"
    "${SRC}/dependencies/mbedtls-3.2.1/lib/x64/mbedcrypto.lib"
    "${SRC}/dependencies/PawnIO/PawnIOLib.lib"
    ws2_32
    iphlpapi
    wbemuuid
    ole32
    oleaut32
    advapi32
    setupapi
    cfgmgr32
    powrprof
    user32
    shell32
    crypt32
)

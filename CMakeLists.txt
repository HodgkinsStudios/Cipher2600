cmake_minimum_required(VERSION 3.16)
project(Cipher2600 VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_BUILD_RPATH_USE_ORIGIN ON)
include(GNUInstallDirs)

option(CIPHER2600_BUILD_FRONTEND "Build desktop frontend (wxWidgets + SDL2)" ON)
option(CIPHER2600_BUILD_STATIC_CORE "Also build the static core library" ON)

set(CIPHER2600_CORE_SOURCES
    core/src/Hardware.cpp
    core/src/Cpu6507.cpp
    core/src/Tia.cpp
    core/src/CAPI.cpp)

add_library(Cipher2600_Core SHARED ${CIPHER2600_CORE_SOURCES})
target_include_directories(Cipher2600_Core PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/core/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_compile_definitions(Cipher2600_Core PRIVATE CIPHER2600_CORE_EXPORTS=1)
set_target_properties(Cipher2600_Core PROPERTIES VERSION 0.1.0 SOVERSION 2
  OUTPUT_NAME Cipher2600_Core)
if(MSVC)
  target_compile_options(Cipher2600_Core PRIVATE /W4)
else()
  target_compile_options(Cipher2600_Core PRIVATE -Wall -Wextra -Wpedantic)
endif()
if(CIPHER2600_BUILD_STATIC_CORE)
  add_library(Cipher2600_CoreStatic STATIC ${CIPHER2600_CORE_SOURCES})
  target_include_directories(Cipher2600_CoreStatic PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/core/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
  target_compile_definitions(Cipher2600_CoreStatic PUBLIC CIPHER2600_CORE_STATIC=1)
  set_target_properties(Cipher2600_CoreStatic PROPERTIES OUTPUT_NAME Cipher2600_Core)
endif()

if(CIPHER2600_BUILD_FRONTEND)
  find_package(wxWidgets 3.0 REQUIRED COMPONENTS core base)
  include(${wxWidgets_USE_FILE})
  find_package(SDL2 REQUIRED)
  add_executable(Cipher2600
    frontend/src/Main.cpp
    frontend/src/MainFrame.cpp
    frontend/src/ControllerDialog.cpp
    frontend/src/ControllerConfig.cpp
    frontend/src/InputManager.cpp
    frontend/src/RomLoader.cpp)
  target_include_directories(Cipher2600 PRIVATE frontend/include)
  target_link_libraries(Cipher2600 PRIVATE Cipher2600_Core ${wxWidgets_LIBRARIES})
  if(TARGET SDL2::SDL2)
    target_link_libraries(Cipher2600 PRIVATE SDL2::SDL2)
  else()
    target_include_directories(Cipher2600 PRIVATE ${SDL2_INCLUDE_DIRS})
    target_link_libraries(Cipher2600 PRIVATE ${SDL2_LIBRARIES})
  endif()
  find_package(LibArchive QUIET)
  if(LibArchive_FOUND)
    target_link_libraries(Cipher2600 PRIVATE LibArchive::LibArchive)
    target_compile_definitions(Cipher2600 PRIVATE CIPHER2600_HAS_LIBARCHIVE=1)
  endif()
  if(WIN32)
    set_target_properties(Cipher2600 PROPERTIES WIN32_EXECUTABLE ON)
  elseif(APPLE)
    set_target_properties(Cipher2600 PROPERTIES INSTALL_RPATH "@loader_path/../${CMAKE_INSTALL_LIBDIR}")
  else()
    set_target_properties(Cipher2600 PROPERTIES INSTALL_RPATH "$ORIGIN/../${CMAKE_INSTALL_LIBDIR}")
  endif()
  install(TARGETS Cipher2600 RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
  # Optional desktop integration assets for Linux installation; no extra binaries.
  if(UNIX AND NOT APPLE)
    install(FILES packaging/linux/Cipher2600.desktop
      DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
    foreach(_icon_size IN ITEMS 128 256 512)
      install(FILES assets/icons/Cipher2600_${_icon_size}.png
        DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/${_icon_size}x${_icon_size}/apps
        RENAME Cipher2600.png)
    endforeach()
  endif()
endif()

install(TARGETS Cipher2600_Core
  EXPORT Cipher2600CoreTargets
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
if(CIPHER2600_BUILD_STATIC_CORE)
  install(TARGETS Cipher2600_CoreStatic EXPORT Cipher2600CoreTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
endif()
install(DIRECTORY core/include/Cipher2600 DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT Cipher2600CoreTargets NAMESPACE Cipher2600::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Cipher2600)

# Original frontend restoration CP04: regression tests for hardware joystick wiring
# and controller compatibility, independent of wxWidgets/SDL2 dev packages.
include(CTest)
if(BUILD_TESTING)
  add_executable(Cipher2600_RiotJoystickWiring ci/riot_joystick_wiring.cpp)
  target_link_libraries(Cipher2600_RiotJoystickWiring PRIVATE Cipher2600_Core)
  add_test(NAME riot_swcha_direction_wiring_both_ports COMMAND Cipher2600_RiotJoystickWiring)

  add_executable(Cipher2600_InputDeviceMock ci/input_device_mock.cpp frontend/src/InputManager.cpp)
  target_include_directories(Cipher2600_InputDeviceMock PRIVATE ci/mock frontend/include core/include)
  add_test(NAME controller_hotplug_xbox_raw_joystick COMMAND Cipher2600_InputDeviceMock)

  add_executable(Cipher2600_InputRules ci/input_rules.cpp)
  target_include_directories(Cipher2600_InputRules PRIVATE frontend/include)
  add_test(NAME input_rules_keyboard_gamepad_axes COMMAND Cipher2600_InputRules)
endif()

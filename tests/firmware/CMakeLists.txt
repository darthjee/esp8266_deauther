cmake_minimum_required(VERSION 3.20)
project(firmware_tests LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(FIRMWARE_TESTS_COVERAGE "Build the firmware tests with coverage instrumentation" OFF)
option(FIRMWARE_TESTS_SANITIZE "Build the firmware tests with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

include(FetchContent)

set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/releases/download/v1.18.0/googletest-1.18.0.tar.gz
  URL_HASH SHA256=6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5
)

FetchContent_Declare(
  arduino_core
  URL https://github.com/spacehuhntech/arduino/releases/download/deauther-esp8266-2.7.5/deauther-esp8266-arduino-core-2.7.5.zip
  URL_HASH SHA256=53a2117409e3948df4104e654cd5231ec156ecf6be2e37e1ec4c61f4a19814cd
)

FetchContent_MakeAvailable(googletest arduino_core)

set(ESP8266_DEAUTHER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../esp8266_deauther")

set(CORE "${arduino_core_SOURCE_DIR}/cores/esp8266")
set(HOST "${arduino_core_SOURCE_DIR}/tests/host")
set(SUPPORT "${CMAKE_CURRENT_SOURCE_DIR}/support")
set(LITTLEFS_SRC "${arduino_core_SOURCE_DIR}/libraries/LittleFS/src")

add_library(arduino_host STATIC
  "${CORE}/Stream.cpp"
  "${CORE}/WString.cpp"
  "${CORE}/Print.cpp"
  "${CORE}/FS.cpp"
  "${CORE}/core_esp8266_noniso.cpp"
  "${CORE}/spiffs_api.cpp"
  "${CORE}/spiffs/spiffs_cache.cpp"
  "${CORE}/spiffs/spiffs_check.cpp"
  "${CORE}/spiffs/spiffs_gc.cpp"
  "${CORE}/spiffs/spiffs_hydrogen.cpp"
  "${CORE}/spiffs/spiffs_nucleus.cpp"
  "${CORE}/HardwareSerial.cpp"
  "${LITTLEFS_SRC}/LittleFS.cpp"
  "${LITTLEFS_SRC}/lfs.c"
  "${LITTLEFS_SRC}/lfs_util.c"
  "${HOST}/common/Arduino.cpp"
  "${HOST}/common/WMath.cpp"
  "${HOST}/common/noniso.c"
  "${HOST}/common/flash_hal_mock.cpp"
  "${HOST}/common/littlefs_mock.cpp"
  "${HOST}/common/MockUART.cpp"
  "${SUPPORT}/support.cpp"
  "${SUPPORT}/EEPROM.cpp"
  "${SUPPORT}/pins.cpp"
)

target_include_directories(arduino_host PUBLIC
  "${SUPPORT}"
  "${HOST}"
  "${HOST}/common"
  "${CORE}"
  "${LITTLEFS_SRC}"
  "${arduino_core_SOURCE_DIR}/tools/sdk/include"
)

target_compile_options(arduino_host PUBLIC
  -funsigned-char
  "-include${SUPPORT}/prelude.h"
)
target_compile_options(arduino_host PRIVATE -w)

target_compile_definitions(arduino_host PUBLIC
  HOST_MOCK=1
  LWIP_IPV6=0
)

if(FIRMWARE_TESTS_COVERAGE)
  target_compile_options(arduino_host PUBLIC --coverage)
  target_link_options(arduino_host PUBLIC --coverage)
endif()

if(FIRMWARE_TESTS_SANITIZE)
  target_compile_options(arduino_host PUBLIC -fsanitize=address,undefined)
  target_link_options(arduino_host PUBLIC -fsanitize=address,undefined)
endif()

add_library(firmware STATIC
  "${ESP8266_DEAUTHER_DIR}/Clock.cpp"
  "${ESP8266_DEAUTHER_DIR}/Accesspoints.cpp"
  "${ESP8266_DEAUTHER_DIR}/Names.cpp"
  "${ESP8266_DEAUTHER_DIR}/SSIDs.cpp"
  "${ESP8266_DEAUTHER_DIR}/settings.cpp"
  "${ESP8266_DEAUTHER_DIR}/Stations.cpp"
  "${SUPPORT}/target_lists.cpp"
)

target_link_libraries(firmware PUBLIC arduino_host)
target_compile_options(firmware PUBLIC "SHELL:-idirafter ${ESP8266_DEAUTHER_DIR}")

enable_testing()
include(GoogleTest)

add_executable(firmware_tests
  support_test.cpp
  simple_list_test.cpp
  clock_test.cpp
  functions_test.cpp
  names_test.cpp
  ssids_test.cpp
  stations_test.cpp
  settings_test.cpp
  eeprom_helper_test.cpp
)

target_link_libraries(firmware_tests PRIVATE firmware GTest::gtest_main)

gtest_discover_tests(firmware_tests)

# Attack, Scan and wifi are kept out of the `firmware` library, because the LED
# executables define parts of Attack and Scan themselves (scan_attack.cpp).
add_executable(radio_tests
  "${ESP8266_DEAUTHER_DIR}/Attack.cpp"
  "${ESP8266_DEAUTHER_DIR}/Scan.cpp"
  "${ESP8266_DEAUTHER_DIR}/wifi.cpp"
  "${SUPPORT}/functions_support.cpp"
  "${SUPPORT}/radio_globals.cpp"
  "${SUPPORT}/fake_cli.cpp"
  attack_test.cpp
  scan_test.cpp
  wifi_test.cpp
)
target_compile_definitions(radio_tests PRIVATE NODEMCU)
# CLI.h includes DisplayUI.h, which includes Wire.h.
target_include_directories(radio_tests PRIVATE "${arduino_core_SOURCE_DIR}/libraries/Wire")
target_link_libraries(radio_tests PRIVATE firmware GTest::gtest_main)
gtest_discover_tests(radio_tests)

# The real CLI.cpp, with the real modules it drives, on the radio stand-ins.
add_executable(cli_tests
  "${ESP8266_DEAUTHER_DIR}/CLI.cpp"
  "${ESP8266_DEAUTHER_DIR}/Attack.cpp"
  "${ESP8266_DEAUTHER_DIR}/Scan.cpp"
  "${ESP8266_DEAUTHER_DIR}/wifi.cpp"
  "${ESP8266_DEAUTHER_DIR}/led.cpp"
  "${SUPPORT}/functions_support.cpp"
  "${SUPPORT}/radio_globals.cpp"
  "${SUPPORT}/cli_fakes.cpp"
  "${SUPPORT}/oled_fakes.cpp"
  "${SUPPORT}/wire_fakes.cpp"
  cli_input_test.cpp
  cli_attack_test.cpp
  cli_lists_test.cpp
  cli_settings_test.cpp
  cli_system_test.cpp
)
target_compile_definitions(cli_tests PRIVATE NODEMCU)
target_include_directories(cli_tests PRIVATE "${arduino_core_SOURCE_DIR}/libraries/Wire")
# Comes after prelude.h, so Arduino.h is already declared.
set_source_files_properties("${ESP8266_DEAUTHER_DIR}/CLI.cpp" PROPERTIES
  COMPILE_OPTIONS "-include${SUPPORT}/cli_host.h"
)
target_link_libraries(cli_tests PRIVATE firmware GTest::gtest_main)
gtest_discover_tests(cli_tests)

# led.cpp selects its driver at compile time, so it is built into one test
# executable per variant, with the variant's defines. FAKE is a fake of an LED
# library, from support/led/, force-included in place of the vendored one.
function(add_led_test name source)
  cmake_parse_arguments(LED "" "FAKE" "DEFINES" ${ARGN})

  set(target led_${name}_test)

  add_executable(${target}
    ${source}
    "${ESP8266_DEAUTHER_DIR}/led.cpp"
    "${SUPPORT}/functions_support.cpp"
    "${SUPPORT}/scan_attack.cpp"
  )
  target_compile_definitions(${target} PRIVATE ${LED_DEFINES})

  if(LED_FAKE)
    target_compile_options(${target} PRIVATE "-include${SUPPORT}/led/${LED_FAKE}")
  endif()

  target_link_libraries(${target} PRIVATE firmware GTest::gtest_main)
  gtest_discover_tests(${target} TEST_PREFIX "${name}.")
endfunction()

set(ANALOG_PINS LED_RGB LED_PIN_R=12 LED_PIN_G=13 LED_PIN_B=14)

add_led_test(none led_none_test.cpp DEFINES NODEMCU)
add_led_test(digital led_digital_test.cpp DEFINES DSTIKE_DEAUTHER_OLED)
add_led_test(digital_anode led_digital_test.cpp DEFINES DSTIKE_DEAUTHER_OLED LED_ANODE=true)
add_led_test(rgb led_rgb_test.cpp DEFINES ${ANALOG_PINS} LED_ANODE=false)
add_led_test(rgb_anode led_rgb_test.cpp DEFINES ${ANALOG_PINS} LED_ANODE=true)
add_led_test(neopixel led_neopixel_test.cpp DEFINES DSTIKE_D_DUINO_B_V5_LED_RING FAKE neopixel.h)
add_led_test(dotstar led_dotstar_test.cpp DEFINES MALTRONICS FAKE dotstar.h)
add_led_test(my92xx led_my92_test.cpp DEFINES LYASI_7W_E27_LAMP FAKE my92xx.h)

# DisplayUI.cpp is compiled once per variant of the options that change it, with
# the real modules its menus drive and the real button library. Neither board
# has a button B (A_config.h gives it 255, which is never read), so one is
# added on pin 3, which neither board uses.
set(BUTTON_DIR "${ESP8266_DEAUTHER_DIR}/src/SimpleButton")
# Button.cpp labels its cases `e->MODE::PUSHED`, which the board's GCC accepts
# and Clang does not. A copy with `Event::PUSHED`, the same constants, is built
# instead of the vendored file.
set(BUTTON_SOURCE "${BUTTON_DIR}/Buttons/Button.cpp")
set(BUTTON_COPY "${CMAKE_CURRENT_BINARY_DIR}/Button.cpp")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${BUTTON_SOURCE}")
file(READ "${BUTTON_SOURCE}" button_code)
string(REPLACE "case e->MODE::" "case Event::" button_code "${button_code}")
string(REPLACE "\"../SimpleButton.h\"" "\"src/SimpleButton/SimpleButton.h\"" button_code "${button_code}")
file(CONFIGURE OUTPUT "${BUTTON_COPY}" CONTENT "${button_code}" @ONLY)
# Comes after prelude.h, so Arduino.h is already declared.
set_source_files_properties("${BUTTON_COPY}" PROPERTIES
  COMPILE_OPTIONS "-include${SUPPORT}/button_host.h"
)

function(add_display_test name)
  cmake_parse_arguments(DISPLAY "" "" "DEFINES" ${ARGN})

  set(target ${name}_test)

  add_executable(${target}
    "${ESP8266_DEAUTHER_DIR}/DisplayUI.cpp"
    "${ESP8266_DEAUTHER_DIR}/Attack.cpp"
    "${ESP8266_DEAUTHER_DIR}/Scan.cpp"
    "${ESP8266_DEAUTHER_DIR}/wifi.cpp"
    "${BUTTON_COPY}"
    "${BUTTON_DIR}/Buttons/ButtonPullup.cpp"
    "${BUTTON_DIR}/Events/ClickEvent.cpp"
    "${BUTTON_DIR}/Events/DoubleclickEvent.cpp"
    "${BUTTON_DIR}/Events/Event.cpp"
    "${BUTTON_DIR}/Events/HoldEvent.cpp"
    "${BUTTON_DIR}/Events/PushEvent.cpp"
    "${BUTTON_DIR}/Events/ReleaseEvent.cpp"
    "${SUPPORT}/functions_support.cpp"
    "${SUPPORT}/radio_globals.cpp"
    "${SUPPORT}/fake_cli.cpp"
    "${SUPPORT}/display_fakes.cpp"
    "${SUPPORT}/rtc_fakes.cpp"
    "${SUPPORT}/wire_fakes.cpp"
    display_menu_test.cpp
    display_button_test.cpp
    display_screen_test.cpp
    display_power_clock_test.cpp
  )
  target_compile_definitions(${target} PRIVATE BUTTON_B=3 ${DISPLAY_DEFINES})
  target_include_directories(${target} PRIVATE "${arduino_core_SOURCE_DIR}/libraries/Wire")
  target_link_libraries(${target} PRIVATE firmware GTest::gtest_main)
  gtest_discover_tests(${target} TEST_PREFIX "${name}.")
endfunction()

add_display_test(display DEFINES DSTIKE_DEAUTHER_OLED)
add_display_test(display_watch DEFINES DSTIKE_DEAUTHER_WATCH_V2)

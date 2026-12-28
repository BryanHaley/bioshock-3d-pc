# Teaches CMake to use armcpp from the ARM Developer Suite 1.2.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(ADS_ROOT "$ENV{ADS_ROOT}" CACHE PATH "Where the ARM Developer Suite 1.2 is installed")
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES ADS_ROOT)

set(CMAKE_CXX_COMPILER "${ADS_ROOT}/Bin/armcpp.exe")
set(CMAKE_CXX_COMPILER_FORCED TRUE)
set(CMAKE_CXX_OUTPUT_EXTENSION .o)

# armcpp finds its own parts through these.
file(TO_NATIVE_PATH "${ADS_ROOT}" ads)
set(ADS_ENVIRONMENT "ARMHOME=${ads}" "ARMCONF=${ads}\\Bin" "ARMDLL=${ads}\\Bin" "ARMINC=${ads}\\Include" "ARMLIB=${ads}\\Lib")
list(JOIN ADS_ENVIRONMENT "\" \"" ads_run)
set(ads_run "\"${CMAKE_COMMAND}\" -E env \"${ads_run}\"")
set(CMAKE_CXX_COMPILE_OBJECT "${ads_run} <CMAKE_CXX_COMPILER> -c <DEFINES> <INCLUDES> <FLAGS> -o <OBJECT> <SOURCE>")

# Teaches CMake to use armcc from the ARM Developer Suite 1.2.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(ADS_ROOT "$ENV{ADS_ROOT}" CACHE PATH "Where the ARM Developer Suite 1.2 is installed")
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES ADS_ROOT)

set(CMAKE_C_COMPILER "${ADS_ROOT}/Bin/armcc.exe")
set(CMAKE_C_COMPILER_FORCED TRUE)
set(CMAKE_C_OUTPUT_EXTENSION .o)

# armcc finds its own parts through these.
file(TO_NATIVE_PATH "${ADS_ROOT}" ads)
set(ADS_ENVIRONMENT "ARMHOME=${ads}" "ARMCONF=${ads}\\Bin" "ARMDLL=${ads}\\Bin" "ARMINC=${ads}\\Include" "ARMLIB=${ads}\\Lib")
list(JOIN ADS_ENVIRONMENT "\" \"" ads_run)
set(ads_run "\"${CMAKE_COMMAND}\" -E env \"${ads_run}\"")
set(CMAKE_C_COMPILE_OBJECT "${ads_run} <CMAKE_C_COMPILER> -c <DEFINES> <INCLUDES> <FLAGS> -o <OBJECT> <SOURCE>")

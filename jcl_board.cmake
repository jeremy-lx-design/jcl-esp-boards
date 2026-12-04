# Board selection for an ESP-IDF project. In the project's CMakeLists.txt,
# after include(project.cmake) and before project():
#
#   include(path/to/jcl-esp-boards/jcl_board.cmake)
#
# then build with  idf.py -D JCL_BOARD=ws-amoled-191 build  (default: devkit).
# Every component gets JCL_BOARD_ID="<board>" and JCL_BOARD_<BOARD>=1;
# jcl_board.h includes include/boards/<board>.h. boards/<board>.defaults (flash
# size, PSRAM...) is added to SDKCONFIG_DEFAULTS, and boards other than devkit
# get their own sdkconfig.<board> unless SDKCONFIG is given.
set(JCL_BOARD devkit CACHE STRING "Board: a header in jcl-esp-boards/include/boards")
set(_jcl_boards_dir ${CMAKE_CURRENT_LIST_DIR})
if(NOT EXISTS ${_jcl_boards_dir}/include/boards/${JCL_BOARD}.h)
    message(FATAL_ERROR "jcl-esp-boards: no board '${JCL_BOARD}' (include/boards/${JCL_BOARD}.h)")
endif()
string(MAKE_C_IDENTIFIER ${JCL_BOARD} _jcl_board_macro)
string(TOUPPER ${_jcl_board_macro} _jcl_board_macro)
idf_build_set_property(COMPILE_DEFINITIONS "JCL_BOARD_ID=\"${JCL_BOARD}\"" APPEND)
idf_build_set_property(COMPILE_DEFINITIONS "JCL_BOARD_${_jcl_board_macro}=1" APPEND)

if(NOT SDKCONFIG_DEFAULTS)
    set(SDKCONFIG_DEFAULTS sdkconfig.defaults)
endif()
if(EXISTS ${_jcl_boards_dir}/boards/${JCL_BOARD}.defaults)
    list(APPEND SDKCONFIG_DEFAULTS ${_jcl_boards_dir}/boards/${JCL_BOARD}.defaults)
    list(REMOVE_DUPLICATES SDKCONFIG_DEFAULTS)
endif()
if(NOT SDKCONFIG AND NOT JCL_BOARD STREQUAL "devkit")
    set(SDKCONFIG ${CMAKE_SOURCE_DIR}/sdkconfig.${JCL_BOARD})
    # project.cmake already resolved the sdkconfig path when it was included
    # (into its own `sdkconfig` variable, used by project()): update that too.
    get_filename_component(sdkconfig "${SDKCONFIG}" ABSOLUTE)
endif()
message(STATUS "jcl-esp-boards: board ${JCL_BOARD}")

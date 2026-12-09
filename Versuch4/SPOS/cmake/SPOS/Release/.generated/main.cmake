include("${CMAKE_CURRENT_LIST_DIR}/rule.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/file.cmake")

set(SPOS_Release_library_list )

set(OUTPUT_SUFFIX elf)
# Handle files with suffix s, for group Release-avr-gcc
if(SPOS_Release_Release_avr_gcc_FILE_TYPE_assemble)
add_library(SPOS_Release_Release_avr_gcc_assemble OBJECT ${SPOS_Release_Release_avr_gcc_FILE_TYPE_assemble})
    SPOS_Release_Release_avr_gcc_assemble_rule(SPOS_Release_Release_avr_gcc_assemble)
    list(APPEND SPOS_Release_library_list "$<TARGET_OBJECTS:SPOS_Release_Release_avr_gcc_assemble>")

endif()

# Handle files with suffix S, for group Release-avr-gcc
if(SPOS_Release_Release_avr_gcc_FILE_TYPE_assembleWithPreprocess)
add_library(SPOS_Release_Release_avr_gcc_assembleWithPreprocess OBJECT ${SPOS_Release_Release_avr_gcc_FILE_TYPE_assembleWithPreprocess})
    SPOS_Release_Release_avr_gcc_assembleWithPreprocess_rule(SPOS_Release_Release_avr_gcc_assembleWithPreprocess)
    list(APPEND SPOS_Release_library_list "$<TARGET_OBJECTS:SPOS_Release_Release_avr_gcc_assembleWithPreprocess>")

endif()

# Handle files with suffix [cC], for group Release-avr-gcc
if(SPOS_Release_Release_avr_gcc_FILE_TYPE_compile)
add_library(SPOS_Release_Release_avr_gcc_compile OBJECT ${SPOS_Release_Release_avr_gcc_FILE_TYPE_compile})
    SPOS_Release_Release_avr_gcc_compile_rule(SPOS_Release_Release_avr_gcc_compile)
    list(APPEND SPOS_Release_library_list "$<TARGET_OBJECTS:SPOS_Release_Release_avr_gcc_compile>")

endif()

# Handle files with suffix cpp, for group Release-avr-gcc
if(SPOS_Release_Release_avr_gcc_FILE_TYPE_compile_cpp)
add_library(SPOS_Release_Release_avr_gcc_compile_cpp OBJECT ${SPOS_Release_Release_avr_gcc_FILE_TYPE_compile_cpp})
    SPOS_Release_Release_avr_gcc_compile_cpp_rule(SPOS_Release_Release_avr_gcc_compile_cpp)
    list(APPEND SPOS_Release_library_list "$<TARGET_OBJECTS:SPOS_Release_Release_avr_gcc_compile_cpp>")

endif()

# Handle files with suffix elf, for group Release-avr-gcc
if(SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_ihex)
add_library(SPOS_Release_Release_avr_gcc_objcopy_ihex OBJECT ${SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_ihex})
    SPOS_Release_Release_avr_gcc_objcopy_ihex_rule(SPOS_Release_Release_avr_gcc_objcopy_ihex)
    list(APPEND SPOS_Release_library_list "$<TARGET_OBJECTS:SPOS_Release_Release_avr_gcc_objcopy_ihex>")

endif()

# Handle files with suffix elf, for group Release-avr-gcc
if(SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_eep)
add_library(SPOS_Release_Release_avr_gcc_objcopy_eep OBJECT ${SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_eep})
    SPOS_Release_Release_avr_gcc_objcopy_eep_rule(SPOS_Release_Release_avr_gcc_objcopy_eep)
    list(APPEND SPOS_Release_library_list "$<TARGET_OBJECTS:SPOS_Release_Release_avr_gcc_objcopy_eep>")

endif()

# Handle files with suffix elf, for group Release-avr-gcc
if(SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_lss)
add_library(SPOS_Release_Release_avr_gcc_objcopy_lss OBJECT ${SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_lss})
    SPOS_Release_Release_avr_gcc_objcopy_lss_rule(SPOS_Release_Release_avr_gcc_objcopy_lss)
    list(APPEND SPOS_Release_library_list "$<TARGET_OBJECTS:SPOS_Release_Release_avr_gcc_objcopy_lss>")

endif()

# Handle files with suffix elf, for group Release-avr-gcc
if(SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_srec)
add_library(SPOS_Release_Release_avr_gcc_objcopy_srec OBJECT ${SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_srec})
    SPOS_Release_Release_avr_gcc_objcopy_srec_rule(SPOS_Release_Release_avr_gcc_objcopy_srec)
    list(APPEND SPOS_Release_library_list "$<TARGET_OBJECTS:SPOS_Release_Release_avr_gcc_objcopy_srec>")

endif()

# Handle files with suffix elf, for group Release-avr-gcc
if(SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_sig)
add_library(SPOS_Release_Release_avr_gcc_objcopy_sig OBJECT ${SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_sig})
    SPOS_Release_Release_avr_gcc_objcopy_sig_rule(SPOS_Release_Release_avr_gcc_objcopy_sig)
    list(APPEND SPOS_Release_library_list "$<TARGET_OBJECTS:SPOS_Release_Release_avr_gcc_objcopy_sig>")

endif()

# Handle files with suffix elf, for group Release-avr-gcc
if(SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_memusage)
add_library(SPOS_Release_Release_avr_gcc_objcopy_memusage OBJECT ${SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_memusage})
    SPOS_Release_Release_avr_gcc_objcopy_memusage_rule(SPOS_Release_Release_avr_gcc_objcopy_memusage)
    list(APPEND SPOS_Release_library_list "$<TARGET_OBJECTS:SPOS_Release_Release_avr_gcc_objcopy_memusage>")

endif()


# Main target for this project
add_executable(SPOS_Release_image_KoUqyjc5 ${SPOS_Release_library_list})

set_target_properties(SPOS_Release_image_KoUqyjc5 PROPERTIES
    OUTPUT_NAME "Release"
    SUFFIX ".elf"
    ADDITIONAL_CLEAN_FILES "${output_extensions}"
    RUNTIME_OUTPUT_DIRECTORY "${SPOS_Release_output_dir}")
target_link_libraries(SPOS_Release_image_KoUqyjc5 PRIVATE ${SPOS_Release_Release_avr_gcc_FILE_TYPE_link})
# Add the link options from the rule file.
SPOS_Release_link_rule( SPOS_Release_image_KoUqyjc5)


#Add objcopy steps
SPOS_Release_objcopy_ihex_rule(SPOS_Release_image_KoUqyjc5)
SPOS_Release_objcopy_eep_rule(SPOS_Release_image_KoUqyjc5)
SPOS_Release_objcopy_lss_rule(SPOS_Release_image_KoUqyjc5)
SPOS_Release_objcopy_srec_rule(SPOS_Release_image_KoUqyjc5)
SPOS_Release_objcopy_sig_rule(SPOS_Release_image_KoUqyjc5)
SPOS_Release_objcopy_memusage_rule(SPOS_Release_image_KoUqyjc5)


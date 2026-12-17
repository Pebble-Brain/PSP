# The following variables contains the files used by the different stages of the build process.
set(SPOS_Release_Release_avr_gcc_FILE_TYPE_assemble)
set_source_files_properties(${SPOS_Release_Release_avr_gcc_FILE_TYPE_assemble} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${SPOS_Release_Release_avr_gcc_FILE_TYPE_assemble})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(SPOS_Release_Release_avr_gcc_FILE_TYPE_assembleWithPreprocess)
set_source_files_properties(${SPOS_Release_Release_avr_gcc_FILE_TYPE_assembleWithPreprocess} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${SPOS_Release_Release_avr_gcc_FILE_TYPE_assembleWithPreprocess})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(SPOS_Release_Release_avr_gcc_FILE_TYPE_compile
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/lcd.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/main.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/os_core.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/os_input.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/os_mem_drivers.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/os_memheap_drivers.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/os_memory.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/os_memory_strategies.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/os_process.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/os_scheduler.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/os_scheduling_strategies.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/os_spi.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/os_taskman.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/os_user_privileges.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/progs.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SPOS/util.c")
set_source_files_properties(${SPOS_Release_Release_avr_gcc_FILE_TYPE_compile} PROPERTIES LANGUAGE C)
set(SPOS_Release_Release_avr_gcc_FILE_TYPE_compile_cpp)
set_source_files_properties(${SPOS_Release_Release_avr_gcc_FILE_TYPE_compile_cpp} PROPERTIES LANGUAGE CXX)
set(SPOS_Release_Release_avr_gcc_FILE_TYPE_link)
set(SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_ihex)
set(SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_eep)
set(SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_lss)
set(SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_srec)
set(SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_sig)
set(SPOS_Release_Release_avr_gcc_FILE_TYPE_objcopy_memusage)
set(SPOS_Release_image_name "Release.elf")
set(SPOS_Release_image_base_name "Release")

# The output directory of the final image.
set(SPOS_Release_output_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../out/SPOS")

# The full path to the final image.
set(SPOS_Release_full_path_to_image ${SPOS_Release_output_dir}/${SPOS_Release_image_name})

# Potential output file extensions
set(output_extensions
    .hex
    .lss
    .eep
    .srec
    .usersignatures)
list(TRANSFORM output_extensions PREPEND "${SPOS_Release_output_dir}/${SPOS_Release_image_base_name}")

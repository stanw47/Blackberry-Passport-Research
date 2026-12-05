idf_component_register(SRCS "main.c" "emmc.c"
                       INCLUDE_DIRS ".")
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-unused-parameter)

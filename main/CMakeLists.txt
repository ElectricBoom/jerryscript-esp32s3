idf_component_register(
    SRCS 
        "main.c"

    INCLUDE_DIRS 
        "."
        "../ThirdParty/jerryscript/jerry-core"
        "../ThirdParty/jerryscript/jerry-ext"
)

add_prebuilt_library(jerrycore "../ThirdParty/jerryscript/lib/libjerry-core.a" PRIV_REQUIRES esp_rom)
add_prebuilt_library(jerryext  "../ThirdParty/jerryscript/lib/libjerry-ext.a" PRIV_REQUIRES esp_rom)
add_prebuilt_library(jerryport "../ThirdParty/jerryscript/lib/libjerry-port.a" PRIV_REQUIRES esp_rom)


target_link_libraries(${COMPONENT_LIB} PRIVATE jerrycore)
target_link_libraries(${COMPONENT_LIB} PRIVATE jerryext)
target_link_libraries(${COMPONENT_LIB} PRIVATE jerryport)
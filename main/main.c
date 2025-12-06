#include <stdio.h>
#include <string.h>
#include "esp_err.h"
#include "jerryscript.h"
#include "esp_log.h"

int32_t jerry_port_local_tza(double unix_ms){
    (void)unix_ms;
    return 0;
}
/* jerryscript lib need this function */
double jerry_port_current_time(void){
    return 0;
}

static jerry_value_t 
javascript_print(const jerry_call_info_t *call_info,
                 const jerry_value_t      args[],
                 const jerry_length_t     argc
) {
    (void)call_info;

    if (argc > 0) {
        for (jerry_length_t i = 0; i < argc; i++) {
            if (jerry_value_is_string(args[i])) {
                jerry_value_t str = jerry_value_to_string(args[i]);
                jerry_size_t size = jerry_string_size(str, JERRY_ENCODING_CESU8);

                char *strbuf = malloc(size + 1);
                size = jerry_string_to_buffer(str, JERRY_ENCODING_CESU8, (jerry_char_t *)strbuf, size);
                jerry_value_free(str);                
                strbuf[size] = '\0';
                ESP_LOGI("[JS]", "%s", strbuf);
                free(strbuf);
            } else {
                ESP_ERROR_CHECK(false);
            }
        }
    }

    return jerry_undefined();
}

void jerryscript_test() {
    jerry_init(JERRY_INIT_EMPTY);

    /* Get the "global" object */
    jerry_value_t global = jerry_current_realm();
    /* Create a JS string */
    jerry_value_t property_name = jerry_string_sz("print");
    /* Create a function from a native C method (this function will be called from JS) */
    jerry_value_t property_value_func = jerry_function_external(javascript_print);
    /* Add the property with the function value to the "global" object */
    jerry_value_t set_result = jerry_object_set(global, property_name, property_value_func);

    /* Check if there was no error when adding the property (in this case it should never happen) */
    if (jerry_value_is_exception(set_result)) {
        ESP_ERROR_CHECK(false);
    }

    /* Release all jerry_value_t-s */
    jerry_value_free(set_result);
    jerry_value_free(property_value_func);
    jerry_value_free(property_name);
    jerry_value_free(global);

    char *code = "print('-- js engine has been started --');";
    jerry_value_t action = jerry_parse((const jerry_char_t *)code, strlen(code), NULL);
    
    if (!jerry_value_is_exception(action)) {
        jerry_value_t res = jerry_run(action);

        if (jerry_value_is_exception(res)) {
            ESP_ERROR_CHECK(false);
        }

        jerry_value_free(res);
    }

    jerry_value_free(action);
}

void app_main(void) {
    jerryscript_test();
}


idf_component_register(SRCS "main.c"
                    INCLUDE_DIRS "."
                    REQUIRES modules spiffs)

spiffs_create_partition_image(storage ../components/services/HTTP/pages FLASH_IN_PROJECT)
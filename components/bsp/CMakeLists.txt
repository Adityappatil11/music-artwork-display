idf_component_register(
                        SRCS 
                            "src/bsp.cpp" 
                        INCLUDE_DIRS 
                            "include"
                        REQUIRES
                            esp_driver_gpio
)
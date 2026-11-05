idf_component_register(SRCS "TestBilderrahmen.c" "lis3dh.c" "bq25601.c"
                    INCLUDE_DIRS "."
                    PRIV_REQUIRES esp_driver_i2c esp_driver_gpio)

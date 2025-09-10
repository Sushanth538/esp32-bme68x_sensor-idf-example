idf_component_register(
    SRCS "main.c" "bme680_i2c.c"
    INCLUDE_DIRS "."
    REQUIRES bme68x driver
)

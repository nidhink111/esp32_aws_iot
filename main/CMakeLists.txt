idf_component_register(SRCS main.c modbus_crc.c gpio_manager.c aws_iot.c wifi_manager.c sensor.c ota_manager.c
						INCLUDE_DIRS ".")
target_add_binary_data(${COMPONENT_TARGET} "certs/aws_root_ca_pem" TEXT )
target_add_binary_data(${COMPONENT_TARGET} "certs/certificate_pem_crt" TEXT )
target_add_binary_data(${COMPONENT_TARGET} "certs/private_pem_key" TEXT )
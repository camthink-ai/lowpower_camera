if(CONFIG_CT_PROV_BLE)
    set(CT_PROV_BLE_SRCS "src/ct_prov_gatt.c")
else()
    set(CT_PROV_BLE_SRCS "")
endif()

idf_component_register(SRCS ${CT_PROV_BLE_SRCS}
                       INCLUDE_DIRS "include"
                       REQUIRES ct_prov
                       PRIV_REQUIRES bt esp_timer)

#ifndef __CT_PROV_APP_H__
#define __CT_PROV_APP_H__

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Start the CT-Prov/1 provisioning dispatcher (config mode)
 *
 * Derives the device identity (model code, MAC suffix, device name) from
 * factory config, enables the softAP HTTP transport (POST /api/v1/ctprov),
 * and starts the doc 4 BLE GATT server when CONFIG_CT_PROV_BLE is enabled.
 * BLE startup failure is logged without disabling the HTTP dispatcher.
 */
esp_err_t ct_prov_app_start(void);

/**
 * @brief Stop the CT-Prov/1 provisioning dispatcher and BLE server
 */
void ct_prov_app_stop(void);

/**
 * @brief Dispatch one CT-Prov request envelope over the softAP HTTP
 *        binding (POST /api/v1/ctprov)
 *
 * body holds one complete request envelope JSON document. The response
 * envelope is written to resp and its length returned; 0 means the body
 * was not a usable request (the caller answers HTTP 400). Serialized
 * against the BLE request path because both share the dispatch scratch
 * buffer; session.close succeeds like any op and has no disconnect
 * side effect over HTTP.
 */
size_t ct_prov_app_handle_http(const char *body, size_t len, char *resp,
                               size_t cap);

#ifdef __cplusplus
}
#endif

#endif /* __CT_PROV_APP_H__ */

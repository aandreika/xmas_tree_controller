// src/main.c (updated)
// Xmas Tree Lights Controller - with fixes: speed only for standard modes,
// UI-friendly behavior, logo.svg served, initial state OFF, custom mode preserved.

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "freertos/semphr.h"

#include "esp_system.h"
#include "nvs_flash.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "esp_timer.h"

#include "esp_http_server.h"
#include "cJSON.h"
#include "driver/ledc.h"

#include "web_ui.h"    // contains INDEX_HTML and LOGO_SVG
#include "config.h"    // WIFI_SSID, WIFI_PASS, optional CUSTOM_WIFI_MAC, PWM defines

static const char *TAG = "XMAS_MAIN";

/* PWM defaults - ensure defined in config.h or use these */
#ifndef PWM_DUTY_RES_BITS
#define PWM_DUTY_RES_BITS 10
#endif
#ifndef PWM_FREQ_HZ
#define PWM_FREQ_HZ 5000
#endif

#define NUM_STRIPES 6
#define PWM_MAX ((1 << PWM_DUTY_RES_BITS) - 1)

/* LEDC hardware mapping (channels 0..5 on LEDC_TIMER_0) */
typedef struct {
    int gpio;
    ledc_channel_t channel;
    ledc_timer_t timer;
} stripe_hw_t;

static const stripe_hw_t stripes_hw[NUM_STRIPES] = {
    { .gpio = 4,  .channel = LEDC_CHANNEL_0, .timer = LEDC_TIMER_0 },
    { .gpio = 16, .channel = LEDC_CHANNEL_1, .timer = LEDC_TIMER_0 },
    { .gpio = 17, .channel = LEDC_CHANNEL_2, .timer = LEDC_TIMER_0 },
    { .gpio = 18, .channel = LEDC_CHANNEL_3, .timer = LEDC_TIMER_0 },
    { .gpio = 19, .channel = LEDC_CHANNEL_4, .timer = LEDC_TIMER_0 },
    { .gpio = 21, .channel = LEDC_CHANNEL_5, .timer = LEDC_TIMER_0 }
};

typedef struct {
    char mode[8]; // "off","on","blink","glow"
    float freq;
    float phase;
    float duty;
    float maxb;
} stripe_cfg_t;

static stripe_cfg_t stripes[NUM_STRIPES];

static bool g_global_on = false;   // initial state: all OFF
static char g_mode[32] = "steady";
static int g_speed = 50;

static SemaphoreHandle_t stripes_mutex = NULL;
static EventGroupHandle_t wifi_event_group;
#define WIFI_CONNECTED_BIT BIT0

/* time helper */
static float now_seconds(void) {
    return (float)esp_timer_get_time() / 1000000.0f;
}

/* PWM init & write */
static void pwm_init(void) {
    ledc_timer_config_t timer = {
        .speed_mode = LEDC_HIGH_SPEED_MODE,
        .duty_resolution = PWM_DUTY_RES_BITS,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = PWM_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer));
    for (int i = 0; i < NUM_STRIPES; ++i) {
        ledc_channel_config_t ch = {
            .channel = stripes_hw[i].channel,
            .duty = 0,
            .gpio_num = stripes_hw[i].gpio,
            .speed_mode = LEDC_HIGH_SPEED_MODE,
            .hpoint = 0,
            .timer_sel = stripes_hw[i].timer
        };
        ESP_ERROR_CHECK(ledc_channel_config(&ch));
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_HIGH_SPEED_MODE, stripes_hw[i].channel, 0));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_HIGH_SPEED_MODE, stripes_hw[i].channel));
    }
}

static void pwm_write(int idx, uint32_t value) {
    if (idx < 0 || idx >= NUM_STRIPES) return;
    if (value > PWM_MAX) value = PWM_MAX;
    ESP_ERROR_CHECK(ledc_set_duty(LEDC_HIGH_SPEED_MODE, stripes_hw[idx].channel, value));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_HIGH_SPEED_MODE, stripes_hw[idx].channel));
}

static void init_default_stripes(void) {
    for (int i = 0; i < NUM_STRIPES; ++i) {
        strncpy(stripes[i].mode, "off", sizeof(stripes[i].mode)-1);
        stripes[i].freq = 1.0f;
        stripes[i].phase = 0.0f;
        stripes[i].duty = 50.0f;
        stripes[i].maxb = 100.0f;
    }
}

/* ---------- WiFi ---------- */
static void wifi_event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data) {
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        ESP_LOGI(TAG, "WiFi disconnected, reconnecting...");
        esp_wifi_connect();
        xEventGroupClearBits(wifi_event_group, WIFI_CONNECTED_BIT);
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        ESP_LOGI(TAG, "Got IP: " IPSTR, IP2STR(&event->ip_info.ip));
        xEventGroupSetBits(wifi_event_group, WIFI_CONNECTED_BIT);
    }
}

static void wifi_init_sta(void) {
    wifi_event_group = xEventGroupCreate();
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL));

#ifdef CUSTOM_WIFI_MAC
    {
        uint8_t mac[6] = {0};
        int a,b,c,d,e,f;
        if (sscanf(CUSTOM_WIFI_MAC, "%x:%x:%x:%x:%x:%x", &a,&b,&c,&d,&e,&f) == 6) {
            mac[0]=(uint8_t)a; mac[1]=(uint8_t)b; mac[2]=(uint8_t)c;
            mac[3]=(uint8_t)d; mac[4]=(uint8_t)e; mac[5]=(uint8_t)f;
            esp_err_t r = esp_wifi_set_mac(WIFI_IF_STA, mac);
            if (r==ESP_OK) ESP_LOGI(TAG,"Custom MAC set: %s", CUSTOM_WIFI_MAC);
            else ESP_LOGW(TAG,"Failed set MAC (%d)", r);
        } else {
            ESP_LOGW(TAG, "CUSTOM_WIFI_MAC defined but invalid");
        }
    }
#endif

    wifi_config_t wifi_config = {0};
    strncpy((char*)wifi_config.sta.ssid, WIFI_SSID, sizeof(wifi_config.sta.ssid)-1);
    strncpy((char*)wifi_config.sta.password, WIFI_PASS, sizeof(wifi_config.sta.password)-1);
    wifi_config.sta.scan_method = WIFI_ALL_CHANNEL_SCAN;
    wifi_config.sta.sort_method = WIFI_CONNECT_AP_BY_SIGNAL;

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_LOGI(TAG, "WiFi STA started, connecting to %s...", WIFI_SSID);
    ESP_ERROR_CHECK(esp_wifi_connect());

    xEventGroupWaitBits(wifi_event_group, WIFI_CONNECTED_BIT, pdFALSE, pdTRUE, portMAX_DELAY);
}

/* ---------- HTTP helpers ---------- */
static char* read_request_body(httpd_req_t *req) {
    int total_len = req->content_len;
    if (total_len <= 0) return NULL;
    char *buf = malloc(total_len + 1);
    if (!buf) return NULL;
    int received = 0;
    while (received < total_len) {
        int r = httpd_req_recv(req, buf + received, total_len - received);
        if (r <= 0) { free(buf); return NULL; }
        received += r;
    }
    buf[total_len] = '\0';
    return buf;
}

/* ---------- HTTP handlers ---------- */
static esp_err_t index_get_handler(httpd_req_t *req) {
    httpd_resp_set_type(req, "text/html");
    return httpd_resp_send(req, INDEX_HTML, strlen(INDEX_HTML));
}

static esp_err_t logo_get_handler(httpd_req_t *req) {
    // Add CORS and caching headers so the browser reliably loads logo.svg
    httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
    httpd_resp_set_hdr(req, "Cache-Control", "public, max-age=3600");
    httpd_resp_set_type(req, "image/svg+xml");
    return httpd_resp_send(req, LOGO_SVG, strlen(LOGO_SVG));
}

static esp_err_t toggle_get_handler(httpd_req_t *req) {
    xSemaphoreTake(stripes_mutex, portMAX_DELAY);
    g_global_on = !g_global_on;
    xSemaphoreGive(stripes_mutex);

    httpd_resp_set_type(req, "text/plain");
    return httpd_resp_sendstr(req, g_global_on ? "ON" : "OFF");
}

static esp_err_t status_get_handler(httpd_req_t *req) {
    cJSON *root = cJSON_CreateObject();

    xSemaphoreTake(stripes_mutex, portMAX_DELAY);
    cJSON_AddBoolToObject(root, "global_on", g_global_on);
    cJSON_AddStringToObject(root, "mode", g_mode);
    cJSON_AddNumberToObject(root, "speed", g_speed);

    cJSON *arr = cJSON_AddArrayToObject(root, "custom");
    for (int i=0;i<NUM_STRIPES;i++) {
        cJSON *so = cJSON_CreateObject();
        cJSON_AddStringToObject(so, "mode", stripes[i].mode);
        cJSON *p = cJSON_CreateObject();
        cJSON_AddNumberToObject(p, "freq", stripes[i].freq);
        cJSON_AddNumberToObject(p, "phase", stripes[i].phase);
        cJSON_AddNumberToObject(p, "duty", stripes[i].duty);
        cJSON_AddNumberToObject(p, "maxb", stripes[i].maxb);
        cJSON_AddItemToObject(so, "params", p);
        cJSON_AddItemToArray(arr, so);
    }
    xSemaphoreGive(stripes_mutex);

    char *out = cJSON_PrintUnformatted(root);
    httpd_resp_set_type(req, "application/json");
    httpd_resp_sendstr(req, out);
    free(out);
    cJSON_Delete(root);
    return ESP_OK;
}

/* Accepts JSON { mode, speed, custom: [ {mode, params:{...}}, ... ] } */
static esp_err_t set_post_handler(httpd_req_t *req) {
    char *body = read_request_body(req);
    if (!body) {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "empty body");
        return ESP_FAIL;
    }
    cJSON *root = cJSON_Parse(body);
    free(body);
    if (!root) {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "invalid json");
        return ESP_FAIL;
    }

    cJSON *mode = cJSON_GetObjectItem(root, "mode");
    cJSON *speed = cJSON_GetObjectItem(root, "speed");
    cJSON *custom = cJSON_GetObjectItem(root, "custom");

    xSemaphoreTake(stripes_mutex, portMAX_DELAY);

    if (mode && cJSON_IsString(mode)) {
        strncpy(g_mode, mode->valuestring, sizeof(g_mode)-1);
        g_mode[sizeof(g_mode)-1] = '\0';
    }

    if (speed && cJSON_IsNumber(speed)) {
        int s = speed->valueint;
        if (s < 1) s = 1;
        else if (s > 100) s = 100;
        g_speed = s;
    }

    if (custom && cJSON_IsArray(custom)) {
        int idx = 0;
        cJSON *item = NULL;
        cJSON_ArrayForEach(item, custom) {
            if (idx >= NUM_STRIPES) break;
            cJSON *m = cJSON_GetObjectItem(item, "mode");
            cJSON *p = cJSON_GetObjectItem(item, "params");
            if (m && cJSON_IsString(m)) {
                strncpy(stripes[idx].mode, m->valuestring, sizeof(stripes[idx].mode)-1);
                stripes[idx].mode[sizeof(stripes[idx].mode)-1] = '\0';
            }
            if (p && cJSON_IsObject(p)) {
                cJSON *v = NULL;
                v = cJSON_GetObjectItem(p, "freq"); if (v && cJSON_IsNumber(v)) stripes[idx].freq = v->valuedouble;
                v = cJSON_GetObjectItem(p, "phase"); if (v && cJSON_IsNumber(v)) stripes[idx].phase = v->valuedouble;
                v = cJSON_GetObjectItem(p, "duty"); if (v && cJSON_IsNumber(v)) stripes[idx].duty = v->valuedouble;
                v = cJSON_GetObjectItem(p, "maxb"); if (v && cJSON_IsNumber(v)) stripes[idx].maxb = v->valuedouble;
            }
            idx++;
        }
    }

    xSemaphoreGive(stripes_mutex);
    cJSON_Delete(root);

    httpd_resp_set_type(req, "text/plain");
    return httpd_resp_sendstr(req, "OK");
}

static httpd_handle_t start_http_server(void) {
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;
    if (httpd_start(&server, &config) != ESP_OK) {
        ESP_LOGE(TAG, "Failed to start HTTP server");
        return NULL;
    }

    httpd_uri_t index_uri = {.uri="/", .method=HTTP_GET, .handler=index_get_handler};
    httpd_register_uri_handler(server, &index_uri);

    httpd_uri_t logo_uri = {.uri="/logo.svg", .method=HTTP_GET, .handler=logo_get_handler};
    httpd_register_uri_handler(server, &logo_uri);

    httpd_uri_t toggle_uri = {.uri="/api/toggle", .method=HTTP_GET, .handler=toggle_get_handler};
    httpd_register_uri_handler(server, &toggle_uri);

    httpd_uri_t status_uri = {.uri="/api/status", .method=HTTP_GET, .handler=status_get_handler};
    httpd_register_uri_handler(server, &status_uri);

    httpd_uri_t set_uri = {.uri="/api/set", .method=HTTP_POST, .handler=set_post_handler};
    httpd_register_uri_handler(server, &set_uri);

    return server;
}

/* Control task: compute outputs, apply speed scaling only to standard modes */
static void control_task(void *arg) {
    const TickType_t delayTicks = pdMS_TO_TICKS(10);
    while (1) {
        float t = now_seconds();

        xSemaphoreTake(stripes_mutex, portMAX_DELAY);

        if (strncmp(g_mode, "custom", 6) == 0) {
            /* For custom mode: use stripe freq/phase directly (no g_speed scaling) */
            for (int i=0;i<NUM_STRIPES;i++) {
                uint32_t out = 0;
                stripe_cfg_t *s = &stripes[i];
                if (!g_global_on) {
                    out = 0;
                } else if (strcmp(s->mode, "off") == 0) {
                    out = 0;
                } else if (strcmp(s->mode, "on") == 0) {
                    out = PWM_MAX;
                } else if (strcmp(s->mode, "blink") == 0) {
                    float phase = s->phase * (M_PI/180.0f);
                    float freq = s->freq > 0.0f ? s->freq : 1.0f;
                    float frac = fmodf(freq * t + phase/(2.0f*M_PI), 1.0f);
                    float d = s->duty / 100.0f;
                    out = (frac < d) ? PWM_MAX : 0;
                } else if (strcmp(s->mode, "glow") == 0) {
                    float phase = s->phase * (M_PI/180.0f);
                    float freq = s->freq > 0.0f ? s->freq : 1.0f;
                    float v = (sinf(2.0f*M_PI*freq*t + phase) + 1.0f) * 0.5f;
                    out = (uint32_t)(v * (s->maxb/100.0f) * PWM_MAX);
                } else {
                    out = 0;
                }
                pwm_write(i, out);
            }
        } else {
            /* standard modes: scale by g_speed */
            float speed_scale = ((float)g_speed) / 50.0f;
            if (speed_scale < 0.1f) speed_scale = 0.1f;

            if (strcmp(g_mode, "steady") == 0) {
                for (int i=0;i<NUM_STRIPES;i++) pwm_write(i, g_global_on ? PWM_MAX : 0);
            } else if (strcmp(g_mode, "blink_all") == 0) {
                float base_f = 1.0f;
                float f = base_f * speed_scale;
                float frac = fmodf(f * t, 1.0f);
                uint32_t val = (frac < 0.5f && g_global_on) ? PWM_MAX : 0;
                for (int i=0;i<NUM_STRIPES;i++) pwm_write(i, val);
            } else if (strcmp(g_mode, "chase") == 0) {
                float base_period = 0.4f;
                float period = base_period / speed_scale;
                int active = (int)floorf(t / period) % NUM_STRIPES;
                for (int i=0;i<NUM_STRIPES;i++) pwm_write(i, (g_global_on && i==active) ? PWM_MAX : 0);
            } else if (strcmp(g_mode, "fade") == 0) {
                float base_f = 0.5f;
                float f = base_f * speed_scale;
                float v = (sinf(2.0f*M_PI*f*t) + 1.0f) * 0.5f;
                uint32_t out = g_global_on ? (uint32_t)(v * PWM_MAX) : 0;
                for (int i=0;i<NUM_STRIPES;i++) pwm_write(i, out);
            } else if (strcmp(g_mode, "twinkle") == 0) {
                for (int i=0;i<NUM_STRIPES;i++) {
                    float base_f = 0.5f + i*0.2f;
                    float f = base_f * speed_scale;
                    float v = (sinf(2.0f*M_PI*f*t + i) + 1.0f) * 0.5f;
                    pwm_write(i, g_global_on ? (uint32_t)(v * PWM_MAX) : 0);
                }
            } else {
                for (int i=0;i<NUM_STRIPES;i++) pwm_write(i, 0);
            }
        }

        xSemaphoreGive(stripes_mutex);
        vTaskDelay(delayTicks);
    }
}

void app_main(void) {
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    stripes_mutex = xSemaphoreCreateMutex();
    init_default_stripes();
    pwm_init();

    /* ensure hardware outputs are OFF at boot */
    for (int i=0;i<NUM_STRIPES;i++) pwm_write(i, 0);

    wifi_init_sta();

    httpd_handle_t server = start_http_server();
    if (server) ESP_LOGI(TAG, "HTTP server started");

    xTaskCreate(control_task, "control_task", 4096, NULL, 5, NULL);
}

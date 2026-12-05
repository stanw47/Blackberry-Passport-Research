#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_system.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "mdns.h"
#include "lwip/sockets.h"

#include "emmc.h"
#include "wifi_creds.h"

#define OUTSZ 8192
static char g_out[OUTSZ];
static const char *TAG = "cli";

static EventGroupHandle_t s_eg;
#define BIT_GOT_IP BIT0
static bool s_sta_ok;
static esp_netif_t *s_sta_netif;
static char g_ssid[33] = WIFI_STA_SSID;
static char g_pass[65] = WIFI_STA_PASS;

/* ---------------- helpers ---------------- */
static void out_reset(void){ g_out[0] = 0; }
static void out(const char *fmt, ...)
{
    size_t n = strlen(g_out);
    va_list ap; va_start(ap, fmt);
    vsnprintf(g_out + n, OUTSZ - n, fmt, ap);
    va_end(ap);
}
static int hexval(int c){ c = tolower(c); return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1; }
static int parse_hex(const char *s, uint8_t *buf, int max)
{
    int n = 0;
    while (*s && n < max) {
        while (*s && !isxdigit((unsigned char)*s)) s++;
        if (!*s) break;
        int hi = hexval(*s++);
        while (*s && !isxdigit((unsigned char)*s)) s++;
        if (!*s) break;
        int lo = hexval(*s++);
        if (hi < 0 || lo < 0) break;
        buf[n++] = (uint8_t)((hi << 4) | lo);
    }
    return n;
}
static void dump(const uint8_t *b, int n)
{
    for (int i = 0; i < n; i++) {
        if (i % 16 == 0) out("\n%04x: ", i);
        out("%02x ", b[i]);
    }
    out("\n");
}

static void print_net(void)
{
    esp_netif_ip_info_t ip;
    if (s_sta_ok && s_sta_netif && esp_netif_get_ip_info(s_sta_netif, &ip) == ESP_OK) {
        out("wifi: STA \"%s\" ip " IPSTR "  -> tcp %s.local:8080\n",
            g_ssid, IP2STR(&ip.ip), "emmc-console");
    } else {
        out("wifi: AP \"EMMC-CONSOLE\" ip 192.168.4.1 -> tcp :8080\n");
    }
}

/* ---------------- WP decode ---------------- */
static void print_wp(void)
{
    uint8_t ex[512];
    if (emmc_read_extcsd(ex) != 0) { out("ERR: cannot read EXT_CSD\n"); return; }
    uint8_t boot_wp = ex[173], boot_wp_st = ex[174], user_wp = ex[171];
    out("BOOT_WP(173)        = 0x%02x  [0]=PWR:%s  bit6=PERM:%s\n",
        boot_wp, (boot_wp & 1) ? "on" : "off", (boot_wp & 0x40) ? "yes" : "no");
    out("BOOT_WP_STATUS(174) = 0x%02x  boot0_prot:%s boot1_prot:%s\n",
        boot_wp_st, (boot_wp_st & 1) ? "on" : "off", (boot_wp_st & 2) ? "on" : "off");
    out("USER_WP(171)        = 0x%02x  [0]=PWR:%s bit2=PERM:%s bit7=DISABLE:%s\n",
        user_wp, (user_wp & 1) ? "on" : "off", (user_wp & 4) ? "yes" : "no",
        (user_wp & 0x80) ? "yes" : "no");
    out("PARTITION_CONFIG(179)= 0x%02x  access=%u boot_enable=%u\n",
        ex[179], (ex[179] >> 3) & 7, ex[179] & 7);
    out("SEC_COUNT            = %u blocks (%u MiB)\n",
        emmc_capacity_blocks(ex), emmc_capacity_blocks(ex) / 2048);
    out("EXT_CSD_REV(192)=0x%02x  DEV_VER(157)=0x%02x\n", ex[192], ex[157]);
}

static int wp_clear(int mode)
{
    uint8_t ex[512];
    if (emmc_read_extcsd(ex) != 0) { out("ERR: extcsd read\n"); return -1; }
    if (mode == 0 || mode == 2) {
        uint8_t v = ex[173] & ~0x01u;
        out("BOOT_WP <- 0x%02x\n", v);
        emmc_switch(173, v);
    }
    if (mode == 1 || mode == 2) {
        out("BOOT_WP <- 0x00 (perm attempt)\n");
        emmc_switch(173, 0x00);
        out("USER_WP <- 0x00\n");
        emmc_switch(171, 0x00);
    }
    out("--- after ---\n");
    print_wp();
    return 0;
}

/* ---------------- command dispatch ---------------- */
static void cmd_exec(char *line)
{
    out_reset();
    char *argv[8]; int argc = 0;
    for (char *t = strtok(line, " \t\r\n"); t && argc < 8; t = strtok(NULL, " \t\r\n"))
        argv[argc++] = t;
    if (!argc) return;

    const char *c = argv[0];
    uint32_t a = argc > 1 ? strtoul(argv[1], NULL, 0) : 0;

    if (!strcmp(c, "info")) {
        uint8_t cid[16] = {0}, csd[16] = {0}, ex[512];
        emmc_read_cid(cid); emmc_read_csd(csd);
        int ok = emmc_read_extcsd(ex) == 0;
        out("vendor : %s (MID 0x%02x)\n", emmc_vendor_guess(cid), cid[0]);
        out("CID    : "); dump(cid, 16);
        if (ok) out("capacity: %u MiB  ext_csd rev 0x%02x  dev_ver 0x%02x\n",
                    emmc_capacity_blocks(ex) / 2048, ex[192], ex[157]);
        print_net();
    } else if (!strcmp(c, "extcsd")) {
        uint8_t ex[512];
        if (emmc_read_extcsd(ex) == 0) dump(ex, 512); else out("ERR\n");
    } else if (!strcmp(c, "wp")) {
        print_wp();
    } else if (!strcmp(c, "wpclear")) {
        wp_clear(argc > 1 ? (int)a : 2);
    } else if (!strcmp(c, "part")) {
        if (emmc_set_partition((uint8_t)a) == 0) out("partition access -> %u\n", a);
        else out("ERR\n");
    } else if (!strcmp(c, "read")) {
        uint32_t n = argc > 2 ? strtoul(argv[2], NULL, 0) : 1;
        if (n > 8) n = 8;
        static uint8_t buf[8 * 512];
        if (emmc_read_blocks(a, n, buf) == 0) dump(buf, n * 512); else out("ERR\n");
    } else if (!strcmp(c, "write")) {
        uint8_t buf[512] = {0};
        int n = argc > 2 ? parse_hex(argv[2], buf, 512) : 0;
        if (emmc_write_blocks(a, 1, buf) == 0) out("wrote %d bytes @ %u\n", n, a);
        else out("ERR\n");
    } else if (!strcmp(c, "erase")) {
        uint32_t n = argc > 2 ? strtoul(argv[2], NULL, 0) : 1;
        if (emmc_erase(a, n) == 0) out("erased %u blocks @ %u\n", n, a); else out("ERR\n");
    } else if (!strcmp(c, "wipe")) {
        uint8_t ex[512];
        if (emmc_read_extcsd(ex) != 0) { out("ERR extcsd\n"); return; }
        uint32_t n = emmc_capacity_blocks(ex);
        out("erasing %u blocks...\n", n);
        if (emmc_erase(0, n) == 0) out("done\n"); else out("ERR\n");
    } else if (!strcmp(c, "bootread")) {
        uint8_t ex[512];
        if (emmc_read_extcsd(ex) != 0) { out("ERR\n"); return; }
        out("current access=%u (user=0,boot0=1,boot1=2)\n", emmc_partition_access(ex));
        uint32_t n = argc > 2 ? strtoul(argv[2], NULL, 0) : 1;
        if (n > 8) n = 8;
        static uint8_t buf[8 * 512];
        if (emmc_read_blocks(a, n, buf) == 0) dump(buf, n * 512); else out("ERR\n");
    } else if (!strcmp(c, "bootwrite")) {
        uint8_t buf[512] = {0};
        int n = argc > 2 ? parse_hex(argv[2], buf, 512) : 0;
        if (emmc_write_blocks(a, 1, buf) == 0) out("wrote %d bytes to boot @ %u\n", n, a);
        else out("ERR\n");
    } else if (!strcmp(c, "cmd56")) {
        static uint8_t buf[512] = {0};
        int n = argc > 2 ? parse_hex(argv[2], buf, 512) : 0;
        if (emmc_cmd56(a, buf, 512, n == 0) == 0) { out("cmd56 ok\n"); if (n == 0) dump(buf, 64); }
        else out("ERR\n");
    } else if (!strcmp(c, "raw")) {
        uint8_t resp[8];
        uint8_t r = emmc_cmd((uint8_t)a, argc > 2 ? strtoul(argv[2], NULL, 0) : 0, 0x01, resp, 3);
        out("R1=0x%02x  resp: %02x %02x\n", r, resp[1], resp[2]);
    } else if (!strcmp(c, "wifi")) {
        if (argc >= 3) {
            nvs_handle_t h;
            if (nvs_open("wifi", NVS_READWRITE, &h) == ESP_OK) {
                nvs_set_str(h, "ssid", argv[1]);
                nvs_set_str(h, "pass", argv[2]);
                nvs_commit(h); nvs_close(h);
            }
            out("saved, rebooting...\n");
        } else {
            print_net();
        }
    } else if (!strcmp(c, "help")) {
        out("info | extcsd | wp | wpclear [0|1|2] | part <0|1|2> | read <lba> <n> | write <lba> <hex>\n"
            "erase <lba> <n> | wipe | bootread <lba> <n> | bootwrite <lba> <hex>\n"
            "cmd56 <arg> [hex] | raw <cmd> <arg> | wifi [<ssid> <pass>] | help\n");
    } else {
        out("unknown: %s (try help)\n", c);
    }
}

/* ---------------- serial console ---------------- */
static void serial_task(void *p)
{
    char line[512];
    printf("\nemmc-console ready. type 'help'\n");
    print_net();
    printf("%s", g_out);
    out_reset();
    for (;;) {
        if (fgets(line, sizeof(line), stdin)) {
            cmd_exec(line);
            printf("%s", g_out);
            fflush(stdout);
        } else {
            vTaskDelay(pdMS_TO_TICKS(20));
        }
    }
}

/* ---------------- wifi + tcp ---------------- */
static void tcp_client(void *arg)
{
    int fd = (int)(intptr_t)arg;
    char line[512];
    int len = 0;
    const char *hello = "emmc-console (wifi). 'help'\n";
    send(fd, hello, strlen(hello), 0);
    while (1) {
        char ch;
        int n = recv(fd, &ch, 1, 0);
        if (n <= 0) break;
        if (ch == '\n' || len == sizeof(line) - 1) {
            line[len] = 0; len = 0;
            cmd_exec(line);
            send(fd, g_out, strlen(g_out), 0);
        } else if (ch != '\r') {
            line[len++] = ch;
        }
    }
    close(fd);
    vTaskDelete(NULL);
}

static void tcp_task(void *p)
{
    int s = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in a = { .sin_family = AF_INET, .sin_port = htons(8080),
                             .sin_addr.s_addr = htonl(INADDR_ANY) };
    int one = 1; setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    bind(s, (struct sockaddr *)&a, sizeof(a));
    listen(s, 2);
    ESP_LOGI(TAG, "tcp console on :8080");
    for (;;) {
        int fd = accept(s, NULL, NULL);
        if (fd >= 0) xTaskCreate(tcp_client, "tcpcli", 8192, (void *)(intptr_t)fd, 5, NULL);
    }
}

static void wifi_evt(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    if (base == WIFI_EVENT) {
        switch (id) {
            case WIFI_EVENT_STA_START: esp_wifi_connect(); break;
            case WIFI_EVENT_STA_DISCONNECTED:
                if (!s_sta_ok) { ESP_LOGW(TAG, "sta disconnect, retrying"); esp_wifi_connect(); }
                break;
            default: break;
        }
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *e = data;
        s_sta_ok = true;
        ESP_LOGI(TAG, "got ip " IPSTR, IP2STR(&e->ip_info.ip));
        xEventGroupSetBits(s_eg, BIT_GOT_IP);
    }
}

static void load_creds(void)
{
    nvs_handle_t h;
    if (nvs_open("wifi", NVS_READONLY, &h) != ESP_OK) return;
    size_t l = sizeof(g_ssid);
    nvs_get_str(h, "ssid", g_ssid, &l);
    l = sizeof(g_pass);
    nvs_get_str(h, "pass", g_pass, &l);
    nvs_close(h);
}

static bool wifi_try_sta(void)
{
    s_sta_netif = esp_netif_create_default_wifi_sta();
    wifi_config_t cfg = {0};
    strlcpy((char *)cfg.sta.ssid, g_ssid, sizeof(cfg.sta.ssid));
    strlcpy((char *)cfg.sta.password, g_pass, sizeof(cfg.sta.password));
    cfg.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &cfg));
    ESP_ERROR_CHECK(esp_wifi_start());
    EventBits_t b = xEventGroupWaitBits(s_eg, BIT_GOT_IP, pdFALSE, pdTRUE, pdMS_TO_TICKS(20000));
    return (b & BIT_GOT_IP) != 0;
}

static void wifi_ap(void)
{
    esp_netif_create_default_wifi_ap();
    wifi_config_t cfg = {
        .ap = { .ssid = "EMMC-CONSOLE", .ssid_len = 12,
                .password = "emmc1234", .max_connection = 2,
                .authmode = WIFI_AUTH_WPA2_PSK },
    };
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &cfg));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_LOGI(TAG, "ap EMMC-CONSOLE / emmc1234");
}

void app_main(void)
{
    esp_err_t e = nvs_flash_init();
    if (e == ESP_ERR_NVS_NO_FREE_PAGES || e == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase(); nvs_flash_init();
    }
    load_creds();

    ESP_LOGI(TAG, "emmc init...");
    if (emmc_init() != 0)
        ESP_LOGE(TAG, "eMMC init failed (wiring / power / shifter / SoC driving bus?)");
    else
        ESP_LOGI(TAG, "eMMC OK");

    s_eg = xEventGroupCreate();
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    wifi_init_config_t ic = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&ic));
    esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, wifi_evt, NULL);
    esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, wifi_evt, NULL);

    if (wifi_try_sta()) {
        mdns_init();
        mdns_hostname_set("emmc-console");
        mdns_instance_name_set("eMMC console");
        mdns_service_add(NULL, "_emmc-console", "_tcp", 8080, NULL, 0);
        ESP_LOGI(TAG, "mdns: emmc-console.local:8080");
    } else {
        ESP_LOGW(TAG, "STA failed, starting AP fallback");
        esp_wifi_stop();
        wifi_ap();
    }

    xTaskCreate(tcp_task, "tcp", 4096, NULL, 5, NULL);
    xTaskCreate(serial_task, "ser", 8192, NULL, 5, NULL);
}

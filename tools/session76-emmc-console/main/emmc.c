#include "emmc.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>

static const char *TAG = "emmc";
static spi_device_handle_t s_dev;

/* ---------------- low level SPI ---------------- */
static void cs(int low){ gpio_set_level(EMMC_CS_GPIO, low?0:1); }

static uint8_t xbyte(uint8_t tx)
{
    uint8_t rx = 0xFF;
    spi_transaction_t t = {0};
    t.length    = 8;
    t.tx_buffer = &tx;
    t.rx_buffer = &rx;
    spi_device_polling_transmit(s_dev, &t);
    return rx;
}

static uint16_t crc16_ccitt(const uint8_t *d, int n)
{
    uint16_t crc = 0;
    for (int i = 0; i < n; i++) {
        crc ^= (uint16_t)d[i] << 8;
        for (int b = 0; b < 8; b++)
            crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ 0x1021) : (uint16_t)(crc << 1);
    }
    return crc;
}

static uint8_t r1_wait(void)
{
    uint8_t r = 0xFF;
    for (int i = 0; i < 32; i++) {
        r = xbyte(0xFF);
        if (!(r & 0x80)) return r;
    }
    return r;
}

/* send command; returns R1. resp[] gets R1 + extra response bytes */
static uint8_t send_cmd(uint8_t cmd, uint32_t arg, uint8_t crc,
                        uint8_t *resp, int resp_len)
{
    cs(1);
    xbyte(0xFF); /* 8 clocks with CS high */
    cs(0);
    xbyte(0xFF);
    xbyte(0x40 | cmd);
    xbyte((arg >> 24) & 0xFF);
    xbyte((arg >> 16) & 0xFF);
    xbyte((arg >> 8) & 0xFF);
    xbyte(arg & 0xFF);
    xbyte(crc);
    uint8_t r = r1_wait();
    if (resp) {
        resp[0] = r;
        for (int i = 1; i < resp_len; i++) resp[i] = xbyte(0xFF);
    }
    return r;
}

static void cs_release(void){ cs(1); xbyte(0xFF); }

/* read a data block: waits for 0xFE, then len bytes + 2 CRC */
static int read_data(uint8_t *buf, int len)
{
    uint8_t b = 0xFF;
    for (int i = 0; i < 200000; i++) { b = xbyte(0xFF); if (b == 0xFE) break; }
    if (b != 0xFE) { ESP_LOGE(TAG, "read token timeout (0x%02x)", b); return -1; }
    for (int i = 0; i < len; i++) buf[i] = xbyte(0xFF);
    xbyte(0xFF); xbyte(0xFF);
    return 0;
}

/* write a data block: 0xFE + data + CRC16 */
static int write_data(const uint8_t *buf, int len)
{
    xbyte(0xFF);
    xbyte(0xFE);
    for (int i = 0; i < len; i++) xbyte(buf[i]);
    uint16_t c = crc16_ccitt(buf, len);
    xbyte(c >> 8); xbyte(c & 0xFF);
    uint8_t r = xbyte(0xFF);
    if ((r & 0x1F) != 0x05) { ESP_LOGE(TAG, "data resp 0x%02x", r); return -1; }
    /* wait not busy */
    for (int i = 0; i < 2000000; i++) { if (xbyte(0xFF) == 0xFF) break; }
    return 0;
}

static void wait_ready(void)
{
    uint8_t st[2];
    for (int i = 0; i < 100000; i++) {
        uint8_t r = send_cmd(13, 0, 0x01, st, 2);
        cs_release();
        if (r == 0x00) return;
        vTaskDelay(1);
    }
}

int emmc_cmd(uint8_t cmd, uint32_t arg, uint8_t crc, uint8_t *resp, int resp_len)
{
    uint8_t r = send_cmd(cmd, arg, crc, resp, resp_len);
    cs_release();
    return r;
}

/* ---------------- init ---------------- */
int emmc_init(void)
{
    gpio_config_t io = {
        .pin_bit_mask = 1ULL << EMMC_CS_GPIO,
        .mode = GPIO_MODE_OUTPUT,
    };
    gpio_config(&io);
    gpio_set_level(EMMC_CS_GPIO, 1);

    spi_bus_config_t bus = {
        .mosi_io_num = EMMC_MOSI_GPIO,
        .miso_io_num = EMMC_MISO_GPIO,
        .sclk_io_num = EMMC_CLK_GPIO,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 4096,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &bus, SPI_DMA_CH_AUTO));

    spi_device_interface_config_t d = {
        .clock_speed_hz = EMMC_SPI_HZ,
        .mode = 0,
        .spics_io_num = -1,      /* CS handled manually */
        .queue_size = 1,
        .flags = SPI_DEVICE_NO_DUMMY,
    };
    ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &d, &s_dev));

    /* CS high + 74 clocks */
    cs(1);
    for (int i = 0; i < 10; i++) xbyte(0xFF);

    /* CMD0: enter SPI mode, CRC 0x95 */
    uint8_t r = send_cmd(0, 0, 0x95, NULL, 0);
    cs_release();
    ESP_LOGI(TAG, "CMD0 -> 0x%02x", r);
    if (r != R1_IDLE) { ESP_LOGE(TAG, "not entering SPI idle"); return -1; }

    /* CMD1: init until ready (MMC OCR) */
    for (int i = 0; i < 1000; i++) {
        r = send_cmd(1, 0x40FF8080, 0x01, NULL, 0);
        cs_release();
        if (r == 0x00) break;
        vTaskDelay(10);
    }
    if (r != 0x00) { ESP_LOGE(TAG, "CMD1 timeout (0x%02x)", r); return -1; }
    ESP_LOGI(TAG, "card ready");

    emmc_set_blocklen(EMMC_BLOCK_SIZE);
    return 0;
}

int emmc_set_blocklen(uint32_t len)
{
    uint8_t r = send_cmd(16, len, 0x01, NULL, 0);
    cs_release();
    return r;
}

int emmc_read_extcsd(uint8_t out[512])
{
    uint8_t r = send_cmd(8, 0, 0x87, NULL, 0);
    if (r != 0x00) { cs_release(); return -1; }
    int rc = read_data(out, 512);
    cs_release();
    return rc;
}

static int read_reg16(uint8_t cmd, uint8_t out[16])
{
    uint8_t r = send_cmd(cmd, 0, 0x01, NULL, 0);
    if (r != 0x00) { cs_release(); return -1; }
    int rc = read_data(out, 16);
    cs_release();
    return rc;
}
int emmc_read_cid(uint8_t out[16]) { return read_reg16(10, out); }
int emmc_read_csd(uint8_t out[16]) { return read_reg16(9, out); }

/* ---------------- EXT_CSD / partitions ---------------- */
int emmc_switch(uint8_t index, uint8_t value)
{
    uint32_t arg = (0x03u << 24) | ((uint32_t)index << 16) | ((uint32_t)value << 8);
    uint8_t r = send_cmd(6, arg, 0x01, NULL, 0);
    if (r != 0x00) { cs_release(); return -1; }
    /* CMD6 returns a 512-byte status block in SPI mode; drain it */
    read_data((uint8_t[512]){0}, 512);
    cs_release();
    wait_ready();
    return 0;
}

uint8_t emmc_partition_access(uint8_t extcsd[512])
{
    return (extcsd[179] >> 3) & 0x07;
}

int emmc_set_partition(uint8_t access)
{
    uint8_t ex[512];
    if (emmc_read_extcsd(ex) != 0) return -1;
    uint8_t pc = ex[179];
    uint8_t v = (pc & ~0x38) | ((access & 0x07) << 3);
    return emmc_switch(179, v);
}

/* ---------------- data ---------------- */
int emmc_read_blocks(uint32_t lba, uint32_t count, uint8_t *buf)
{
    for (uint32_t i = 0; i < count; i++) {
        uint8_t r = send_cmd(17, lba + i, 0x01, NULL, 0);
        if (r != 0x00) { cs_release(); ESP_LOGE(TAG, "CMD17 r1=0x%02x", r); return -1; }
        if (read_data(buf + (size_t)i * 512, 512) != 0) { cs_release(); return -1; }
        cs_release();
    }
    return 0;
}

int emmc_write_blocks(uint32_t lba, uint32_t count, const uint8_t *buf)
{
    for (uint32_t i = 0; i < count; i++) {
        uint8_t r = send_cmd(24, lba + i, 0x01, NULL, 0);
        if (r != 0x00) { cs_release(); ESP_LOGE(TAG, "CMD24 r1=0x%02x", r); return -1; }
        if (write_data(buf + (size_t)i * 512, 512) != 0) { cs_release(); return -1; }
        cs_release();
        wait_ready();
    }
    return 0;
}

int emmc_erase(uint32_t lba, uint32_t count)
{
    uint8_t r;
    r = send_cmd(35, lba, 0x01, NULL, 0);          cs_release();
    if (r) { ESP_LOGE(TAG, "CMD35 0x%02x", r); return -1; }
    r = send_cmd(36, lba + count - 1, 0x01, NULL, 0); cs_release();
    if (r) { ESP_LOGE(TAG, "CMD36 0x%02x", r); return -1; }
    r = send_cmd(38, 0, 0x01, NULL, 0);            cs_release();
    if (r) { ESP_LOGE(TAG, "CMD38 0x%02x", r); return -1; }
    wait_ready();
    return 0;
}

int emmc_cmd56(uint32_t arg, uint8_t *data, uint32_t len, bool read)
{
    uint8_t r = send_cmd(56, arg, 0x01, NULL, 0);
    if (r != 0x00) { cs_release(); return -1; }
    int rc;
    if (read) rc = read_data(data, len);
    else      rc = write_data(data, len);
    cs_release();
    wait_ready();
    return rc;
}

uint32_t emmc_capacity_blocks(uint8_t extcsd[512])
{
    /* SEC_COUNT is 4 bytes at 212..215 (little endian) */
    uint32_t sec = (uint32_t)extcsd[212] | ((uint32_t)extcsd[213] << 8) |
                   ((uint32_t)extcsd[214] << 16) | ((uint32_t)extcsd[215] << 24);
    return sec;
}

const char *emmc_vendor_guess(uint8_t cid[16])
{
    /* CID bits 127:120 = manufacturer id (first byte, big-endian view) */
    uint8_t mid = cid[0];
    switch (mid) {
        case 0x11: return "Toshiba/Kioxia";
        case 0x15: return "Samsung";
        case 0x03: return "SanDisk";
        case 0x13: return "Micron";
        case 0x90: return "SK Hynix";
        case 0x01: return "Panasonic";
        case 0xFE: return "Kingston";
        default:   return "unknown";
    }
}

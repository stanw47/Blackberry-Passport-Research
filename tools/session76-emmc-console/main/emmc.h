#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* ---- SPI wiring (change to match your hookup) ---- */
#define EMMC_CLK_GPIO   12
#define EMMC_MOSI_GPIO  11   /* CMD  */
#define EMMC_MISO_GPIO  13   /* DAT0 */
#define EMMC_CS_GPIO    10   /* DAT3 */
#define EMMC_SPI_HZ     (400000)   /* start slow; raise later */

#define EMMC_BLOCK_SIZE 512

/* R1 token bits */
#define R1_IDLE         0x01
#define R1_ERASE_RESET  0x02
#define R1_ILLEGAL      0x04
#define R1_CRC_ERR      0x08
#define R1_SEQ_ERR      0x10
#define R1_ADDR_ERR     0x20
#define R1_PARAM_ERR    0x40

typedef struct {
    uint8_t  cid[16];
    uint8_t  csd[16];
    uint8_t  extcsd[512];
    bool     has_extcsd;
    uint32_t capacity_blocks;   /* 512-byte blocks */
} emmc_info_t;

int  emmc_init(void);
int  emmc_cmd(uint8_t cmd, uint32_t arg, uint8_t crc, uint8_t *resp, int resp_len);

int  emmc_read_extcsd(uint8_t out[512]);
int  emmc_read_cid(uint8_t out[16]);
int  emmc_read_csd(uint8_t out[16]);
int  emmc_set_blocklen(uint32_t len);

int  emmc_switch(uint8_t index, uint8_t value);     /* CMD6 */
int  emmc_set_partition(uint8_t access);            /* 0 user,1 boot0,2 boot1 */
uint8_t emmc_partition_access(uint8_t extcsd[512]);

int  emmc_read_blocks(uint32_t lba, uint32_t count, uint8_t *buf);
int  emmc_write_blocks(uint32_t lba, uint32_t count, const uint8_t *buf);
int  emmc_erase(uint32_t lba, uint32_t count);
int  emmc_cmd56(uint32_t arg, uint8_t *data, uint32_t len, bool read);

uint32_t emmc_capacity_blocks(uint8_t extcsd[512]);
const char *emmc_vendor_guess(uint8_t cid[16]);

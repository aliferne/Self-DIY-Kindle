#pragma once

#include <stdio.h>
#include <stdbool.h>

typedef enum {
    i2s_ok = 0,
    i2s_err,
} i2s_err_t;

typedef enum {
    i2s_blocking = 0,
    i2s_it,
    i2s_dma,
} i2s_mode_t;

typedef struct _dev {
    void *handle;
    i2s_mode_t mode; // temporary unused

    bool (*write)(struct _dev *d, uint16_t *buf, uint16_t size);
    bool (*read)(struct _dev *d, uint16_t *buf, uint16_t size);
} i2s_t;

i2s_err_t i2s_init(i2s_t *d, void *handle);
i2s_err_t i2s_write(i2s_t *d, uint16_t *buf, uint16_t size);
i2s_err_t i2s_read(i2s_t *d, uint16_t *buf, uint16_t size);

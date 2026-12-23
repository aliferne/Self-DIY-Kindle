#include "bsp_gpio.h"
#include "bsp_i2s.h"
#include "bsp_handle.h"
#include "main.h" 
#include "i2s.h" 
#include "stm32f4xx_hal_i2s.h" 

#define ASSERT_DEV_EXISTS(d) \
    LOG_WHEN_FAILED(d == NULL, return i2s_err, "i2s device should not be NULL")

/*
   some function prototypes:

HAL_StatusTypeDef HAL_I2S_Init(I2S_HandleTypeDef *hi2s);
HAL_StatusTypeDef HAL_I2S_DeInit(I2S_HandleTypeDef *hi2s);
void HAL_I2S_MspInit(I2S_HandleTypeDef *hi2s);
void HAL_I2S_MspDeInit(I2S_HandleTypeDef *hi2s);

HAL_StatusTypeDef HAL_I2S_Transmit(I2S_HandleTypeDef *hi2s, uint16_t *pData, uint16_t Size, uint32_t Timeout);
HAL_StatusTypeDef HAL_I2S_Receive(I2S_HandleTypeDef *hi2s, uint16_t *pData, uint16_t Size, uint32_t Timeout);

void HAL_I2S_TxHalfCpltCallback(I2S_HandleTypeDef *hi2s);
void HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s);
void HAL_I2S_RxHalfCpltCallback(I2S_HandleTypeDef *hi2s);
void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s);
void HAL_I2S_ErrorCallback(I2S_HandleTypeDef *hi2s);
 */

#define I2S_BLOCK_TIMEOUT (5000U)

static inline bool hal_i2s_write(i2s_t *d, uint16_t *buf, uint16_t size)
{
    I2S_HandleTypeDef *hi2s  = d->handle;
    i2s_mode_t mode          = d->mode;

    if (mode == i2s_blocking) {
        return HAL_I2S_Transmit(hi2s, buf, size, I2S_BLOCK_TIMEOUT) == HAL_OK;
    } else if (mode == i2s_it) {
        LOG_ERROR("I2S Write Mode Interrupt is unimplemented!");
        return false;
    } else if (mode == i2s_dma) {
        LOG_ERROR("I2S Write Mode DMA is unimplemented!");
        return false;
    }
}

static inline bool hal_i2s_read(i2s_t *d, uint16_t *buf, uint16_t size)
{
    I2S_HandleTypeDef *hi2s = d->handle;
    i2s_mode_t mode         = d->mode;

    if (mode == i2s_blocking) {
        return HAL_I2S_Receive(hi2s, buf, size, I2S_BLOCK_TIMEOUT) == HAL_OK;
    } else if (mode == i2s_it) {
        LOG_ERROR("I2S Read Mode Interrupt is unimplemented!");
        return false;
    } else if (mode == i2s_dma) {
        LOG_ERROR("I2S Read Mode DMA is unimplemented!");
        return false;
    }
}

i2s_err_t i2s_init(i2s_t *d, void *handle)
{
    ASSERT_DEV_EXISTS(d);
    if (handle == NULL) {
        LOG_ERROR("Should give I2S handler");
        return i2s_err;
    }

    d->handle = handle;
    d->write  = hal_i2s_write;
    d->read   = hal_i2s_read;

    return i2s_ok;
}

i2s_err_t i2s_write(i2s_t *d, uint16_t *buf, uint16_t size)
{
    ASSERT_DEV_EXISTS(d);
    if (buf == NULL || size == 0) {
        LOG_ERROR("Nothing to write");
        return i2s_err;
    }

    bool ret = false;
    if (d->write == NULL) {
        LOG_ERROR("Can not write I2S, nullptr detected");
        return i2s_err;
    }
    ret = d->write(d, buf, size);

    return (ret == true) ? i2s_ok : i2s_err;
}

i2s_err_t i2s_read(i2s_t *d, uint16_t *buf, uint16_t size)
{
    ASSERT_DEV_EXISTS(d);
    if (buf == NULL || size == 0) {
        LOG_ERROR("Can not read into a NULL buffer or 0 length");
        return i2s_err;
    }

    bool ret = false;
    if (d->read == NULL) {
        LOG_ERROR("Can not read I2S, nullptr detected");
        return i2s_err;
    }
    ret = d->read(d, buf, size);

    return (ret == true) ? i2s_ok : i2s_err;
}

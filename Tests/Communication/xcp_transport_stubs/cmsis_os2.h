#ifndef XCP_TRANSPORT_TEST_CMSIS_OS2_H
#define XCP_TRANSPORT_TEST_CMSIS_OS2_H
#include <cstdint>
typedef void *osMutexId_t;
typedef struct { const char *name; uint32_t attr_bits; void *cb_mem; uint32_t cb_size; } osMutexAttr_t;
constexpr uint32_t osMutexPrioInherit = 2U;
constexpr uint32_t osWaitForever = 0xFFFFFFFFU;
osMutexId_t osMutexNew(const osMutexAttr_t *attributes);
int32_t osMutexAcquire(osMutexId_t mutex, uint32_t timeout);
int32_t osMutexRelease(osMutexId_t mutex);
#endif

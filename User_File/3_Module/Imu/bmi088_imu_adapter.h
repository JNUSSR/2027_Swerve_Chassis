#ifndef SSR_BMI088_IMU_ADAPTER_H
#define SSR_BMI088_IMU_ADAPTER_H

#include "imu_sample.h"
#include "2_Device/BSP/BMI088/bmi088_types.h"

namespace imu
{
Sample FromBmi088(const Struct_BMI088_Attitude &attitude,
                  const Mounting &mounting = Mounting{});
}
#endif

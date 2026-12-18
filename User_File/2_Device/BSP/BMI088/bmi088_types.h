#ifndef SSR_BMI088_TYPES_H
#define SSR_BMI088_TYPES_H

#include <cstdint>

struct Struct_BMI088_Vec3
{
    float x;
    float y;
    float z;
};

struct Struct_BMI088_Quat
{
    float w;
    float x;
    float y;
    float z;
};

struct Struct_BMI088_Euler
{
    float yaw;
    float pitch;
    float roll;
};

struct Struct_BMI088_Attitude
{
    Struct_BMI088_Quat quat;
    Struct_BMI088_Euler euler;
    Struct_BMI088_Vec3 accel;
    Struct_BMI088_Vec3 gyro;
    Struct_BMI088_Vec3 gyro_bias;
    bool rest_detected;
    uint64_t timestamp_us; // Legacy latest queued-sample timestamp.
    uint64_t gyro_timestamp_us; // Last accepted gyro DRDY, TIM5 microseconds.
    uint64_t accel_timestamp_us; // Last accepted accel DRDY, TIM5 microseconds.
    uint32_t sequence;
    bool recovering;
};

#endif

#include <cstdint>
#include <array>

#include "CCalibration.h"

namespace Cube
{
    constexpr int32_t TCP_PORT = 40000;
    constexpr float T_A = 0.02;
    constexpr float IMU_R1 = 0.14;
    constexpr float IMU_R2 = 0.061;
    constexpr float IMU_ALPHA = IMU_R1/IMU_R2;
    constexpr float ALPHA = 0.98;
    constexpr float MAX_TM = 0.5;

    constexpr CCalibration DEFAULT_CALIBRATION = {
        // IMU 1
        .mImu1AccelScaleX  = 1.0,
        .mImu1AccelScaleY  = 1.0,
        .mImu1AccelOffsetX = 0.0,
        .mImu1AccelOffsetY = 0.0,
        .mImu1GyroScale    = 1.0,
        .mImu1GyroOffset   = 0.0,

        // IMU 2
        .mImu2AccelScaleX  = 1.0,
        .mImu2AccelScaleY  = 1.0,
        .mImu2AccelOffsetX = 0.0,
        .mImu2AccelOffsetY = 0.0,
        .mImu2GyroScale    = 1.0,
        .mImu2GyroOffset   = 0.0,

        // ADC
        .mADCScale         = 1.0,
        .mADCOffset        = 0.0,

        .mPhiOffset        = 0.0
    };
}
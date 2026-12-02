#ifndef AUDIO_PROCESSING_H
#define AUDIO_PROCESSING_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MIC_SPACING_M        0.1778f  // 7 inches
#define SPEED_OF_SOUND_MPS   343.0f
#define NOISE_GATE_P2P       125000u  // Minimum peak-to-peak sample span per mic
#define MIN_CORRELATION_CONFIDENCE 0.40

bool audio_estimate_angle(const int32_t *left_buf,
                          const int32_t *right_buf,
                          size_t count,
                          float *angle_deg);

#endif
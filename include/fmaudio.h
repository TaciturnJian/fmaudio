#ifndef INCLUDE_FMAUDIO_H
#define INCLUDE_FMAUDIO_H

#include <stdint.h>
#include <stdio.h>

typedef int16_t FMAudio_Int16;
typedef uint32_t FMAudio_Size;

#ifndef FMAudio_PI
#define FMAudio_PI 3.14159265358979323846
#define FMAudio_PI_F ((float)FMAudio_PI)
#endif//FMAudio_PI

typedef struct FMAudio_SpanInt16 {
    FMAudio_Int16* data;
    FMAudio_Size size;
} FMAudio_SpanInt16;

void FMAudio_SpanInt16_reinit(FMAudio_SpanInt16* span);

typedef struct FMAudio_VectorInt16 {
    FMAudio_SpanInt16 span;
    FMAudio_Size size;
} FMAudio_VectorInt16;

void FMAudio_VectorInt16_resize(FMAudio_VectorInt16* vec, const FMAudio_Size newSize);

void FMAudio_VectorInt16_append(FMAudio_VectorInt16* vec, const FMAudio_Int16 value);

typedef struct FMAudio_SpanFloat {
    float* data;
    FMAudio_Size size;
} FMAudio_SpanFloat;

void FMAudio_SpanFloat_reinit(FMAudio_SpanFloat* span);

typedef struct FMAudio_IQSampleInt16 {
    FMAudio_Int16* i;
    FMAudio_Int16* q;
    FMAudio_Size size;
} FMAudio_IQSampleInt16;

void FMAudio_IQSampleInt16_reinit(FMAudio_IQSampleInt16* span);

int FMAudio_IQSampleInt16_read_from_text_file(FMAudio_IQSampleInt16* span, FILE* file);

void FMAudio_IQSampleInt16_read_from_binary_file(FMAudio_IQSampleInt16* span, FILE* file);

typedef struct FMAudio_IQSampleFloat {
    float* i;
    float* q;
    FMAudio_Size size;
} FMAudio_IQSampleFloat;

void FMAudio_IQSampleFloat_reinit(FMAudio_IQSampleFloat* span);

float FMAudio_IQSampleFloat_phase_i(const FMAudio_IQSampleFloat* span, FMAudio_Size i);

float FMAudio_Int16_normalize_to_float(const FMAudio_Int16 value);

FMAudio_Int16 FMAudio_quantitate_to_int16(const float value);

void FMAudio_SpanInt16_normalize_to_float(const FMAudio_SpanInt16* src, float* dst);

void FMAudio_SpanFloat_quantitate_to_int16(const FMAudio_SpanFloat* src, FMAudio_Int16* dst);

float FMAudio_IQSampleInt16_phase_i(const FMAudio_IQSampleInt16* span, FMAudio_Size i);

void FMAudio_IQSampleInt16_normalize_to_float(const FMAudio_IQSampleInt16* src, float* i, float*q);

float FMAudio_unwrap_phase(const float phase);

void FMAudio_IQSampleFloat_demodulate(const FMAudio_IQSampleFloat* src, float* audio);

void FMAudio_IQSampleInt16_demodulate(const FMAudio_IQSampleInt16* src, float* audio);

typedef struct FMAudio_FIRFilter {
    float* coefficients;    // 滤波器系数数组
    float* buffer;          // 延迟线缓冲区（循环缓冲区）
    FMAudio_Size order;             // 滤波器阶数（系数数量）
    FMAudio_Size index;             // 当前缓冲区写入位置
} FMAudio_FIRFilter;

typedef struct FMAudio_LPFDesignParams {
    float cutoff_frequency; // 截止频率（Hz）
    float sample_rate;      // 采样率（Hz）
    FMAudio_Size order;             // 滤波器阶数
    float* window;          // 窗函数（可选）
} FMAudio_LPFDesignParams;

void FMAudio_FIRFilter_reinit(FMAudio_FIRFilter* filter);

float FMAudio_FIRFilter_convolve(const FMAudio_FIRFilter* filter);

float FMAudio_FIRFilter_process(FMAudio_FIRFilter* filter, float input);

typedef struct FMAudio_ProcessBufferFloat {
    float* input;
    float* output;
    FMAudio_Size size;
} FMAudio_ProcessBufferFloat;

void FMAudio_ProcessBufferFloat_reinit(FMAudio_ProcessBufferFloat* buffer);

void FMAudio_FIRFilter_batch_process(FMAudio_FIRFilter* filter, const FMAudio_ProcessBufferFloat* buffer);

void FMAudio_FIRFilter_reset(FMAudio_FIRFilter* filter);

void FMAudio_LPFDesignParams_gen_hann_window(FMAudio_LPFDesignParams* params);

int FMAudio_LPFDesignParams_design(const FMAudio_LPFDesignParams* params, FMAudio_FIRFilter* filter);

int FMAudio_default_filter_init(FMAudio_FIRFilter* filter, const float sampleRate, const FMAudio_Size order);

#pragma pack(push, 1)
typedef struct FMAudio_WavHeader {
    char riff_id[4];           // "RIFF"
    uint32_t riff_size;        // 文件总大小 - 8
    char wave_format[4];       // "WAVE"

    char fmt_id[4];            // "fmt "
    uint32_t fmt_size;         // fmt块大小（16字节）
    uint16_t audio_format;     // 音频格式（1=PCM）
    uint16_t num_channels;     // 声道数（1=单声道）
    uint32_t sample_rate;      // 采样率（Hz）
    uint32_t byte_rate;        // 字节率 = sample_rate * num_channels * bits_per_sample/8
    uint16_t block_align;      // 块对齐 = num_channels * bits_per_sample/8
    uint16_t bits_per_sample;  // 位深度（16）

    char data_id[4];           // "data"
    uint32_t data_size;        // 音频数据大小
} FMAudio_WavHeader;
#pragma pack(pop)

void FMAudio_WavHeader_init(FMAudio_WavHeader* header);

void FMAudio_SpanInt16_write_wav_to_file(const FMAudio_SpanInt16* audio, FILE* file, const uint32_t sampleRate);

void FMAudio_SpanFloat_write_wav_to_file(const FMAudio_SpanFloat* audio, FILE* file, const uint32_t sampleRate);

#endif//INCLUDE_FMAUDIO_H

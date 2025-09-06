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

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 表示一段连续的16位整数音频样本的视图（span）。
 *
 * 此结构体包含一个指向 FMAudio_Int16 样本数组的指针和该段样本的数量。
 * 适用于在不拥有所有权的情况下传递音频缓冲区的引用。
 *
 * @var FMAudio_SpanInt16::data
 * 指向音频样本数组第一个元素的指针。
 *
 * @var FMAudio_SpanInt16::size
 * 此段中16位音频样本的数量。
 */
typedef struct FMAudio_SpanInt16 {
    FMAudio_Int16* data;
    FMAudio_Size size;
} FMAudio_SpanInt16;

/**
 * @brief 重新初始化 FMAudio_SpanInt16，释放原有内存并根据 size 分配新内存。
 * @param span 指向 FMAudio_SpanInt16 结构体的指针
 */
void FMAudio_SpanInt16_reinit(FMAudio_SpanInt16* span);

/**
 * @brief 可变长度的 16 位整数音频向量，支持动态扩容。
 * @var span 当前数据缓冲区
 * @var count 当前已使用的元素数量
 */
typedef struct FMAudio_VectorInt16 {
    FMAudio_SpanInt16 span;
    FMAudio_Size count;
} FMAudio_VectorInt16;

/**
 * @brief 调整 FMAudio_VectorInt16 的容量，自动分配或释放内存。
 * @param vec 指向 FMAudio_VectorInt16 的指针
 * @param newSize 新的容量
 */
void FMAudio_VectorInt16_resize(FMAudio_VectorInt16* vec, FMAudio_Size newSize);

/**
 * @brief 向 FMAudio_VectorInt16 末尾追加一个元素，必要时自动扩容。
 * @param vec 指向 FMAudio_VectorInt16 的指针
 * @param value 要追加的值
 */
void FMAudio_VectorInt16_append(FMAudio_VectorInt16* vec, FMAudio_Int16 value);

/**
 * @brief 表示一段连续的 float 音频样本的视图（span）。
 * @var data 指向 float 数组的指针
 * @var size 样本数量
 */
typedef struct FMAudio_SpanFloat {
    float* data;
    FMAudio_Size size;
} FMAudio_SpanFloat;

/**
 * @brief 重新初始化 FMAudio_SpanFloat，释放原有内存并根据 size 分配新内存。
 * @param span 指向 FMAudio_SpanFloat 结构体的指针
 */
void FMAudio_SpanFloat_reinit(FMAudio_SpanFloat* span);

/**
 * @brief IQ 采样（16 位整数）结构体，分别存储 I、Q 分量。
 * @var i 指向 I 分量数组
 * @var q 指向 Q 分量数组
 * @var size 样本数量
 */
typedef struct FMAudio_IQSampleInt16 {
    FMAudio_Int16* i;
    FMAudio_Int16* q;
    FMAudio_Size size;
} FMAudio_IQSampleInt16;

/**
 * @brief 重新初始化 IQ 采样（16 位整数），释放原有内存并根据 size 分配新内存。
 * @param span 指向 FMAudio_IQSampleInt16 的指针
 */
void FMAudio_IQSampleInt16_reinit(FMAudio_IQSampleInt16* span);

/**
 * @brief 从文本文件读取 IQ 采样（16 位整数），交替读取 I、Q 分量。
 * @param span 输出的 IQ 采样结构体指针
 * @param file 输入文件指针
 * @return 0 表示成功，非 0 表示失败
 */
int FMAudio_IQSampleInt16_read_from_text_file(FMAudio_IQSampleInt16* span, FILE* file);

/**
 * @brief 从二进制文件读取 IQ 采样（16 位整数），每两个样本依次为 I、Q。
 * @param span 输出的 IQ 采样结构体指针
 * @param file 输入文件指针
 */
void FMAudio_IQSampleInt16_read_from_binary_file(FMAudio_IQSampleInt16* span, FILE* file);

/**
 * @brief IQ 采样（float）结构体，分别存储 I、Q 分量。
 * @var i 指向 I 分量数组
 * @var q 指向 Q 分量数组
 * @var size 样本数量
 */
typedef struct FMAudio_IQSampleFloat {
    float* i;
    float* q;
    FMAudio_Size size;
} FMAudio_IQSampleFloat;

/**
 * @brief 重新初始化 IQ 采样（float），释放原有内存并根据 size 分配新内存。
 * @param span 指向 FMAudio_IQSampleFloat 的指针
 */
void FMAudio_IQSampleFloat_reinit(FMAudio_IQSampleFloat* span);

/**
 * @brief 获取 IQ 采样（float）第 i 个样本的瞬时相位。
 * @param span IQ 采样结构体指针
 * @param i 样本索引
 * @return 相位值（弧度）
 */
float FMAudio_IQSampleFloat_phase_i(const FMAudio_IQSampleFloat* span, FMAudio_Size i);

/**
 * @brief 将 16 位整数音频样本归一化为 float（-1.0 ~ 1.0）。
 * @param value 输入的 16 位整数
 * @return 归一化后的 float
 */
float FMAudio_Int16_normalize_to_float(FMAudio_Int16 value);

/**
 * @brief 将 float（-1.0 ~ 1.0）量化为 16 位整数。
 * @param value 输入的 float
 * @return 量化后的 16 位整数
 */
FMAudio_Int16 FMAudio_quantize_to_int16(float value);

/**
 * @brief 将 FMAudio_SpanInt16 中的所有样本归一化为 float 数组。
 * @param src 输入的 FMAudio_SpanInt16 指针
 * @param dst 输出的 float 数组指针（需预分配空间）
 */
void FMAudio_SpanInt16_normalize_to_float(const FMAudio_SpanInt16* src, float* dst);

/**
 * @brief 将 FMAudio_SpanFloat 中的所有样本量化为 16 位整数数组。
 * @param src 输入的 FMAudio_SpanFloat 指针
 * @param dst 输出的 16 位整数数组指针（需预分配空间）
 */
void FMAudio_SpanFloat_quantize_to_int16(const FMAudio_SpanFloat* src, FMAudio_Int16* dst);

/**
 * @brief 获取 IQ 采样（16 位整数）第 i 个样本的瞬时相位。
 * @param span IQ 采样结构体指针
 * @param i 样本索引
 * @return 相位值（弧度）
 */
float FMAudio_IQSampleInt16_phase_i(const FMAudio_IQSampleInt16* span, FMAudio_Size i);

/**
 * @brief 将 IQ 采样（16 位整数）归一化为 float 数组。
 * @param src 输入的 IQ 采样结构体指针
 * @param i 输出的 I 分量 float 数组（需预分配空间）
 * @param q 输出的 Q 分量 float 数组（需预分配空间）
 */
void FMAudio_IQSampleInt16_normalize_to_float(const FMAudio_IQSampleInt16* src, float* i, float*q);

/**
 * @brief 对相位进行 [-π, π] 区间的包裹处理。
 * @param phase 输入相位
 * @return 包裹后的相位
 */
float FMAudio_unwrap_phase(float phase);

/**
 * @brief 对 IQ 采样（float）进行 FM 解调，输出音频信号。
 * @param src 输入的 IQ 采样结构体指针
 * @param audio 输出的音频 float 数组（需预分配空间，长度等于 src->size）
 */
void FMAudio_IQSampleFloat_demodulate(const FMAudio_IQSampleFloat* src, float* audio);

/**
 * @brief 对 IQ 采样（16 位整数）进行 FM 解调，输出音频信号。
 * @param src 输入的 IQ 采样结构体指针
 * @param audio 输出的音频 float 数组（需预分配空间，长度等于 src->size）
 */
void FMAudio_IQSampleInt16_demodulate(const FMAudio_IQSampleInt16* src, float* audio);

/**
 * @brief FIR 滤波器结构体，包含系数、延迟线缓冲区等信息。
 * @var coefficients 滤波器系数数组
 * @var buffer 延迟线缓冲区（循环缓冲区）
 * @var order 滤波器阶数（系数数量）
 * @var index 当前缓冲区写入位置
 */
typedef struct FMAudio_FIRFilter {
    float* coefficients;
    float* buffer;
    FMAudio_Size order;
    FMAudio_Size index;
} FMAudio_FIRFilter;

/**
 * @brief 低通滤波器设计参数结构体。
 * @var cutoff_frequency 截止频率（Hz）
 * @var sample_rate 采样率（Hz）
 * @var order 滤波器阶数
 * @var window 窗函数（可选）
 */
typedef struct FMAudio_LPFDesignParams {
    float cutoff_frequency;
    float sample_rate;
    FMAudio_Size order;
    float* window;
} FMAudio_LPFDesignParams;

/**
 * @brief 重新初始化 FIR 滤波器，释放原有内存并根据 order 分配新内存。
 * @param filter FIR 滤波器结构体指针
 */
void FMAudio_FIRFilter_reinit(FMAudio_FIRFilter* filter);

/**
 * @brief 对当前缓冲区进行 FIR 卷积计算，返回滤波输出。
 * @param filter FIR 滤波器结构体指针
 * @return 当前输出值
 */
float FMAudio_FIRFilter_convolve(const FMAudio_FIRFilter* filter);

/**
 * @brief 输入一个采样点，进行 FIR 滤波，返回输出。
 * @param filter FIR 滤波器结构体指针
 * @param input 输入采样值
 * @return 滤波输出值
 */
float FMAudio_FIRFilter_process(FMAudio_FIRFilter* filter, float input);

/**
 * @brief 处理缓冲区结构体，包含输入输出数组和长度。
 * @var input 输入 float 数组
 * @var output 输出 float 数组
 * @var size 数组长度
 */
typedef struct FMAudio_ProcessBufferFloat {
    float* input;
    float* output;
    FMAudio_Size size;
} FMAudio_ProcessBufferFloat;

/**
 * @brief 重新初始化处理缓冲区，释放原有内存并根据 size 分配新内存。
 * @param buffer 处理缓冲区结构体指针
 */
void FMAudio_ProcessBufferFloat_reinit(FMAudio_ProcessBufferFloat* buffer);

/**
 * @brief 对输入缓冲区批量进行 FIR 滤波，结果写入输出缓冲区。
 * @param filter FIR 滤波器结构体指针
 * @param buffer 处理缓冲区结构体指针
 */
void FMAudio_FIRFilter_batch_process(FMAudio_FIRFilter* filter, const FMAudio_ProcessBufferFloat* buffer);

/**
 * @brief 重置 FIR 滤波器的延迟线缓冲区。
 * @param filter FIR 滤波器结构体指针
 */
void FMAudio_FIRFilter_reset(FMAudio_FIRFilter* filter);

/**
 * @brief 生成汉宁窗函数，结果存入 params->window。
 * @param params 低通滤波器设计参数结构体指针
 */
void FMAudio_LPFDesignParams_gen_hann_window(FMAudio_LPFDesignParams* params);

/**
 * @brief 根据设计参数生成低通 FIR 滤波器系数。
 * @param params 低通滤波器设计参数结构体指针
 * @param filter 输出的 FIR 滤波器结构体指针
 * @return 0 表示成功，非 0 表示失败
 */
int FMAudio_LPFDesignParams_design(const FMAudio_LPFDesignParams* params, FMAudio_FIRFilter* filter);

/**
 * @brief 初始化默认低通 FIR 滤波器（15kHz 截止）。
 * @param filter FIR 滤波器结构体指针
 * @param sampleRate 采样率
 * @param order 滤波器阶数
 * @return 0 表示成功，非 0 表示失败
 */
int FMAudio_default_filter_init(FMAudio_FIRFilter* filter, float sampleRate, FMAudio_Size order);

/**
 * @brief WAV 文件头结构体，支持 16 位单声道 PCM。
 */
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

/**
 * @brief 初始化 WAV 文件头结构体，填充标准字段。
 * @param header WAV 文件头结构体指针
 */
void FMAudio_WavHeader_init(FMAudio_WavHeader* header);

/**
 * @brief 将 16 位整数音频数据写入 WAV 文件。
 * @param audio 输入音频数据
 * @param file 输出文件指针
 * @param sampleRate 采样率
 */
void FMAudio_SpanInt16_write_wav_to_file(const FMAudio_SpanInt16* audio, FILE* file, uint32_t sampleRate);

/**
 * @brief 将 float 音频数据量化为 16 位整数并写入 WAV 文件。
 * @param audio 输入音频数据
 * @param file 输出文件指针
 * @param sampleRate 采样率
 */
void FMAudio_SpanFloat_write_wav_to_file(const FMAudio_SpanFloat* audio, FILE* file, uint32_t sampleRate);

#ifdef __cplusplus
    }
#endif

#endif//INCLUDE_FMAUDIO_H

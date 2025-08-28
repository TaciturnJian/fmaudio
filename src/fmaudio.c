#include <malloc.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include <fmaudio.h>

void FMAudio_SpanInt16_reinit(FMAudio_SpanInt16 *span) {
    free(span->data);
    span->data = NULL;

    if (span->size == 0) return;
    span->data = (FMAudio_Int16*)malloc(span->size * sizeof(FMAudio_Int16));
}

void FMAudio_VectorInt16_resize(FMAudio_VectorInt16 *vec, const FMAudio_Size newSize) {
    if (newSize == vec->span.size) return;

    if (newSize == 0) {
        vec->span.size = 0;
        FMAudio_SpanInt16_reinit(&vec->span);
        return;
    }

    if (vec->span.size == 0) {
        vec->span.size = newSize;
        FMAudio_SpanInt16_reinit(&vec->span);
        return;
    }

    FMAudio_SpanInt16 new_span = {.size = newSize};
    FMAudio_SpanInt16_reinit(&new_span);

    const FMAudio_Size copy_size = min(newSize, vec->span.size);
    memcpy(new_span.data, vec->span.data, copy_size * sizeof(FMAudio_Int16));
    free(vec->span.data);
    vec->span.data = new_span.data;
    vec->span.size = new_span.size;
    vec->count = copy_size;
}

void FMAudio_VectorInt16_append(FMAudio_VectorInt16 *vec, const FMAudio_Int16 value) {
    if (vec->count >= vec->span.size) {
        if (vec->span.size == 0) {
            vec->span.size = 1;
            FMAudio_SpanInt16_reinit(&vec->span);
        }
        else {
            FMAudio_VectorInt16_resize(vec, vec->span.size * 2);
        }
    }
    vec->span.data[vec->count] = value;
    vec->count++;
}

void FMAudio_SpanFloat_reinit(FMAudio_SpanFloat *span) {
    free(span->data);
    span->data = NULL;

    if (span->size == 0) return;
    span->data = (float*)malloc(span->size * sizeof(float));
}

void FMAudio_IQSampleInt16_reinit(FMAudio_IQSampleInt16 *span) {
    free(span->i);
    free(span->q);
    span->i = NULL;
    span->q = NULL;
    if (span->size == 0) return;
    span->i = (FMAudio_Int16*)malloc(span->size * sizeof(FMAudio_Int16));
    span->q = (FMAudio_Int16*)malloc(span->size * sizeof(FMAudio_Int16));
}

int FMAudio_IQSampleInt16_read_from_text_file(FMAudio_IQSampleInt16 *span, FILE *file) {
    FMAudio_VectorInt16 vec_i = {};
    FMAudio_VectorInt16 vec_q = {};
    bool current_read_i = true;

    int error = 0;
    while (!feof(file)) {
        FMAudio_Int16 value = 0;
        if (fscanf(file, "%hd", &value) != 1) break;
        if (current_read_i) {
            FMAudio_VectorInt16_append(&vec_i, value);
            printf("[info] read I: %hd\n", value);
        }
        else {
            FMAudio_VectorInt16_append(&vec_q, value);
            printf("[info] read Q: %hd\n", value);
        }
        current_read_i = !current_read_i;
    }

    if (vec_i.count != vec_q.count) {
        error = -1;
    }

    if (error != 0) {
        vec_i.span.size = 0;
        vec_q.span.size = 0;
        FMAudio_SpanInt16_reinit(&vec_i.span);
        FMAudio_SpanInt16_reinit(&vec_q.span);
        return error;
    }

    span->size = vec_i.count;

    if (vec_i.count == vec_i.span.size) {
        span->i = vec_i.span.data;
    }
    else {
        span->i = (FMAudio_Int16*)malloc(span->size * sizeof(FMAudio_Int16));
        memcpy(span->i, vec_i.span.data, span->size * sizeof(FMAudio_Int16));
        vec_i.span.size = 0;
        FMAudio_SpanInt16_reinit(&vec_i.span);
    }

    if (vec_q.count == vec_q.span.size) {
        span->q = vec_q.span.data;
    }
    else {
        span->q = (FMAudio_Int16*)malloc(span->size * sizeof(FMAudio_Int16));
        memcpy(span->q, vec_q.span.data, span->size * sizeof(FMAudio_Int16));
        vec_q.span.size = 0;
        FMAudio_SpanInt16_reinit(&vec_q.span);
    }

    return 0;
}

void FMAudio_IQSampleInt16_read_from_binary_file(FMAudio_IQSampleInt16 *span, FILE *file) {
    FMAudio_VectorInt16 vec_i = {};
    FMAudio_VectorInt16 vec_q = {};
    FMAudio_Int16 buffer[2] = {0};

    do {
        if (fread(buffer, sizeof(FMAudio_Int16), 2, file) != 2) break;
        FMAudio_VectorInt16_append(&vec_i, buffer[0]);
        FMAudio_VectorInt16_append(&vec_q, buffer[1]);
        printf("[info] read I: %hd, Q: %hd\n", buffer[0], buffer[1]);
    } while (!feof(file));
    span->size = vec_i.count;

    if (vec_i.count == vec_i.span.size) {
        span->i = vec_i.span.data;
    }
    else {
        span->i = (FMAudio_Int16*)malloc(span->size * sizeof(FMAudio_Int16));
        memcpy(span->i, vec_i.span.data, span->size * sizeof(FMAudio_Int16));
        vec_i.span.size = 0;
        FMAudio_SpanInt16_reinit(&vec_i.span);
    }

    if (vec_q.count == vec_q.span.size) {
        span->q = vec_q.span.data;
    }
    else {
        span->q = (FMAudio_Int16*)malloc(span->size * sizeof(FMAudio_Int16));
        memcpy(span->q, vec_q.span.data, span->size * sizeof(FMAudio_Int16));
        vec_q.span.size = 0;
        FMAudio_SpanInt16_reinit(&vec_q.span);
    }
}

void FMAudio_IQSampleFloat_reinit(FMAudio_IQSampleFloat *span) {
    free(span->i);
    free(span->q);
    span->i = NULL;
    span->q = NULL;
    if (span->size == 0) return;
    span->i = (float*)malloc(span->size * sizeof(float));
    span->q = (float*)malloc(span->size * sizeof(float));
}

float FMAudio_IQSampleFloat_phase_i(const FMAudio_IQSampleFloat *span, FMAudio_Size i) {
    return atan2f(span->q[i], span->i[i]);
}

float FMAudio_Int16_normalize_to_float(const FMAudio_Int16 value) {
    return (float)value / 32768.0f;
}

FMAudio_Int16 FMAudio_quantitate_to_int16(const float value) {
    if (value >= 1.0f) return 32767;
    if (value <= -1.0f) return -32768;
    return (FMAudio_Int16)(value * 32768.0f);
}

void FMAudio_SpanInt16_normalize_to_float(const FMAudio_SpanInt16 *src, float *dst) {
    for (FMAudio_Size i = 0; i < src->size; i++) {
        dst[i] = FMAudio_Int16_normalize_to_float(src->data[i]);
    }
}

void FMAudio_SpanFloat_quantitate_to_int16(const FMAudio_SpanFloat *src, FMAudio_Int16 *dst) {
    for (FMAudio_Size i = 0; i < src->size; i++)
        dst[i] = FMAudio_quantitate_to_int16(src->data[i]);
}

float FMAudio_IQSampleInt16_phase_i(const FMAudio_IQSampleInt16 *span, FMAudio_Size i) {
    return atan2f(FMAudio_Int16_normalize_to_float(span->q[i]), FMAudio_Int16_normalize_to_float(span->i[i]));
}

void FMAudio_IQSampleInt16_normalize_to_float(const FMAudio_IQSampleInt16 *src, float *i, float *q) {
    for (FMAudio_Size n = 0; n < src->size; n++) {
        i[n] = FMAudio_Int16_normalize_to_float(src->i[n]);
        q[n] = FMAudio_Int16_normalize_to_float(src->q[n]);
    }
}

float FMAudio_unwrap_phase(const float phase) {
    if (phase > FMAudio_PI_F) {
        return phase - 2.0f * FMAudio_PI_F;
    }
    if (phase < -FMAudio_PI_F) {
        return phase + 2.0f * FMAudio_PI_F;
    }
    return phase;
}

void FMAudio_IQSampleFloat_demodulate(const FMAudio_IQSampleFloat *src, float *audio) {
    if (src->size == 0) return;
    if (src->size == 1) {
        audio[0] = 0.0f;
        return;
    }

    float prev_i = src->i[0];
    float prev_q = src->q[0];
    audio[0] = 0.0f;

    for (size_t n = 1; n < src->size; n++) {
        float current_i = src->i[n];
        float current_q = src->q[n];

        // 复数除法: current / prev = (current * conj(prev)) / |prev|²
        // 相位差 = arg(current / prev) = arg(current) - arg(prev)

        float denominator = prev_i * prev_i + prev_q * prev_q;

        if (denominator < 1e-9f) {
            // 避免除以零
            audio[n] = 0.0f;
        } else {
            // 计算 (current * conj(prev)) 的虚部
            // Im(current * conj(prev)) = current_i * prev_q - current_q * prev_i
            float imag_part = current_i * prev_q - current_q * prev_i;

            // 相位差 ≈ arctan(Im/Re) ≈ Im/Re (当相位差小时)
            // 但这里我们直接使用：Δφ ≈ Im / |prev|²
            audio[n] = imag_part / denominator;
        }

        prev_i = current_i;
        prev_q = current_q;
    }

}

void FMAudio_IQSampleInt16_demodulate(const FMAudio_IQSampleInt16 *src, float *audio) {
    if (src->size == 0) return;
    if (src->size == 1) {
        audio[0] = 0.0f;
        return;
    }

    FMAudio_IQSampleFloat iqsf = {.size = src->size};
    FMAudio_IQSampleFloat_reinit(&iqsf);
    FMAudio_IQSampleInt16_normalize_to_float(src, iqsf.i, iqsf.q);
    FMAudio_IQSampleFloat_demodulate(&iqsf, audio);
    iqsf.size = 0;
    FMAudio_IQSampleFloat_reinit(&iqsf);
}

void FMAudio_FIRFilter_reinit(FMAudio_FIRFilter *filter) {
    free(filter->coefficients);
    free(filter->buffer);
    filter->coefficients = NULL;
    filter->buffer = NULL;
    filter->index = 0;
    if (filter->order == 0) return;
    filter->coefficients = (float*)malloc(filter->order * sizeof(float));
    filter->buffer = (float*)calloc(filter->order, sizeof(float));
}

float FMAudio_FIRFilter_convolve(const FMAudio_FIRFilter *filter) {
    float output = 0.0f;
    for (FMAudio_Size n = 0; n < filter->order; n++) {
        const FMAudio_Size buf_index = (filter->index + filter->order - n) % filter->order;
        output += filter->coefficients[n] * filter->buffer[buf_index];
    }
    return output;
}

float FMAudio_FIRFilter_process(FMAudio_FIRFilter *filter, float input) {
    filter->buffer[filter->index] = input;
    const float output = FMAudio_FIRFilter_convolve(filter);
    filter->index = (filter->index + 1) % filter->order;
    return output;
}

void FMAudio_ProcessBufferFloat_reinit(FMAudio_ProcessBufferFloat *buffer) {
    free(buffer->input);
    free(buffer->output);
    buffer->input = NULL;
    buffer->output = NULL;
    if (buffer->size == 0) return;
    buffer->input = (float*)malloc(buffer->size * sizeof(float));
    buffer->output = (float*)malloc(buffer->size * sizeof(float));
}

void FMAudio_FIRFilter_batch_process(FMAudio_FIRFilter *filter, const FMAudio_ProcessBufferFloat *buffer) {
    for (FMAudio_Size n = 0; n < buffer->size; n++) {
        buffer->output[n] = FMAudio_FIRFilter_process(filter, buffer->input[n]);
    }

}

void FMAudio_FIRFilter_reset(FMAudio_FIRFilter *filter) {
    if (filter->buffer) {
        for (FMAudio_Size n = 0; n < filter->order; n++) {
            filter->buffer[n] = 0.0f;
        }
    }
    filter->index = 0;
}

void FMAudio_LPFDesignParams_gen_hann_window(FMAudio_LPFDesignParams *params) {
    free(params->window);
    params->window = NULL;
    if (params->order == 0) return;
    params->window = (float*)malloc(params->order * sizeof(float));
    const float M = (float)(params->order - 1);
    for (FMAudio_Size n = 0; n < params->order; n++) {
        params->window[n] = 0.5f - 0.5f * cosf(2.0f * FMAudio_PI_F * (float)n / M);
    }
}

int FMAudio_LPFDesignParams_design(const FMAudio_LPFDesignParams *params, FMAudio_FIRFilter *filter) {
    if (params->order == 0) return 0;

    const float fc = params->cutoff_frequency;
    const float fs = params->sample_rate;
    const float half_fs = fs / 2.0f;
    const FMAudio_Size N = params->order;

    // 检查截止频率和采样率，截止频率不能超过采样率的一半
    if (fc > half_fs) return -1;

    const float normalized_fc = fc / fs;
    for (long n = 0; n < N; n++) {
        const long m = n - (N - 1) / 2;

        if (m == 0) {
            // 中心点：h(0) = 2fc/fs
            filter->coefficients[n] = 2.0f * normalized_fc;
        } else {
            // sinc函数：h(n) = sin(2πfc·m) / (π·m)
            filter->coefficients[n] = sinf(2.0f * FMAudio_PI_F * normalized_fc * (float)m) / (FMAudio_PI_F * (float)m);
        }

        // 应用汉宁窗（可选，提高频响特性）
        if (params->window) {
            filter->coefficients[n] *= params->window[n];
        } else {
            const float window_value = 0.5f - 0.5f * cosf(2.0f * FMAudio_PI_F * (float)n / (float)(N - 1));
            filter->coefficients[n] *= window_value;
        }
    }

    return 0;
}

int FMAudio_default_filter_init(FMAudio_FIRFilter *filter, const float sampleRate, const FMAudio_Size order) {
    filter->order = order;
    FMAudio_FIRFilter_reinit(filter);

    FMAudio_LPFDesignParams params;
    params.cutoff_frequency = 15000.0f;
    params.sample_rate = sampleRate;
    params.order = order;
    params.window = NULL;

    return FMAudio_LPFDesignParams_design(&params, filter);
}

void FMAudio_WavHeader_init(FMAudio_WavHeader *header) {
    memcpy(header->riff_id, "RIFF", 4);
    header->riff_size = header->data_size + sizeof(FMAudio_WavHeader) - 8;
    memcpy(header->wave_format, "WAVE", 4);

    memcpy(header->fmt_id, "fmt ", 4);
    header->fmt_size = 16;
    header->audio_format = 1; // PCM
    header->byte_rate = header->sample_rate * header->num_channels * header->bits_per_sample / 8;
    header->block_align = header->num_channels * header->bits_per_sample / 8;

    memcpy(header->data_id, "data", 4);
}

void FMAudio_SpanInt16_write_wav_to_file(const FMAudio_SpanInt16 *audio, FILE *file, const uint32_t sampleRate) {
    if (!file || !audio || audio->size == 0) return;

    FMAudio_WavHeader header;
    header.sample_rate = sampleRate;
    header.num_channels = 1;
    header.bits_per_sample = 16;
    header.data_size = audio->size * sizeof(FMAudio_Int16);
    FMAudio_WavHeader_init(&header);

    fwrite(&header, sizeof(FMAudio_WavHeader), 1, file);
    fwrite(audio->data, sizeof(FMAudio_Int16), audio->size, file);
}

void FMAudio_SpanFloat_write_wav_to_file(const FMAudio_SpanFloat *audio, FILE *file, const uint32_t sampleRate) {
    if (!file || !audio || audio->size == 0) return;

    FMAudio_WavHeader header;
    header.sample_rate = sampleRate;
    header.num_channels = 1;
    header.bits_per_sample = 16;
    header.data_size = audio->size * sizeof(FMAudio_Int16);
    FMAudio_WavHeader_init(&header);

    fwrite(&header, sizeof(FMAudio_WavHeader), 1, file);

    FMAudio_SpanInt16 audio_int16 = {.size = audio->size};
    FMAudio_SpanInt16_reinit(&audio_int16);
    FMAudio_SpanFloat_quantitate_to_int16(audio, audio_int16.data);
    fwrite(audio_int16.data, sizeof(FMAudio_Int16), audio_int16.size, file);
    audio_int16.size = 0;
    FMAudio_SpanInt16_reinit(&audio_int16);
}

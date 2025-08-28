#include <stdbool.h>

#include <fmaudio.h>


int main() {
    const char use_text = false;

    FMAudio_IQSampleInt16 iqs = {};
    if (use_text) {
        const char* signal_filename = "iq_signals.txt";
        FILE* signal_file = fopen(signal_filename, "r");
        printf("[info] reading IQ samples from %s\n", signal_filename);
        FMAudio_IQSampleInt16_read_from_text_file(&iqs, signal_file);
        printf("[info] read %u IQ samples\n", iqs.size);
        fclose(signal_file);
    }
    else {
        const char* binary_filename = "test_iq_tones.bin";
        FILE* signal_file = fopen(binary_filename, "rb");
        printf("[info] reading IQ samples from %s\n", binary_filename);
        FMAudio_IQSampleInt16_read_from_binary_file(&iqs, signal_file);
        printf("[info] read %u IQ samples\n", iqs.size);
        fclose(signal_file);
    }

    FMAudio_ProcessBufferFloat process_buffer = {.size = iqs.size };
    FMAudio_ProcessBufferFloat_reinit(&process_buffer);

    {
        FMAudio_IQSampleInt16_demodulate(&iqs, process_buffer.input);
        iqs.size = 0;
        FMAudio_IQSampleInt16_reinit(&iqs);
    }

    FMAudio_FIRFilter filter = {};
    FMAudio_default_filter_init(&filter, 48000.0f, 63);
    FMAudio_FIRFilter_batch_process(&filter, &process_buffer);

    {
        const FMAudio_SpanFloat audio_float = {.data = process_buffer.input, .size = process_buffer.size};
        const char *wav_filename = "demodulated.wav";
        FILE *wav_file = fopen(wav_filename, "wb");
        FMAudio_SpanFloat_write_wav_to_file(&audio_float, wav_file, 48000);
        fclose(wav_file);
    }
    {
        const FMAudio_SpanFloat audio_float = {.data = process_buffer.output, .size = process_buffer.size};
        const char *wav_filename = "filtered.wav";
        FILE *wav_file = fopen(wav_filename, "wb");
        FMAudio_SpanFloat_write_wav_to_file(&audio_float, wav_file, 48000);
        fclose(wav_file);
    }

    process_buffer.size = 0;
    FMAudio_ProcessBufferFloat_reinit(&process_buffer);

    return 0;
}


import numpy as np
import matplotlib.pyplot as plt
from scipy import signal
import wave
import struct

class FM_IQ_Generator:
    def __init__(self, sample_rate=250000, duration=2.0, carrier_freq=10000):
        """
        初始化FM IQ信号生成器

        参数:
        sample_rate: 采样率 (Hz)，默认250kHz
        duration: 信号时长 (秒)，默认2秒
        carrier_freq: 载波频率 (Hz)，默认10kHz
        """
        self.sample_rate = sample_rate
        self.duration = duration
        self.carrier_freq = carrier_freq
        self.num_samples = int(sample_rate * duration)
        self.time = np.linspace(0, duration, self.num_samples, endpoint=False)

    def generate_test_tones(self):
        """生成测试音调信号"""
        print("生成测试音调...")

        # 生成多个测试音调
        audio_signal = np.zeros(self.num_samples)

        # 分段生成不同频率
        segments = 4
        seg_len = self.num_samples // segments

        frequencies = [500, 1000, 2000, 500]  # Hz
        amplitudes = [1.8, 2.0, 1.6, 1.9]     # 幅度

        for i in range(segments):
            start = i * seg_len
            end = (i + 1) * seg_len
            freq = frequencies[i]
            amp = amplitudes[i]

            segment_time = self.time[start:end] - self.time[start]
            audio_signal[start:end] = amp * np.sin(2 * np.pi * freq * segment_time)

        return audio_signal

    def generate_from_wav(self, wav_file):
        """从WAV文件生成音频信号"""
        print(f"从WAV文件加载: {wav_file}")

        try:
            with wave.open(wav_file, 'rb') as wav:
                # 获取WAV文件参数
                n_channels = wav.getnchannels()
                sampwidth = wav.getsampwidth()
                framerate = wav.getframerate()
                n_frames = wav.getnframes()

                print(f"WAV文件信息: {n_channels}声道, {sampwidth}字节/样本, {framerate}Hz")

                # 读取音频数据
                frames = wav.readframes(n_frames)

                # 转换为numpy数组
                if sampwidth == 2:
                    audio_data = np.frombuffer(frames, dtype=np.int16)
                elif sampwidth == 1:
                    audio_data = np.frombuffer(frames, dtype=np.uint8) - 128
                else:
                    raise ValueError("不支持的采样宽度")

                # 如果是立体声，取左声道
                if n_channels == 2:
                    audio_data = audio_data[::2]

                # 归一化到[-1, 1]
                audio_data = audio_data.astype(np.float32) / 32768.0

                # 重采样到目标采样率
                if framerate != self.sample_rate:
                    audio_data = signal.resample(audio_data, self.num_samples)
                else:
                    # 截断或填充到目标长度
                    if len(audio_data) > self.num_samples:
                        audio_data = audio_data[:self.num_samples]
                    else:
                        audio_data = np.pad(audio_data, (0, self.num_samples - len(audio_data)))

                return audio_data

        except Exception as e:
            print(f"读取WAV文件失败: {e}")
            return self.generate_test_tones()

    def fm_modulate(self, audio_signal, modulation_index=75.0):
        """
        FM调制生成IQ信号

        参数:
        audio_signal: 音频信号
        modulation_index: 调制指数，控制频率偏移量
        """
        print("进行FM调制...")

        # 计算相位积分（FM调制的核心）
        # 频率偏移 = modulation_index * audio_signal
        frequency_deviation = modulation_index * audio_signal

        # 积分得到相位
        phase_integral = 2 * np.pi * np.cumsum(frequency_deviation) / self.sample_rate

        # 加上载波相位
        carrier_phase = 2 * np.pi * self.carrier_freq * self.time
        total_phase = carrier_phase + phase_integral

        # 生成IQ信号
        i_signal = np.cos(total_phase)
        q_signal = np.sin(total_phase)

        return i_signal, q_signal

    def add_noise(self, i_signal, q_signal, snr_db=30):
        """添加高斯白噪声"""
        print(f"添加噪声 (SNR={snr_db}dB)...")

        # 计算信号功率
        signal_power = np.mean(i_signal**2 + q_signal**2) / 2

        # 计算噪声功率
        noise_power = signal_power / (10 ** (snr_db / 10))

        # 生成噪声
        noise_i = np.random.normal(0, np.sqrt(noise_power), self.num_samples)
        noise_q = np.random.normal(0, np.sqrt(noise_power), self.num_samples)

        # 添加噪声
        i_noisy = i_signal + noise_i
        q_noisy = q_signal + noise_q

        return i_noisy, q_noisy

    def quantize_to_int16(self, signal_data):
        """量化为16位整数"""
        return np.int16(signal_data * 32767)

    def save_iq_binary(self, i_signal, q_signal, filename):
        """保存IQ信号为二进制文件"""
        print(f"保存IQ信号到: {filename}")

        # 量化为16位整数
        i_int16 = self.quantize_to_int16(i_signal)
        q_int16 = self.quantize_to_int16(q_signal)

        # 交错存储I和Q样本
        interleaved = np.empty(2 * len(i_int16), dtype=np.int16)
        interleaved[0::2] = i_int16
        interleaved[1::2] = q_int16

        # 保存为二进制文件
        with open(filename, 'wb') as f:
            interleaved.tofile(f)

        print(f"文件已保存: {filename}")
        print(f"样本数量: {len(i_int16)} (每个通道)")
        print(f"文件大小: {len(interleaved) * 2} 字节")

    def plot_signals(self, audio_signal, i_signal, q_signal, show_plots=True):
        """绘制信号图形"""
        if not show_plots:
            return

        plt.figure(figsize=(12, 10))

        # 音频信号
        plt.subplot(3, 1, 1)
        plt.plot(self.time[:1000], audio_signal[:1000])
        plt.title('音频信号 (前1000个样本)')
        plt.xlabel('时间 (秒)')
        plt.ylabel('幅度')
        plt.grid(True)

        # I信号
        plt.subplot(3, 1, 2)
        plt.plot(self.time[:1000], i_signal[:1000])
        plt.title('I信号 (前1000个样本)')
        plt.xlabel('时间 (秒)')
        plt.ylabel('幅度')
        plt.grid(True)

        # Q信号
        plt.subplot(3, 1, 3)
        plt.plot(self.time[:1000], q_signal[:1000])
        plt.title('Q信号 (前1000个样本)')
        plt.xlabel('时间 (秒)')
        plt.ylabel('幅度')
        plt.grid(True)

        plt.tight_layout()
        plt.savefig('fm_iq_signals.png', dpi=300, bbox_inches='tight')
        plt.show()

        # 频谱分析
        plt.figure(figsize=(12, 8))

        # IQ信号频谱
        iq_complex = i_signal + 1j * q_signal
        fft_iq = np.fft.fft(iq_complex)
        freqs = np.fft.fftfreq(len(fft_iq), 1/self.sample_rate)

        plt.plot(freqs[:len(freqs)//2], 20 * np.log10(np.abs(fft_iq[:len(fft_iq)//2])))
        plt.title('IQ信号频谱')
        plt.xlabel('频率 (Hz)')
        plt.ylabel('幅度 (dB)')
        plt.grid(True)
        plt.xlim(0, self.sample_rate/2)

        plt.tight_layout()
        plt.savefig('fm_iq_spectrum.png', dpi=300, bbox_inches='tight')
        plt.show()

def generate_test_iq_signal(output_file="test_iq_data.bin",
                            sample_rate=250000,
                            duration=5.0,
                            use_wav=False,
                            wav_file=None,
                            add_noise=True,
                            snr_db=30,
                            show_plots=True):
    """
    生成测试用的FM IQ信号

    参数:
    output_file: 输出文件名
    sample_rate: 采样率 (Hz)
    duration: 信号时长 (秒)
    use_wav: 是否使用WAV文件作为音频源
    wav_file: WAV文件路径
    add_noise: 是否添加噪声
    snr_db: 信噪比 (dB)
    show_plots: 是否显示图形
    """

    print("=" * 50)
    print("FM IQ信号生成器")
    print("=" * 50)
    print(f"采样率: {sample_rate} Hz")
    print(f"时长: {duration} 秒")
    print(f"总样本数: {int(sample_rate * duration)}")
    print("=" * 50)

    # 创建生成器实例
    generator = FM_IQ_Generator(sample_rate, duration)

    # 生成音频信号
    if use_wav and wav_file:
        audio_signal = generator.generate_from_wav(wav_file)
    else:
        audio_signal = generator.generate_test_tones()

    # FM调制生成IQ信号
    i_signal, q_signal = generator.fm_modulate(audio_signal)

    # 添加噪声
    if add_noise:
        i_signal, q_signal = generator.add_noise(i_signal, q_signal, snr_db)

    # 绘制信号图形
    generator.plot_signals(audio_signal, i_signal, q_signal, show_plots)

    # 保存为二进制文件
    generator.save_iq_binary(i_signal, q_signal, output_file)

    # 同时保存音频信号用于验证
    audio_int16 = generator.quantize_to_int16(audio_signal)
    with open("original_audio.bin", 'wb') as f:
        audio_int16.tofile(f)

    print("生成完成!")
    return i_signal, q_signal, audio_signal

# 使用示例
if __name__ == "__main__":
    # 示例1: 生成测试音调
    print("示例1: 生成测试音调信号")
    i_signal, q_signal, audio_signal = generate_test_iq_signal(
        output_file="test_iq_tones.bin",
        sample_rate=48000,
        duration=3.0,
        use_wav=False,
        add_noise=False,
        snr_db=35,
        show_plots=True
    )

    # 示例2: 从WAV文件生成（如果有WAV文件）
    # print("\n示例2: 从WAV文件生成")
    # i_signal, q_signal, audio_signal = generate_test_iq_signal(
    #     output_file="test_iq_music.bin",
    #     sample_rate=250000,
    #     duration=5.0,
    #     use_wav=True,
    #     wav_file="test_music.wav",  # 替换为你的WAV文件路径
    #     add_noise=True,
    #     snr_db=30,
    #     show_plots=True
    # )

    # 示例3: 生成干净的信号（无噪声）
    #print("\n示例3: 生成干净信号（无噪声）")
    #i_signal, q_signal, audio_signal = generate_test_iq_signal(
    #    output_file="test_iq_clean.bin",
    #    sample_rate=250000,
    #    duration=2.0,
    #    use_wav=False,
    #    add_noise=False,
    #    show_plots=False
    #)
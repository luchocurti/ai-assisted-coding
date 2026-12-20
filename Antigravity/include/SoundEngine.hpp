#pragma once

#include <SDL.h>
#include <mutex>
#include <vector>

/**
 * @brief Procedural retro sound synthesizer built on top of SDL2 Audio.
 *
 * Generates simple chiptune waveforms (square, triangle, noise) without
 * requiring external WAV/OGG files or SDL2_mixer. Fails gracefully if no
 * audio device is available.
 */
class SoundEngine {
public:
    SoundEngine();
    ~SoundEngine();

    SoundEngine(const SoundEngine&) = delete;
    SoundEngine& operator=(const SoundEngine&) = delete;

    /**
     * @brief Initializes SDL audio subsystem and opens an audio output device.
     * @return true if audio device opened successfully, false otherwise (game continues silently).
     */
    bool init();

    /**
     * @brief Closes the audio device cleanly.
     */
    void shutdown();

    void playShoot();
    void playHit();
    void playExplosion();
    void playPowerUp();
    void playStart();
    void playGameOver();

    void setMuted(bool muted);
    void toggleMute();
    bool isMuted() const;
    bool isAvailable() const;

private:
    enum class Waveform {
        Square,
        Triangle,
        Noise
    };

    struct Voice {
        Waveform waveform;
        float freqStart;
        float freqEnd;
        float duration;
        float elapsed;
        float phase;
        float volume;
    };

    static void audioCallback(void* userdata, Uint8* stream, int len);
    void mixAudio(float* outBuffer, int numSamples);
    void addVoice(Waveform waveform, float freqStart, float freqEnd, float duration, float volume);

    SDL_AudioDeviceID m_deviceId = 0;
    int m_sampleRate = 44100;
    bool m_available = false;
    bool m_muted = false;

    mutable std::mutex m_mutex;
    std::vector<Voice> m_voices;
    uint32_t m_rngState = 0x12345678u;
};

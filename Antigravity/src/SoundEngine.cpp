#include "SoundEngine.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

SoundEngine::SoundEngine() = default;

SoundEngine::~SoundEngine() {
    shutdown();
}

bool SoundEngine::init() {
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        m_available = false;
        return false;
    }

    SDL_AudioSpec desired{};
    desired.freq = m_sampleRate;
    desired.format = AUDIO_F32SYS;
    desired.channels = 1;
    desired.samples = 512;
    desired.callback = &SoundEngine::audioCallback;
    desired.userdata = this;

    SDL_AudioSpec obtained{};
    m_deviceId = SDL_OpenAudioDevice(nullptr, 0, &desired, &obtained, 0);
    if (m_deviceId == 0) {
        m_available = false;
        return false;
    }

    m_sampleRate = obtained.freq > 0 ? obtained.freq : 44100;
    m_available = true;
    SDL_PauseAudioDevice(m_deviceId, 0);
    return true;
}

void SoundEngine::shutdown() {
    if (m_deviceId != 0) {
        SDL_PauseAudioDevice(m_deviceId, 1);
        SDL_CloseAudioDevice(m_deviceId);
        m_deviceId = 0;
    }
    if (m_available) {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        m_available = false;
    }
    std::lock_guard<std::mutex> lock(m_mutex);
    m_voices.clear();
}

void SoundEngine::playShoot() {
    addVoice(Waveform::Square, 880.0f, 260.0f, 0.08f, 0.14f);
}

void SoundEngine::playHit() {
    addVoice(Waveform::Triangle, 320.0f, 140.0f, 0.07f, 0.18f);
}

void SoundEngine::playExplosion() {
    addVoice(Waveform::Noise, 240.0f, 60.0f, 0.24f, 0.22f);
}

void SoundEngine::playPowerUp() {
    addVoice(Waveform::Square, 523.25f, 1046.5f, 0.18f, 0.16f);
}

void SoundEngine::playStart() {
    addVoice(Waveform::Triangle, 440.0f, 880.0f, 0.22f, 0.18f);
}

void SoundEngine::playGameOver() {
    addVoice(Waveform::Square, 360.0f, 95.0f, 0.45f, 0.20f);
}

void SoundEngine::setMuted(bool muted) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_muted = muted;
}

void SoundEngine::toggleMute() {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_muted = !m_muted;
}

bool SoundEngine::isMuted() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_muted;
}

bool SoundEngine::isAvailable() const {
    return m_available;
}

void SoundEngine::addVoice(Waveform waveform,
                           float freqStart,
                           float freqEnd,
                           float duration,
                           float volume) {
    if (!m_available) {
        return;
    }

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_muted || m_voices.size() >= 16) {
        return;
    }

    m_voices.push_back(Voice{
        waveform,
        freqStart,
        freqEnd,
        duration,
        0.0f,
        0.0f,
        volume
    });
}

void SoundEngine::audioCallback(void* userdata, Uint8* stream, int len) {
    auto* engine = static_cast<SoundEngine*>(userdata);
    auto* outBuffer = reinterpret_cast<float*>(stream);
    const int numSamples = len / static_cast<int>(sizeof(float));
    std::memset(stream, 0, static_cast<size_t>(len));
    if (engine) {
        engine->mixAudio(outBuffer, numSamples);
    }
}

void SoundEngine::mixAudio(float* outBuffer, int numSamples) {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_muted || m_voices.empty()) {
        return;
    }

    const float dt = 1.0f / static_cast<float>(m_sampleRate);

    for (int i = 0; i < numSamples; ++i) {
        float mixed = 0.0f;

        for (auto& voice : m_voices) {
            if (voice.elapsed >= voice.duration) {
                continue;
            }

            const float progress = voice.elapsed / voice.duration;
            const float freq = voice.freqStart + (voice.freqEnd - voice.freqStart) * progress;
            const float envelope = 1.0f - progress;

            float sample = 0.0f;
            switch (voice.waveform) {
                case Waveform::Square:
                    sample = (voice.phase < 0.5f) ? 1.0f : -1.0f;
                    break;
                case Waveform::Triangle:
                    sample = 1.0f - 4.0f * std::fabs(voice.phase - 0.5f);
                    break;
                case Waveform::Noise:
                    // Simple xorshift PRNG for crisp retro noise bursts
                    m_rngState ^= m_rngState << 13;
                    m_rngState ^= m_rngState >> 17;
                    m_rngState ^= m_rngState << 5;
                    sample = (static_cast<float>(m_rngState & 0xFFFFu) / 32767.5f) - 1.0f;
                    break;
            }

            mixed += sample * voice.volume * envelope;

            voice.phase += freq * dt;
            if (voice.phase >= 1.0f) {
                voice.phase -= std::floor(voice.phase);
            }
            voice.elapsed += dt;
        }

        outBuffer[i] = std::clamp(mixed, -0.8f, 0.8f);
    }

    m_voices.erase(
        std::remove_if(m_voices.begin(), m_voices.end(),
                       [](const Voice& v) { return v.elapsed >= v.duration; }),
        m_voices.end());
}

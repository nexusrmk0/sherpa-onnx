// sherpa-onnx/csrc/offline-tts-chatterbox-impl.h
//
// Copyright (c)  2026  Xiaomi Corporation
//
// Scaffolding for OfflineTtsImpl that uses Chatterbox-Turbo.
// Full Generate() implementation is TODO.

#ifndef SHERPA_ONNX_CSRC_OFFLINE_TTS_CHATTERBOX_IMPL_H_
#define SHERPA_ONNX_CSRC_OFFLINE_TTS_CHATTERBOX_IMPL_H_

#include <memory>
#include <string>
#include <vector>

#include "sherpa-onnx/csrc/macros.h"
#include "sherpa-onnx/csrc/offline-tts-chatterbox-model.h"
#include "sherpa-onnx/csrc/offline-tts-impl.h"
#include "sherpa-onnx/csrc/offline-tts.h"

namespace sherpa_onnx {

class OfflineTtsChatterboxImpl : public OfflineTtsImpl {
 public:
  explicit OfflineTtsChatterboxImpl(const OfflineTtsConfig &config)
      : config_(config),
        model_(std::make_unique<OfflineTtsChatterboxModel>(config.model)) {
    // TODO: Load tokenizer from config.model.chatterbox.tokenizer
  }

  template <typename Manager>
  OfflineTtsChatterboxImpl(Manager *mgr, const OfflineTtsConfig &config)
      : config_(config),
        model_(std::make_unique<OfflineTtsChatterboxModel>(mgr, config.model)) {
    // TODO: Load tokenizer (possibly from asset manager)
  }

  GeneratedAudio Generate(const std::string &text,
                          const GenerationConfig &gen_config,
                          GeneratedAudioCallback callback = nullptr) const override {
    // TODO: Full pipeline:
    // 1. Tokenize `text` with the HF tokenizer
    // 2. Load / use reference audio (gen_config or default_voice)
    // 3. Run speech encoder -> conditioning
    // 4. Autoregressive LM loop (embed_tokens + language_model + KV cache)
    // 5. Conditional decoder -> waveform @ 24 kHz
    // 6. Optional: apply Perth watermark

    SHERPA_ONNX_LOGE(
        "Chatterbox-Turbo Generate() is not implemented yet. "
        "See docs/chatterbox-turbo.md and the TODO markers in "
        "offline-tts-chatterbox-*.{h,cc}");

    (void)text;
    (void)gen_config;
    (void)callback;
    return {};
  }

  // Voice-cloning entry point (prompt audio provided)
  GeneratedAudio Generate(const std::string &text,
                          const std::string & /*prompt_text*/,
                          const std::vector<float> &prompt_samples,
                          int32_t sample_rate, float /*speed*/ = 1.0,
                          int32_t /*num_step*/ = 4,
                          GeneratedAudioCallback callback = nullptr) const override {
    // TODO: Resample prompt_samples to 24 kHz if needed, then call the
    //       main generation path with the reference audio.
    (void)text;
    (void)prompt_samples;
    (void)sample_rate;
    (void)callback;
    SHERPA_ONNX_LOGE("Chatterbox-Turbo voice-cloning path not implemented yet.");
    return {};
  }

  int32_t SampleRate() const override { return model_->SampleRate(); }

  int32_t NumSpeakers() const override {
    // Zero-shot model; speaker is determined by reference audio.
    return 0;
  }

 private:
  OfflineTtsConfig config_;
  std::unique_ptr<OfflineTtsChatterboxModel> model_;
  // TODO: std::unique_ptr<Tokenizer> tokenizer_;
};

}  // namespace sherpa_onnx

#endif  // SHERPA_ONNX_CSRC_OFFLINE_TTS_CHATTERBOX_IMPL_H_

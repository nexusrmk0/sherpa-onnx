// sherpa-onnx/csrc/offline-tts-chatterbox-model.h
//
// Copyright (c)  2026  Xiaomi Corporation
//
// Scaffolding for ResembleAI Chatterbox-Turbo ONNX.
// TODO: Implement full forward + autoregressive generation with KV cache.

#ifndef SHERPA_ONNX_CSRC_OFFLINE_TTS_CHATTERBOX_MODEL_H_
#define SHERPA_ONNX_CSRC_OFFLINE_TTS_CHATTERBOX_MODEL_H_

#include <memory>
#include <string>
#include <vector>

#include "onnxruntime_cxx_api.h"  // NOLINT
#include "sherpa-onnx/csrc/offline-tts-model-config.h"

namespace sherpa_onnx {

class OfflineTtsChatterboxModel {
 public:
  ~OfflineTtsChatterboxModel();

  explicit OfflineTtsChatterboxModel(const OfflineTtsModelConfig &config);

  template <typename Manager>
  OfflineTtsChatterboxModel(Manager *mgr, const OfflineTtsModelConfig &config);

  // TODO: Implement.
  // Run speech encoder on reference audio (24 kHz float32 mono).
  // Returns speaker conditioning tensors needed by the decoder.
  // struct SpeechEncoderOutput { ... };
  // SpeechEncoderOutput RunSpeechEncoder(const std::vector<float> &audio) const;

  // TODO: Implement autoregressive generation loop.
  // Given text token ids + speaker conditioning, produce speech tokens.
  // std::vector<int64_t> GenerateSpeechTokens(
  //     const std::vector<int64_t> &text_ids,
  //     const SpeechEncoderOutput &cond) const;

  // TODO: Implement.
  // Decode speech tokens + speaker embeddings -> waveform (24 kHz).
  // Ort::Value RunConditionalDecoder(
  //     const std::vector<int64_t> &speech_tokens,
  //     Ort::Value speaker_embeddings,
  //     Ort::Value speaker_features) const;

  int32_t SampleRate() const { return 24000; }

 private:
  class Impl;
  std::unique_ptr<Impl> impl_;
};

}  // namespace sherpa_onnx

#endif  // SHERPA_ONNX_CSRC_OFFLINE_TTS_CHATTERBOX_MODEL_H_

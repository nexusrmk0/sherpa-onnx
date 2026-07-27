// sherpa-onnx/csrc/offline-tts-chatterbox-model-config.h
//
// Copyright (c)  2026  Xiaomi Corporation
//
// Scaffolding for ResembleAI Chatterbox-Turbo ONNX TTS support.
// See docs/chatterbox-turbo.md for details.

#ifndef SHERPA_ONNX_CSRC_OFFLINE_TTS_CHATTERBOX_MODEL_CONFIG_H_
#define SHERPA_ONNX_CSRC_OFFLINE_TTS_CHATTERBOX_MODEL_CONFIG_H_

#include <string>

#include "sherpa-onnx/csrc/parse-options.h"

namespace sherpa_onnx {

// Paths to the four ONNX graphs from
// https://huggingface.co/ResembleAI/chatterbox-turbo-ONNX
struct OfflineTtsChatterboxModelConfig {
  // Required ONNX model files (graph + external data .onnx_data)
  std::string speech_encoder;      // speech_encoder.onnx
  std::string embed_tokens;        // embed_tokens.onnx
  std::string language_model;      // language_model.onnx or language_model_fp16.onnx
  std::string conditional_decoder; // conditional_decoder.onnx

  // Tokenizer (Hugging Face tokenizer.json or equivalent)
  std::string tokenizer;

  // Optional: default reference voice for cloning (24 kHz WAV)
  std::string default_voice;

  // Generation hyper-parameters
  int32_t max_new_tokens = 1024;
  float repetition_penalty = 1.2f;

  // Special tokens (from the official ONNX example)
  int64_t start_speech_token = 6561;
  int64_t stop_speech_token = 6562;
  int64_t silence_token = 4299;

  OfflineTtsChatterboxModelConfig() = default;

  void Register(ParseOptions *po);
  bool Validate() const;
  std::string ToString() const;
};

}  // namespace sherpa_onnx

#endif  // SHERPA_ONNX_CSRC_OFFLINE_TTS_CHATTERBOX_MODEL_CONFIG_H_

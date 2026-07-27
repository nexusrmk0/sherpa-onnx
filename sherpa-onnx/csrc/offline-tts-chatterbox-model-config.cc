// sherpa-onnx/csrc/offline-tts-chatterbox-model-config.cc
//
// Copyright (c)  2026  Xiaomi Corporation

#include "sherpa-onnx/csrc/offline-tts-chatterbox-model-config.h"

#include <sstream>
#include <string>

#include "sherpa-onnx/csrc/file-utils.h"
#include "sherpa-onnx/csrc/macros.h"

namespace sherpa_onnx {

void OfflineTtsChatterboxModelConfig::Register(ParseOptions *po) {
  po->Register("chatterbox-speech-encoder", &speech_encoder,
               "Path to speech_encoder.onnx (Chatterbox-Turbo)");
  po->Register("chatterbox-embed-tokens", &embed_tokens,
               "Path to embed_tokens.onnx (Chatterbox-Turbo)");
  po->Register("chatterbox-language-model", &language_model,
               "Path to language_model.onnx or language_model_fp16.onnx");
  po->Register("chatterbox-conditional-decoder", &conditional_decoder,
               "Path to conditional_decoder.onnx (Chatterbox-Turbo)");
  po->Register("chatterbox-tokenizer", &tokenizer,
               "Path to tokenizer.json (Hugging Face format)");
  po->Register("chatterbox-default-voice", &default_voice,
               "Optional path to a 24 kHz reference WAV for voice cloning");
  po->Register("chatterbox-max-new-tokens", &max_new_tokens,
               "Maximum number of speech tokens to generate");
  po->Register("chatterbox-repetition-penalty", &repetition_penalty,
               "Repetition penalty applied during sampling");
}

bool OfflineTtsChatterboxModelConfig::Validate() const {
  if (speech_encoder.empty()) {
    SHERPA_ONNX_LOGE("Please provide --chatterbox-speech-encoder");
    return false;
  }
  if (!FileExists(speech_encoder)) {
    SHERPA_ONNX_LOGE("--chatterbox-speech-encoder: '%s' does not exist",
                     speech_encoder.c_str());
    return false;
  }

  if (embed_tokens.empty()) {
    SHERPA_ONNX_LOGE("Please provide --chatterbox-embed-tokens");
    return false;
  }
  if (!FileExists(embed_tokens)) {
    SHERPA_ONNX_LOGE("--chatterbox-embed-tokens: '%s' does not exist",
                     embed_tokens.c_str());
    return false;
  }

  if (language_model.empty()) {
    SHERPA_ONNX_LOGE("Please provide --chatterbox-language-model");
    return false;
  }
  if (!FileExists(language_model)) {
    SHERPA_ONNX_LOGE("--chatterbox-language-model: '%s' does not exist",
                     language_model.c_str());
    return false;
  }

  if (conditional_decoder.empty()) {
    SHERPA_ONNX_LOGE("Please provide --chatterbox-conditional-decoder");
    return false;
  }
  if (!FileExists(conditional_decoder)) {
    SHERPA_ONNX_LOGE("--chatterbox-conditional-decoder: '%s' does not exist",
                     conditional_decoder.c_str());
    return false;
  }

  if (tokenizer.empty()) {
    SHERPA_ONNX_LOGE("Please provide --chatterbox-tokenizer");
    return false;
  }
  if (!FileExists(tokenizer)) {
    SHERPA_ONNX_LOGE("--chatterbox-tokenizer: '%s' does not exist",
                     tokenizer.c_str());
    return false;
  }

  if (!default_voice.empty() && !FileExists(default_voice)) {
    SHERPA_ONNX_LOGE("--chatterbox-default-voice: '%s' does not exist",
                     default_voice.c_str());
    return false;
  }

  if (max_new_tokens < 1) {
    SHERPA_ONNX_LOGE("--chatterbox-max-new-tokens must be > 0");
    return false;
  }

  return true;
}

std::string OfflineTtsChatterboxModelConfig::ToString() const {
  std::ostringstream os;
  os << "OfflineTtsChatterboxModelConfig(";
  os << "speech_encoder=\"" << speech_encoder << "\", ";
  os << "embed_tokens=\"" << embed_tokens << "\", ";
  os << "language_model=\"" << language_model << "\", ";
  os << "conditional_decoder=\"" << conditional_decoder << "\", ";
  os << "tokenizer=\"" << tokenizer << "\", ";
  os << "default_voice=\"" << default_voice << "\", ";
  os << "max_new_tokens=" << max_new_tokens << ", ";
  os << "repetition_penalty=" << repetition_penalty << ")";
  return os.str();
}

}  // namespace sherpa_onnx

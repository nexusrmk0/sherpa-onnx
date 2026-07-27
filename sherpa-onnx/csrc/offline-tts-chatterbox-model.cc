// sherpa-onnx/csrc/offline-tts-chatterbox-model.cc
//
// Copyright (c)  2026  Xiaomi Corporation
//
// Scaffolding only. Full implementation is TODO.
// Reference Python:
//   https://huggingface.co/ResembleAI/chatterbox-turbo-ONNX
// Reference C++:
//   https://github.com/DDATT/Chatterbox-turbo-cpp

#include "sherpa-onnx/csrc/offline-tts-chatterbox-model.h"

#include <string>
#include <utility>
#include <vector>

#include "sherpa-onnx/csrc/macros.h"
#include "sherpa-onnx/csrc/onnx-utils.h"
#include "sherpa-onnx/csrc/session.h"

namespace sherpa_onnx {

class OfflineTtsChatterboxModel::Impl {
 public:
  explicit Impl(const OfflineTtsModelConfig &config)
      : config_(config),
        env_(ORT_LOGGING_LEVEL_ERROR),
        sess_opts_(GetSessionOptions(config)),
        allocator_{} {
    // TODO: Load the four ONNX sessions:
    //   speech_encoder_sess_
    //   embed_tokens_sess_
    //   language_model_sess_
    //   conditional_decoder_sess_
    //
    // Example (once files are present):
    // speech_encoder_sess_ = std::make_unique<Ort::Session>(
    //     env_, config.chatterbox.speech_encoder.c_str(), sess_opts_);
    // ... same for the other three models.

    SHERPA_ONNX_LOGE(
        "Chatterbox-Turbo model scaffolding loaded. "
        "Full inference is not yet implemented. "
        "See docs/chatterbox-turbo.md and TODO markers.");
  }

  template <typename Manager>
  Impl(Manager *mgr, const OfflineTtsModelConfig &config)
      : Impl(config) {
    // TODO: Support reading models from asset managers (Android/OHOS).
    (void)mgr;
  }

  // TODO: Implement speech encoder, LM loop with KV cache, and decoder.

 private:
  OfflineTtsModelConfig config_;
  Ort::Env env_;
  Ort::SessionOptions sess_opts_;
  Ort::AllocatorWithDefaultOptions allocator_;

  // std::unique_ptr<Ort::Session> speech_encoder_sess_;
  // std::unique_ptr<Ort::Session> embed_tokens_sess_;
  // std::unique_ptr<Ort::Session> language_model_sess_;
  // std::unique_ptr<Ort::Session> conditional_decoder_sess_;
};

OfflineTtsChatterboxModel::OfflineTtsChatterboxModel(
    const OfflineTtsModelConfig &config)
    : impl_(std::make_unique<Impl>(config)) {}

template <typename Manager>
OfflineTtsChatterboxModel::OfflineTtsChatterboxModel(
    Manager *mgr, const OfflineTtsModelConfig &config)
    : impl_(std::make_unique<Impl>(mgr, config)) {}

OfflineTtsChatterboxModel::~OfflineTtsChatterboxModel() = default;

#if __ANDROID_API__ >= 9
template OfflineTtsChatterboxModel::OfflineTtsChatterboxModel(
    AAssetManager *mgr, const OfflineTtsModelConfig &config);
#endif

#if __OHOS__
template OfflineTtsChatterboxModel::OfflineTtsChatterboxModel(
    NativeResourceManager *mgr, const OfflineTtsModelConfig &config);
#endif

}  // namespace sherpa_onnx

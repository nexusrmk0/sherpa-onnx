# Chatterbox-Turbo ONNX support in sherpa-onnx (WIP)

This branch adds **scaffolding** for [ResembleAI/chatterbox-turbo-ONNX](https://huggingface.co/ResembleAI/chatterbox-turbo-ONNX).

Full inference is **not yet implemented**. The goal of this PR is to establish the configuration surface, model/impl classes, and documentation so that the remaining work can be completed in follow-up commits.

## Model overview

Chatterbox-Turbo is a 350M-parameter zero-shot English TTS model with:

- Voice cloning from a short reference clip
- Native paralinguistic tags (`[laugh]`, `[chuckle]`, `[cough]`, …)
- 24 kHz output
- Distilled 1-step speech-token-to-mel decoder

### Required ONNX files

Download from the `onnx/` folder of the Hugging Face repo (each `.onnx` has a matching `.onnx_data` weights file):

| File | Purpose |
|------|---------|
| `speech_encoder.onnx` | Encodes reference audio → speaker embeddings + prompt tokens |
| `embed_tokens.onnx` | Text / speech token embeddings |
| `language_model.onnx` (or `language_model_fp16.onnx`) | Autoregressive LM with KV cache |
| `conditional_decoder.onnx` | Speech tokens + speaker features → waveform |

Also required:

- `tokenizer.json` (Hugging Face tokenizer shipped with the model)
- Optional: a 24 kHz mono WAV used as the default reference voice

### Special tokens (from the official example)

```
START_SPEECH_TOKEN = 6561
STOP_SPEECH_TOKEN  = 6562
SILENCE_TOKEN      = 4299
NUM_KV_HEADS       = 16
HEAD_DIM           = 64
SAMPLE_RATE        = 24000
```

## High-level inference pipeline

1. **Tokenize** input text with the HF tokenizer.
2. **Speech encoder** on the reference audio → `cond_emb`, `prompt_token`, `speaker_embeddings`, `speaker_features`.
3. **Autoregressive loop**:
   - `embed_tokens` on current input ids
   - Concatenate conditioning embeddings on the first step
   - Run `language_model` with past key-values
   - Apply repetition penalty and argmax (or sampling)
   - Stop when `STOP_SPEECH_TOKEN` is emitted
4. **Conditional decoder** on `[prompt_token + generated speech tokens + silence]` + speaker embeddings/features → 24 kHz waveform.
5. (Optional) Apply Perth watermark.

Reference implementations:

- Official Python: https://huggingface.co/ResembleAI/chatterbox-turbo-ONNX (model card)
- Community C++: https://github.com/DDATT/Chatterbox-turbo-cpp

## CLI flags (scaffolded)

```
--chatterbox-speech-encoder
--chatterbox-embed-tokens
--chatterbox-language-model
--chatterbox-conditional-decoder
--chatterbox-tokenizer
--chatterbox-default-voice
--chatterbox-max-new-tokens
--chatterbox-repetition-penalty
```

## Remaining work (TODOs)

- [ ] Load the four `Ort::Session`s in `OfflineTtsChatterboxModel::Impl`
- [ ] Implement speech-encoder forward
- [ ] Implement embed-tokens + language-model loop with KV cache management
- [ ] Implement conditional decoder
- [ ] Integrate a C++ Hugging Face / BPE tokenizer (or reuse an existing one)
- [ ] Wire `OfflineTtsChatterboxImpl::Generate` (text-only + voice-cloning paths)
- [ ] Add to `OfflineTtsModelConfig` / `OfflineTtsImpl::Create` factory
- [ ] CMakeLists.txt entries
- [ ] Python / C / Go / … API bindings
- [ ] Example binary + documentation under `python-api-examples/` / `cxx-api-examples/`
- [ ] Unit / integration tests with a short reference clip

## Status of this PR

- New files:
  - `offline-tts-chatterbox-model-config.{h,cc}`
  - `offline-tts-chatterbox-model.{h,cc}`
  - `offline-tts-chatterbox-impl.h`
  - `docs/chatterbox-turbo.md`
- Existing factory / config files are **not** yet modified so the build remains green.
- No models are downloaded or executed in CI.

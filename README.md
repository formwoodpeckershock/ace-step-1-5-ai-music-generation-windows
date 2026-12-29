<p align="center"><img src="screenshots/logo.png" alt="ACE-Step 1.5 logo" width="96"></p>
<h1 align="center">ACE-Step 1.5</h1>
<p align="center">Open-source music generation on your own GPU: type a caption and lyrics, get a finished song in seconds, then cover, repaint or remix it</p>
<p align="center"><b>ACE-Step 1.5 — free download for Windows 10/11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-MIT-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-1.5-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_ace-step-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

ACE-Step 1.5 is an open-source music generation model from ACE-Music, co-led by ACE Studio and StepFun. Give it a caption, and optionally lyrics, and it returns a finished track. The project's own figures put a full song under 2 seconds on an A100 and under 10 seconds on an RTX 3090, with the 2B DiT fitting in under 4 GB of VRAM. The repository github.com/ACE-Music/ACE-Step-1.5 had 16,878 stars and 2,256 forks on 29 December 2026, its last push was 14 December 2026, and the code is MIT licensed. The 1.5 weights live on Hugging Face as ACE-Music/Ace-Step1.5, created on 23 January 2026 with 1,039 likes; the XL 4B DiT variants followed on 2 April 2026.

The design splits the job between two models. A 5 Hz language model (0.6B, 1.7B or 4B, built on Qwen3) does the planning: it writes metadata, expands a short query, drafts lyrics and captions, and understands an audio file well enough to pull BPM, key and a caption out of it. A DiT decoder renders the audio in turbo (8 steps), sft (50 steps) or base variants, with XL versions using a 4B decoder. The Gradio UI carries tabs for text2music, cover, repaint, extract, lego, complete and vocal2bgm, plus a Dataset Builder and LoRA training. A REST server and a Python API expose the same pipeline.

Everything runs on your own machine: Windows, Linux and macOS, on CUDA, AMD ROCm, Intel XPU, Apple MLX or plain CPU. The MIT license and the model card both allow commercial use of generated music, and the training data is described as licensed, royalty-free and synthetic. This guide covers the 1.5 release, the Windows portable package and the launcher scripts.

## Screenshots

![ACE-Step 1.5 Settings tab: service configuration with language selector, detected NVIDIA RTX 6000 Ada GPU at 47.4 GB VRAM and auto tier, DiT selector set to acestep-v15-turbo, LM selector set to acestep-5Hz-lm-0.6B, vllm backend, and checkboxes for Flash Attention, CPU offload, INT8 quantization, torch.compile and MLX DiT](screenshots/ace-step-2026-2.jpg)

![ACE-Step 1.5 Dataset Builder tab: 13 audio files found in datasets/2.2, table of filename, duration, lyrics status, BPM and key rows, dataset name my_lora_dataset, and the Transcribe Lyrics (LM) button plus trigger tag field](screenshots/ace-step-2026-1.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_ace-step-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **Fast generation:** Under 2 seconds per full song on an A100 and under 10 seconds on an RTX 3090, with 0.5 to 10 seconds on an A100 depending on think mode and diffusion steps. Audio length goes from 10 seconds to 10 minutes (600s), and batch mode renders up to 8 songs at once.
- **Two-model pipeline:** A 5 Hz LM planner (acestep-5Hz-lm-0.6B, 1.7B or 4B, built on Qwen3) turns a short query into a song blueprint with metadata, lyrics and captions, and a DiT decoder renders the audio. DiT comes as base (50 steps, CFG), sft (50 steps) and turbo (8 steps), each also in an XL 4B size for higher audio quality.
- **Text2music and lyrics:** Type tags such as funk, pop, soul, rock, melodic, guitar, drums, bass, 105 BPM, energetic, upbeat, and lyrics with [verse], [chorus] and [bridge] structure tags; [instrumental] or [inst] asks for no vocals. The model claims 1,000+ instruments and styles and prompts in 50+ languages.
- **Cover, repaint, extract, lego, complete:** Cover regenerates a track from existing audio, repaint redoes a selected time region, extract separates a mix into stems, lego adds a layer on top of existing audio, complete fills a missing section, and vocal2bgm builds an arrangement around a vocal track. Tasks differ by model: base supports all of them, sft and turbo cover the main ones.
- **Reference audio and metadata control:** A reference audio clip steers generation style, while duration, BPM, key/scale, time signature and seed can be set directly. Missing values can be filled by the LM, either through Simple Mode, query rewriting, or the audio understanding pass that extracts BPM, key, time signature and a caption from an upload.
- **LoRA training in the UI:** The LoRA Training tab ships a Dataset Builder: scan a folder of songs, auto-calculate BPM and key, transcribe lyrics with the LM, edit the table, preprocess to tensors, then train LoRA or LoKr. The project's figure is 8 songs in about an hour on an RTX 3090 with 12 GB of VRAM; one-click annotation runs in the same Gradio app.
- **Helper output: LRC and quality scoring:** Generated tracks can come with LRC lyric timestamps, and the pipeline scores its own audio quality so a batch can be sorted before you listen. Seeds are recorded per result, so a good take can be reproduced or varied.
- **Gradio UI, REST API, Python API:** The Gradio app on port 7860 is the main interface; acestep-api serves a REST API on port 8001 with /release_task, /query_result, /format_input, /create_random_sample, /v1/models, /v1/audio, /health and training endpoints, guarded by an optional API key. In Python you call generate_music, understand_music, create_sample and format_sample from acestep.inference.
- **Automatic hardware tiers:** The Settings tab reads the GPU and VRAM, then picks a tier: 2B turbo alone under 6 GB, 2B turbo with the 0.6B LM on 6 to 16 GB, XL turbo or sft above, the 4B LM at 24 GB and up. Offload to CPU, INT8 quantization, Flash Attention, torch.compile and MLX DiT are single checkboxes, and launch flags mirror them.
- **Ecosystem:** A standalone VST3 plugin (acestep.vst3) for DAWs, a ComfyUI node, a Dify integration, the Side-Step CLI training toolkit, the awesome-ace-step list and the hosted demo at acemusic.ai. The repo also ships profile_inference.py for timing LLM, DiT and VAE across devices.

## What's new in 1.5

- **Fast generation**
- **Two-model pipeline**
- **Text2music and lyrics**
- **Cover, repaint, extract, lego, complete**

## How to install

1. Windows portable route: download ACE-Step-1.5.7z from files.acemusic.ai, extract it, and run start_gradio_ui.bat (or start_api_server.bat). The package bundles an embedded Python with dependencies pre-installed and expects CUDA 12.8.
2. Source route: install uv, then git clone https://github.com/ACE-Music/ACE-Step-1.5.git, cd ACE-Step-1.5, uv sync and uv run acestep. The Gradio UI opens on http://localhost:7860; uv run acestep-api starts the REST server on http://localhost:8001. Models download on first launch.
3. First launch: open the Settings tab and check the auto-detected tier. The UI pre-selects a DiT (acestep-v15-turbo by default), an LM (0.6B, 1.7B or 4B), the LM backend (vllm or pt) and options such as Flash Attention, CPU offload, INT8 quantization and torch.compile. On macOS pick MLX DiT and keep bf16 off.
4. Generate a track: on text2music enter tags and lyrics, set duration (or leave -1 for random 30 to 240 seconds), press Generate, then listen to the result. Retake and extend sit next to the output, and Simple Mode lets the LM write the tags and lyrics from one sentence.
5. Train a voice or style: open LoRA Training, use Dataset Builder to scan a folder (8 songs is the documented starting point), auto-calc BPM/key, transcribe lyrics with the LM, preprocess tensors, then train LoRA or LoKr with rank and alpha settings.
6. Automate it: enable the API with --enable-api and set --api-key, then POST to /release_task with prompt, lyrics, duration and metadata, poll /query_result with task_id_list, and fetch audio from /v1/audio. The Python API does the same through generate_music and friends.
7. Persist settings in .env (ACESTEP_CONFIG_PATH, ACESTEP_LM_MODEL_PATH, PORT, LANGUAGE, ACESTEP_LM_BACKEND) or in the variables at the top of the launcher scripts, so updates to the repo do not wipe your configuration.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit; Linux and macOS (Apple Silicon, MLX) take the same commands | Windows 11 with an NVIDIA GPU; ROCm on Windows needs Python 3.12 |
| GPU | CUDA GPU recommended (the portable package targets CUDA 12.8); AMD ROCm, Intel XPU, Apple MPS/MLX and CPU-only are also supported | NVIDIA RTX 3060 12 GB or better, current driver and CUDA 12.8 |
| VRAM | 4 GB for DiT-only mode, 6 GB for LM plus DiT; the XL 4B models need about 9 GB of weights, 12 GB with offload and quantization or 20 GB without | 12 GB or more for XL turbo/sft; 24 GB for XL plus the 4B LM without offload |
| Python | 3.11 or 3.12, stable release; uv is the recommended package manager (uv sync, uv run acestep) | A dedicated uv environment, Python 3.12 |
| Disk | About 10 GB for the core models; XL weights, LoRA datasets and output audio need extra room | SSD with 25 GB free |
| Models | Downloaded automatically on first run from Hugging Face or ModelScope, selectable in .env, launcher scripts and the command line | ModelScope for users in China, Hugging Face elsewhere |

## Compatibility

- Windows 10 and Windows 11 x64; Linux and macOS take the same uv commands
- NVIDIA CUDA (portable package: CUDA 12.8), AMD ROCm, Intel XPU, Apple MLX/MPS and CPU-only modes
- Python 3.11 and 3.12; ROCm on Windows requires Python 3.12
- DiT models: acestep-v15-base, acestep-v15-sft, acestep-v15-turbo, plus XL 4B base, sft and turbo
- LM models: acestep-5Hz-lm-0.6B, 1.7B and 4B (Qwen3-0.6B, Qwen3-1.7B, Qwen3-4B bases)
- Interfaces: Gradio UI on port 7860, REST API on 8001, Python API, CLI, VST3 plugin, ComfyUI node, Dify integration
- Launchers: start_gradio_ui.bat / start_api_server.bat, ROCm variants, Linux .sh scripts, macOS MLX scripts
- Model sources: Hugging Face and ModelScope; .env and launcher flags select the source
- License: MIT for code and weights; output may be used commercially per the model card

## FAQ

<details>
<summary>Is ACE-Step 1.5 free?</summary>

Yes. The code and the 1.5 weights are MIT licensed, so you can run them locally for personal or commercial work at no cost. You pay with your own GPU time and disk. The hosted demo at acemusic.ai is free per the README, and the README also warns about fake domains that reuse the name, so take downloads and payments only from the GitHub, Hugging Face and ModelScope links listed in the project.

</details>

<details>
<summary>Which model should I pick for my GPU?</summary>

Under 6 GB VRAM: 2B turbo with the LM disabled. 6 to 8 GB: 2B turbo with acestep-5Hz-lm-0.6B on the pt backend. 8 to 16 GB: 2B turbo or sft with the 0.6B or 1.7B LM on vllm. 16 to 20 GB: 2B sft or XL turbo with the 1.7B LM, XL needs CPU offload below 20 GB. 20 to 24 GB: XL turbo or sft with the 1.7B LM, 4B LM optional. 24 GB and up: XL sft with the 4B LM. The Settings tab auto-selects this for you.

</details>

<details>
<summary>What is the difference between turbo, sft and base?</summary>

Base is the pre-trained model with CFG, 50 steps, and it is the only one with extract, lego and complete. Sft is fine-tuned for quality, 50 steps. Turbo is distilled to 8 steps and no CFG, so it is the fastest; the default config is acestep-v15-turbo. XL versions use a 4B decoder for better audio, with base, sft and turbo variants as well.

</details>

<details>
<summary>How do I install it on Windows?</summary>

Fastest: grab ACE-Step-1.5.7z from files.acemusic.ai, extract, and run start_gradio_ui.bat. That package needs CUDA 12.8. From source: install uv with the PowerShell one-liner, git clone the repo, uv sync and uv run acestep. AMD users use start_gradio_ui_rocm.bat, which expects Python 3.12 and sets the ROCm environment variables for you.

</details>

<details>
<summary>Do I need a GPU at all?</summary>

No. CPU-only mode is supported, as are Apple MLX/MPS, AMD ROCm and Intel XPU, but a CUDA card is strongly recommended: the speed claims (2 seconds per song on an A100, 10 seconds on a 3090) assume one. On CPU, generation takes minutes per song and long durations are painful; it is usable for testing and LoRA annotation, not for batch work.

</details>

<details>
<summary>Can I train it on my own music?</summary>

Yes, that is what the LoRA Training tab is for. Point Dataset Builder at a folder of songs, let it calculate BPM and key and transcribe lyrics with the LM, fix the table if needed, preprocess to tensors, then train LoRA or LoKr. Eight songs is the documented starting set and roughly an hour on an RTX 3090 with 12 GB; more songs or longer training give a closer style match.

</details>

<details>
<summary>How do I call it from code?</summary>

Start the server with uv run acestep-api (or python -m acestep.api_server --api-key YOUR_KEY) and use the REST API: POST /release_task to queue a job, POST /query_result with task_id_list to poll, GET /v1/audio to download, /format_input and /create_random_sample to prepare prompts and sample metadata. In Python, load AceStepHandler and LLMHandler, build GenerationParams and GenerationConfig, then call generate_music and read result.audios. JSON fields accept snake_case or camelCase interchangeably.

</details>

<details>
<summary>Can I use the output commercially?</summary>

The MIT license covers the software and the model card says the model is built to allow commercial use, trained on licensed, royalty-free and synthetic audio. The project's disclaimer still asks you to check originality when a style is close to an existing artist, disclose AI involvement, and avoid imitating protected styles. That is a reasonable description of the risk with any music model; it is not legal advice.

</details>

<details>
<summary>Where did the screenshots come from?</summary>

Both are from docs/pics in the ACE-Step 1.5 repository. The first shows the Settings tab with the model selector, GPU and VRAM line (an RTX 6000 Ada with 47.4 GB) and the backend and offload checkboxes. The second shows the Dataset Builder with 13 audio files, durations, BPM, key, caption field and the Transcribe Lyrics (LM) button.

</details>

<details>
<summary>Where can I download ACE-Step 1.5 for Windows 11/10?</summary>

Use the download button on this page — it opens the ACE-Step 1.5 offline installer guide for Windows 10/11 (x64) with system requirements, screenshots and FAQ. Keywords: ace step 2026 free download, ace step 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_ace-step-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

*Search tags: ace step 2026 · ace step 2026 free download · ace step 2026 full version · ace step 2026 offline installer · ace step 2026 windows 11 · ace step 2026 windows 10 · ace step 2026 setup · ace step 2026 x64*

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the MIT License. Copyright (c) 2026 ACEStep.

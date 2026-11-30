# Lean roadmap

## Gate 0 — prove the target hardware
- Build on Windows and Linux.
- Enumerate Vulkan device, compute queue, memory heaps and subgroup size.
- Execute vector-add on 257 elements and verify every output.
- Capture reports on Core Ultra 5 135H.

## Gate 1 — first useful inference primitive
- Persistent runtime and bounded suballocator.
- RMSNorm.
- Q4_0 quantized GEMV decoded directly from packed weights.
- CPU-reference validation and benchmark.

## Gate 2 — first model
- Integrate one small dense model.
- Reuse PolyStrata GGUF parser, architecture dispatch and serving.
- No duplicated model runner.

## Gate 3 — MoE
- GPU expert slots, bounded upload ring and CPU fallback.
- K-quants, attention and KV.
- Wider architecture support.

Before Gate 0: no speculative decoding, multi-GPU, complete IQ matrix, custom server or oneAPI dependency.

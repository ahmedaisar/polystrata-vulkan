# PolyStrata upstream

https://github.com/simplexai-labs/PolyStrata

Target: `engine/src/poly` (`strata-poly`), not the separate `engine/sycl` project.

Inspected:
- `engine/src/poly/engine.hpp`: shared Engine lifecycle, options, tensor/device descriptors, expert cache and KV controls.
- `engine/src/poly/cpu_experts.hpp`: CPU expert fallback and reference semantics.
- `engine/src/poly/engine.cpp`: orchestration; inspect individual call sites before adapting.
- `engine/CMakeLists.txt`: backend build separation.

Do not copy the model runner. Keep this library small and submit an opt-in upstream adapter once operations are proven.

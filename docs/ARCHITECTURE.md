# Architecture

This is a Vulkan backend development workspace for PolyStrata `strata-poly`. Upstream retains GGUF parsing, architecture selection, model graph, routing, tokenization, serving and CPU expert fallback. This project owns Vulkan runtime, memory, GLSL kernels and the adapter.

Layers: PolyStrata adapter; Vulkan runtime; memory allocator; capability-aware kernel dispatch; portable GLSL shader library.

Initial executable slice:
- `polyvk-probe`: device, vendor/device ID, API/driver, compute queue, heaps and subgroup.
- `polyvk-smoke`: real Vulkan compute dispatch of vector addition over 257 elements with CPU verification.

Use Vulkan 1.2 baseline. Optional features must be queried. The smoke test uses host-visible coherent memory for simplicity; production allocator must add non-coherent flush/invalidate, UMA/device-local selection, staging, budgets and deferred destruction.

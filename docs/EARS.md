# EARS requirements — MVP

| ID | Requirement |
|---|---|
| DEV-001 | When configured on Windows or Linux with Vulkan development dependencies, the project shall build with CMake and C++20. |
| DEV-002 | If Vulkan development files are absent, configuration shall fail with a direct diagnostic. |
| HW-001 | When the probe starts, it shall report device, vendor/device ID, API/driver, compute queue, heaps and subgroup. |
| HW-002 | If no device or compute queue exists, the probe shall exit nonzero with an actionable diagnostic. |
| GPU-001 | When the smoke runs, it shall execute a compute shader over 257 elements. |
| GPU-002 | When dispatch completes, all outputs shall match CPU sums within 1e-6 absolute error. |
| GPU-003 | If shader compilation, pipeline creation, allocation, submission or verification fails, the smoke shall exit nonzero and report the stage. |
| PORT-001 | Windows and Linux shall use the same C++ sources and GLSL shader. |
| PORT-002 | Optional device-specific capabilities shall never be assumed by the portable path. |

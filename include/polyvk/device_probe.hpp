#pragma once
#include <vulkan/vulkan.h>
#include <string>
#include <vector>
namespace polyvk {
struct MemoryHeapInfo { VkDeviceSize size=0; VkMemoryHeapFlags flags=0; };
struct DeviceInfo {
  std::string name;
  uint32_t vendor_id=0, device_id=0;
  VkPhysicalDeviceType type=VK_PHYSICAL_DEVICE_TYPE_OTHER;
  uint32_t api_version=0, driver_version=0, queue_family=UINT32_MAX, subgroup_size=0;
  VkDeviceSize min_storage_buffer_offset_alignment=0;
  std::vector<MemoryHeapInfo> heaps;
  std::vector<std::string> extensions;
};
std::vector<DeviceInfo> enumerate_devices();
void print_device_report();
}

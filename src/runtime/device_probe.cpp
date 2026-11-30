#include "polyvk/device_probe.hpp"
#include <iostream>
#include <stdexcept>
namespace polyvk {
namespace { void check(VkResult r,const char* w){if(r!=VK_SUCCESS)throw std::runtime_error(std::string(w)+" failed: VkResult "+std::to_string(r));} }
std::vector<DeviceInfo> enumerate_devices(){
 VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO}; app.pApplicationName="polyvk-probe"; app.apiVersion=VK_API_VERSION_1_2;
 VkInstanceCreateInfo ci{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO}; ci.pApplicationInfo=&app;
 VkInstance inst=VK_NULL_HANDLE; check(vkCreateInstance(&ci,nullptr,&inst),"vkCreateInstance");
 std::vector<DeviceInfo> out;
 try{
  uint32_t n=0; check(vkEnumeratePhysicalDevices(inst,&n,nullptr),"enumerate devices");
  std::vector<VkPhysicalDevice> ps(n); if(n)check(vkEnumeratePhysicalDevices(inst,&n,ps.data()),"enumerate devices");
  for(auto p:ps){
   VkPhysicalDeviceProperties props{}; vkGetPhysicalDeviceProperties(p,&props);
   DeviceInfo d; d.name=props.deviceName; d.vendor_id=props.vendorID; d.device_id=props.deviceID; d.type=props.deviceType; d.api_version=props.apiVersion; d.driver_version=props.driverVersion; d.min_storage_buffer_offset_alignment=props.limits.minStorageBufferOffsetAlignment;
   uint32_t qn=0; vkGetPhysicalDeviceQueueFamilyProperties(p,&qn,nullptr); std::vector<VkQueueFamilyProperties> qs(qn); vkGetPhysicalDeviceQueueFamilyProperties(p,&qn,qs.data());
   for(uint32_t i=0;i<qn;++i)if(qs[i].queueFlags&VK_QUEUE_COMPUTE_BIT){d.queue_family=i;break;}
   VkPhysicalDeviceMemoryProperties mp{}; vkGetPhysicalDeviceMemoryProperties(p,&mp);
   for(uint32_t i=0;i<mp.memoryHeapCount;++i)d.heaps.push_back({mp.memoryHeaps[i].size,mp.memoryHeaps[i].flags});
   uint32_t en=0; check(vkEnumerateDeviceExtensionProperties(p,nullptr,&en,nullptr),"enumerate extensions"); std::vector<VkExtensionProperties> exts(en); if(en)check(vkEnumerateDeviceExtensionProperties(p,nullptr,&en,exts.data()),"enumerate extensions");
   for(auto& e:exts)d.extensions.emplace_back(e.extensionName);
   VkPhysicalDeviceSubgroupProperties sg{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_PROPERTIES}; VkPhysicalDeviceProperties2 p2{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2}; p2.pNext=&sg; vkGetPhysicalDeviceProperties2(p,&p2); d.subgroup_size=sg.subgroupSize;
   out.push_back(std::move(d));
  }
 }catch(...){vkDestroyInstance(inst,nullptr);throw;}
 vkDestroyInstance(inst,nullptr); return out;
}
void print_device_report(){
 auto ds=enumerate_devices(); if(ds.empty()){std::cout<<"No Vulkan physical devices found. Check loader and vendor ICD.\n";return;}
 std::cout<<"PolyStrata Vulkan device report\n";
 for(size_t i=0;i<ds.size();++i){const auto& d=ds[i];
  std::cout<<"\n["<<i<<"] "<<d.name<<"\n  vendor/device: 0x"<<std::hex<<d.vendor_id<<"/0x"<<d.device_id<<std::dec<<"\n  API: "<<VK_VERSION_MAJOR(d.api_version)<<"."<<VK_VERSION_MINOR(d.api_version)<<"."<<VK_VERSION_PATCH(d.api_version)<<"\n  driver: "<<d.driver_version<<"\n  compute queue family: "<<(d.queue_family==UINT32_MAX?-1:static_cast<int>(d.queue_family))<<"\n  subgroup size: "<<d.subgroup_size<<"\n  storage alignment: "<<d.min_storage_buffer_offset_alignment<<"\n";
  for(size_t h=0;h<d.heaps.size();++h)std::cout<<"  heap "<<h<<": "<<d.heaps[h].size/(1024*1024)<<" MiB"<<((d.heaps[h].flags&VK_MEMORY_HEAP_DEVICE_LOCAL_BIT)?" device-local":"")<<"\n";
  for(const auto& e:d.extensions)if(e.find("memory_budget")!=std::string::npos||e.find("float16")!=std::string::npos||e.find("shader_int8")!=std::string::npos)std::cout<<"  extension: "<<e<<"\n";
 }
}
}

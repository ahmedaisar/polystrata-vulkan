#include "polyvk/device_probe.hpp"
#include <exception>
#include <iostream>
int main(){try{auto ds=polyvk::enumerate_devices();polyvk::print_device_report();if(ds.empty())return 2;bool compute=false;for(const auto& d:ds)compute|=d.queue_family!=UINT32_MAX;if(!compute){std::cerr<<"No compute-capable Vulkan queue found\n";return 3;}return 0;}catch(const std::exception& e){std::cerr<<"Probe failed: "<<e.what()<<"\n";return 1;}}

#include "polyvk/compute_smoke.hpp"
#include "polyvk/device_probe.hpp"
#include <iostream>
int main(){try{polyvk::print_device_report();std::string e;if(!polyvk::run_vector_add_smoke(e)){std::cerr<<"Compute smoke failed: "<<e<<"\n";return 1;}std::cout<<"Vector-add compute shader: PASS\n";return 0;}catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}}

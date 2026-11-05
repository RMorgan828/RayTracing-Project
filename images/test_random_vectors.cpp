#include "../rtweekend.h"
#include <cassert>
#include <cmath>
#include <iostream>
int main() {
    int pos = 0;
    int neg = 0;
    for(int i = 0; i<10000; i++){
        vec3 random = random_unit_vector();
        assert(std::abs(random.length()-1) < 1e-9);
        if(random.y() > 0){
            pos += 1;
        }
        else{
            neg += 1;
        }
    }
    std::cout << "There are " << pos << " positive values\n";
    std::cout << "There are " << neg << " negative values\n";
}
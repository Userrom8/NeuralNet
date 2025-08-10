#include <iostream>
#define EXCLUDE_MAIN

#include <cmath>

float step(float val, float threshold){
    return (val >= threshold);
}

float linear(float val, float threshold){
    return (val > threshold) ? val : 0;
}

float tansig(float val, float threshold){
    return ((exp(threshold*val)-exp(-threshold*val))/(exp(threshold*val)+exp(-threshold*val)));
}
float tansig_der(float val, float threshold){
    return (threshold*(1+tansig(val, threshold))*(1-tansig(val, threshold)));
}

float logsig(float val, float threshold){
    return 1/(1+exp(-threshold*val));
}
float logsig_der(float val, float threshold){
    return (threshold*(1-logsig(val, threshold))*logsig(val, threshold));
}

#ifndef EXCLUDE_MAIN

int main(){
    std::cout << logsig_der(0,1) << std::endl;
}

#endif
#include "data.h"
#include <cmath>
using namespace std;
float max(float a, float b) {
    if (a>b) {
        return a;
    } else {
        return b;
    }
}
float ReLU(float input) {
    return max(0,input);
}
struct data {
    float temp;
    float humidity;
    float pressure;
    float delta_pressure;
    float wind_speed;
    float wind_dir;
    float yesterday;

    float rain; //only for the past rain float
};
data struct_data[87504];
void parse() {
    for (int i=0; i<87504; i++) {
        struct_data[i].temp=(raw_data[i*6]/20)-0.5;
        struct_data[i].humidity=(raw_data[i*6+1]/100)-0.5;
        struct_data[i].pressure=(raw_data[i*6+2]/1008)-1;
        struct_data[i].delta_pressure=(i>3?(struct_data[i].pressure-struct_data[i-3].pressure)*200:0);
        struct_data[i].wind_speed=(raw_data[i*6+3]/20)-0.5;
        struct_data[i].wind_dir=sin(raw_data[i*6+4]*M_PI/180);
        struct_data[i].rain=pow(raw_data[i*6+5], 1.5)-2.0f;
        struct_data[i].yesterday=(i>6?struct_data[i-6].rain:0);
    }
}
int main() {

}
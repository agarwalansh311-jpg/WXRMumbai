#include "winner.h"
#include "weather.h"
#include <iostream>
using namespace std;
int main() {
    parse();
    Forecaster weatherman;
    weatherman.score=0;
    int drizzle_caught=0;
    int drizzle_total=0;
    int rain_caught=0;
    int rain_total=0;
    int heavy_caught=0;
    int heavy_total=0;
    for (int i=0; i<295; i++) {
        weatherman.weights[i]=winner[i];
    }
    for (int i=61320; i<87497; i++) {
        weatherman.weather=struct_data[i];
        bool prediction=weatherman.predict();
        if (prediction==(struct_data[i+6].rain>0)) {
            weatherman.score++;
            if (prediction) {
                if (struct_data[i+6].rain>2.1518f) {
                    heavy_caught++;
                    heavy_total++;
                } else if (struct_data[i+6].rain>0.4055f) {
                    rain_caught++;
                    rain_total++;
                } else {
                    drizzle_caught++;
                    drizzle_total++;
                }
            }
        } else if (!prediction) {
            if (struct_data[i+6].rain>2.1518f) {
                heavy_total++;
            } else if (struct_data[i+6].rain>0.4055f) {
                rain_total++;
            } else {
                drizzle_total++;
            }
        }
    }
    cout << weatherman.score << endl;
    cout << drizzle_caught << endl;
    cout << drizzle_total << endl;
    cout << rain_caught << endl;
    cout << rain_total << endl;
    cout << heavy_caught << endl;
    cout << heavy_total << endl;
    system("pause");
}
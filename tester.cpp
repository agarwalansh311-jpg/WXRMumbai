#include "weather.h"
#include "algorithms/winners.h"
#include <iostream>
using namespace std;
int main() {
    parse();
    Forecaster weathermen[10];
    for (int i=0; i<10; i++) {
        weathermen[i].score=0;
    }
    int drizzle_caught=0;
    int drizzle_total=0;
    int rain_caught=0;
    int rain_total=0;
    int heavy_caught=0;
    int heavy_total=0;
    for (int w=0; w<10; w++) {
    for (int i=0; i<295; i++) {
        weathermen[w].weights[i]=winner_all[w][i];
    }
    }
    for (int i=61320; i<87497; i++) {
        for (int w=0; w<10; w++) {
        weathermen[w].weather=struct_data[i];
        }
        int say_rain=0;
        for (int j=0; j<10; j++) {
            if (weathermen[j].predict()) {
                say_rain++;
            }
        }
        bool prediction=say_rain>=5;
        if (prediction==(struct_data[i+6].rain>0)) {
            weathermen[0].score++;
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
    cout << weathermen[0].score << endl;
    cout << drizzle_caught << endl;
    cout << drizzle_total << endl;
    cout << rain_caught << endl;
    cout << rain_total << endl;
    cout << heavy_caught << endl;
    cout << heavy_total << endl;
    system("pause");
}
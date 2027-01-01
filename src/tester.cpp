#include "weather.h" //combined header library
#include "../algorithms/winners.h" //weights of the 10 AI models
#include <iostream>
using namespace std;
int main() {
    parse(); //turn raw data into data
    Forecaster weathermen[10]; //list of AIs
    for (int i=0; i<10; i++) {
        weathermen[i].score=0; //initialise score
    }
    int drizzle_caught=0;
    int drizzle_total=0;
    int rain_caught=0;
    int rain_total=0;
    int heavy_caught=0;
    int heavy_total=0; //initialise rain counts 
    for (int w=0; w<10; w++) {
    for (int i=0; i<295; i++) {
        weathermen[w].weights[i]=winner_all[w][i]; //copy weights
    }
    }
    for (int i=61320; i<87497; i++) {
        for (int w=0; w<10; w++) {
        weathermen[w].weather=struct_data[i]; //feed weather into the network
        }
        int say_rain=0; //counter of AIs predicting rain
        for (int j=0; j<10; j++) {
            if (weathermen[j].predict()) { //ask for prediction
                say_rain++; //if they say rain increment the counter
            }
        }
        bool prediction=say_rain>=5; //does the majority say rain
        if (prediction==(struct_data[i+6].rain>0)) { //if correct
            weathermen[0].score++; //increase score
            if (prediction) { //if rain
                if (struct_data[i+6].rain>2.1518f) {
                    heavy_caught++;
                    heavy_total++; //increment to amount of heavy rain
                } else if (struct_data[i+6].rain>0.4055f) {
                    rain_caught++;
                    rain_total++; //increment to amount of moderate rain
                } else {
                    drizzle_caught++;
                    drizzle_total++; //increment to amount of drizzles
                }
            }
        } else if (!prediction) { //if rain (not caught)
            if (struct_data[i+6].rain>2.1518f) {
                heavy_total++;
            } else if (struct_data[i+6].rain>0.4055f) {
                rain_total++;
            } else {
                drizzle_total++; //increment totals without incrementing the amount caught
            }
        }
    }
    cout << (float)100*weathermen[0].score/26177.0f << endl; //percentage accuracy overall (including dry hours)
    cout << (float)100*drizzle_caught/(float)drizzle_total << endl; //percentage accuracy for drizzles
    cout << (float)100*rain_caught/(float)rain_total << endl; //percentage accuracy for moderate rain
    cout << (float)100*heavy_caught/(float)heavy_total << endl; //percentage accuracy for heavy rain
    system("pause");
}
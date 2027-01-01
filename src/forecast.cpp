#define _WIN32_WINNT 0x0A00 //required because "httplib.h uses windows 10 and above function calls"
#include "../libraries/httplib.h" //header for http requests
#include "weather.h"
#include "../algorithms/winners.h"
#include <iostream>
#include "../libraries/json.hpp" //header for json parsing
using json=nlohmann::json;
using namespace std;
string url=R"(http://api.open-meteo.com/v1/forecast?latitude=19.1334&longitude=72.9133&hourly=temperature_2m,relative_humidity_2m,surface_pressure,wind_speed_10m,wind_direction_10m,precipitation&past_hours=3&forecast_hours=1&timezone=Asia%2FKolkata)"; //the full API call to open-meteo (change the latitude and longitude for your own region)
int main() {
    Weather w;
    httplib::Client cli("http://api.open-meteo.com");
    auto res=cli.Get(R"(/v1/forecast?latitude=19.1334&longitude=72.9133&hourly=temperature_2m,relative_humidity_2m,surface_pressure,wind_speed_10m,wind_direction_10m,precipitation&past_hours=3&forecast_hours=1&timezone=Asia%2FKolkata)"); //send open-meteo the API call for the weather
    if (!res || res->status/100!=2) return 1; //exit if there is an error code
    json j = json::parse(res->body); //parse the response
    w.temp=(j["hourly"]["temperature_2m"][3].get<float>())/20-0.5;
    w.humidity=(j["hourly"]["relative_humidity_2m"][3].get<float>()/100)-0.5;
    w.pressure=(j["hourly"]["surface_pressure"][3].get<float>()/1008)-1;
    w.delta_pressure=(w.pressure-(j["hourly"]["surface_pressure"][0].get<float>()/1008-1))*200;
    w.wind_speed=(j["hourly"]["wind_speed_10m"][3].get<float>()/20)-0.5;
    w.wind_dir=sin(j["hourly"]["wind_direction_10m"][3].get<float>()*M_PI/180);
    w.rain=log(1.0f+j["hourly"]["precipitation"][3].get<float>()); //turn the parsed data into the same format Forecaster was trained with
    Forecaster weathermen[10];
    int rain=0; //percentage chance predicted of rain
    for (int p=0; p<10; p++) {
        for (int i=0; i<295; i++) {
            weathermen[p].weights[i]=winner_all[p][i]; //move trained weights into the algorithms
        }
    }
    for (int i=0; i<10; i++) {
        weathermen[i].weather=w;
        if (weathermen[i].predict()) {
            rain+=10; //increase predicted chance by 10% (100%/10) for each AI predicting rain
        }
    }
    if (rain==0) rain=1;
    if (rain==100) rain=98; //minimum and maximum cap to prevent the forecast claiming with certainty
    cout << "The forecast predicts " << rain << R"(% chance of rain 6 hours later)" << endl;
    system("pause");
}
#pragma once
#include "../raw_data/data.h" //raw data array
#include <cmath>
#include <ctime>
#include <cstdint>
uint32_t custom_rand() { //rand() which is not affected by multiple threads calling it
    thread_local uint32_t state = 0;
    if (state == 0) {
        state = (uint32_t)time(nullptr) ^ (uint32_t)(uintptr_t)&state;
    }
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5; //XORs and bit-shifts to simulate rng
    return state;
}
float max(float a, float b) { //return highest value
    if (a>b) {
        return a;
    } else {
        return b;
    }
}
float min(float a, float b) { //return lowest value
    if (a<b) {
        return a;
    } else {
        return b;
    }
}
float ReLU(float input) { //Rectified linear unit (neural network requires this)
    return max(0,input);
}
struct Weather {
    float temp;
    float humidity;
    float pressure;
    float delta_pressure; //pressure-pressure of 3 hours ago
    float wind_speed;
    float wind_dir; //stored as a sin of the angle
    float rain; //mm precipitation this hour
};
Weather struct_data[87504]; //list of hours
void parse() {
    for (int i=0; i<87504; i++) { //for all 87504 hours
        struct_data[i].temp=(raw_data[i*6]/20)-0.5; //take the indexes and store them into Weather structs
        struct_data[i].humidity=(raw_data[i*6+1]/100)-0.5; //adjust each one so that it fits between 1 and -1 approximately
        struct_data[i].pressure=(raw_data[i*6+2]/1008)-1;
        struct_data[i].delta_pressure=(i>3?(struct_data[i].pressure-struct_data[i-3].pressure)*200:0);
        struct_data[i].wind_speed=(raw_data[i*6+3]/20)-0.5;
        struct_data[i].wind_dir=sin(raw_data[i*6+4]*M_PI/180);
        struct_data[i].rain=log(1.0f+raw_data[i*6+5]);
    }
}
class Forecaster{ //class for the neural network
    public:
    int score=0; //how well it has done
    Weather weather; //the weather its working with
    char weights[295]; //its brain
    Forecaster() { //default contructor (random weights)
        for (int i=0; i<295; i++) {
            weights[i]=(custom_rand()%256)-128;
        }
    }
    Forecaster(const Forecaster* f) { //constructor for mutating the best network until now
        for (int i=0; i<295; i++) {
            int temp=f->weights[i]+custom_rand()%21-10;
            temp=max(-128, temp);
            temp=min(127, temp);
            weights[i]=temp;
        }
    }
    Forecaster(const Forecaster* f, int step) { //later constructor for finer tuning
        for (int i=0; i<295; i++) {
            int temp=f->weights[i]+custom_rand()%7-3;
            temp=max(-128, temp);
            temp=min(127, temp);
            weights[i]=temp;
        }
    }
    bool predict() {
        float in[7]={weather.temp, weather.humidity, weather.pressure, weather.delta_pressure, weather.wind_speed, weather.wind_dir, weather.rain}; //input layer, 7 neurons
        float h1[16]; //first hidden layer
        float h2[8]; //second hidden layer
        float h3[3]; //third hidden layer
        float out; //output (rain or no rain)
        int w=0;
        for (int o=0;o<16;o++) { //multiply inputs with weights for first hidden layer
            float sum=0;
            for (int i=0;i<7;i++) {
                sum+=in[i]*weights[w];
                w++;
            }
            sum+=weights[w]; //add biases
            w++;
            h1[o]=ReLU(sum/128.0f);
        }
        for (int o=0;o<8;o++) { //repeat for second hidden layer
            float sum=0;
            for (int i=0;i<16;i++) {
                sum+=h1[i]*weights[w];
                w++;
            }
            sum+=weights[w];
            w++;
            h2[o]=ReLU(sum/128.0f);
        }
        for (int o=0;o<3;o++) { //repeat for third hidden layer
            float sum=0;
            for (int i=0;i<8;i++) {
                sum+=h2[i]*weights[w];
                w++;
            }
            sum+=weights[w];
            w++;
            h3[o]=ReLU(sum/128.0f);
        }
        for (int o=0;o<1;o++) { //repeat for last neuron
            float sum=0;
            for (int i=0;i<3;i++) {
                sum+=h3[i]*weights[w];
                w++;
            }
            sum+=weights[w];
            w++;
            out=sum;
        }
        return out>0; //if positive return a prediction of rain
    }
};
class Forecast_tester { //class for comparing two neural networks
    public:
    Forecaster* f1;
    Forecaster* f2;
    Forecast_tester() {} //default constructor
    Forecast_tester(Forecaster* f, Forecaster* F) { //constructor for copying in two algorithms for testing
        f1=f;
        f2=F;
    }
    bool test() { //making them compete
        f1->score=0;
        f2->score=0; //init scores
        for (int i=0; i<200; i++) { //200 hours for less luck dependency
            int index=custom_rand()%61311+3; //pick a random hour before 2024
            Weather hour=struct_data[index];
            f1->weather=hour;
            f2->weather=hour; //move that hour's weather for prediction
            bool prediction1=f1->predict();
            bool prediction2=f2->predict(); //make them predict
            bool rained=(struct_data[index+6].rain>0);
            float rain=(struct_data[index+6].rain); //what actually happened
            int score=1; //score shift
            if (rain>2.1518f) score=6; //treat heavy rains with more importance
            else if (rain>0.4055f) score=4;
            else if (rain>0) score=2;
            if (prediction1==rained) f1->score+=score;
            else f1->score-=score;
            if (prediction2==rained) f2->score+=score; //reward being right
            else f2->score-=score; //punish being wrong
        }
        return f1->score>f2->score;
    }
};
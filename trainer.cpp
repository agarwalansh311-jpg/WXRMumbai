#include "weather.h"
#include <iostream>
#include <fstream>
using namespace std;
Forecaster match[1024]; //first matches of matches
Forecaster match1[512];
Forecaster match2[256];
Forecaster match3[128];
Forecaster match4[64];
Forecaster match5[32];
Forecaster match6[16];
Forecaster match7[8];
Forecaster match8[4];
Forecaster match9[2]; //final match
Forecaster winner; //winner
Forecaster* Pwinner=&winner; //point for 1st place position
Forecaster* matches[11]={match,match1,match2,match3,match4,match5,match6,match7,match8,match9,Pwinner}; //array of tournaments
int main() {
    parse(); //make the data readable to the code
    #pragma omp parallel for schedule(dynamic) //run on all cores
    for (int i=0;i<1024;i++) { //start with random players
        match[i]=Forecaster();
    }
    for (int g=0;g<2000;g++) { //2000 generations
        for (int i=0;i<10;i++) { //10 tournaments
            #pragma omp parallel for schedule(dynamic) //run tournaments in parallel
            for (int j=0;j<1024>>i;j+=2) { //run matches for how big they are (1024>>i) and for 2 people per game (j+=2)
                Forecast_tester current_test(&(matches[i][j]), &(matches[i][j+1])); //create game with 2 players
                if (current_test.test()) { //if f1 wins
                    matches[i+1][j/2]=matches[i][j]; //send him to the next matches
                } else { //if f2 wins
                    matches[i+1][j/2]=matches[i][j+1]; //send him to the next matches instead
                }
            }
        }
        match[0]=winner; //keep the best
        #pragma omp parallel for schedule(dynamic)
        for (int i=1;i<1024;i++) { //repopulate the first array
            if (g>1000) { //if many generations have passed
                match[i]=Forecaster(&winner, 3); //use finer mutations
            } else {
                match[i]=Forecaster(&winner);
            }
        }
        cout << g << "\n"; //output generation number for progress tracking
    }
    int number;
    cout << "Enter algorithm number"; //give number for separating weights
    cin >> number;
    ofstream outf("algorithms/winner"+to_string(number)+".h"); //create file with that number for an array with that number
    outf << "#pragma once\n";
    outf << "char winner"+to_string(number)+"[295]={";
    for (int i=0; i<295; i++) {
        outf << (int)winner.weights[i] << ",";
    }
    outf << "};";
}
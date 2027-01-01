# WXRMumbai
The repository is a custom built and trained rain prediction algorithm trained on data from Powai, Mumbai (19.1334° N, 72.9133° E) in order to increase accuracy and decrease size of the model. It predicts rain 6 hours in advance.

# Why WXRMumbai?
In tropical areas such as Mumbai, rain comes and goes with minimal warning, thus predicting rain may be quite difficult for globally trained models. This can lead to spoilt plans or difficult and potentially dangerous travel.

To combat this problem, WXRMumbai has been trained on hourly satellite data (using the open-meteo API) for only the latitude and longitude of Mumbai, in order to make the algorithm familar with the exact warnings of rain for this city.

# The brain of the predictions
The algorithm predicting rain is a 10-model ensemble with each model consisting of the neural network structure 7->16->8->3->1, 3 hidden layers, as well as 295 weights each (295 bytes, 2.95KB total)

The 7 input neurons take temperature, humidity, pressure, difference in pressure compared to that of 3 hours ago, wind speed, wind direction, and the current rainfall, adjusted to fit into the same range of approximately [-1, 1].

The 10 models were trained in separate processes on 7 years of data (2017 to 2023 inclusive) for 2000 generations of neuroevolution, with each generation having 1024 models, being testing in a knockout format using 200 random hours per match-up to reduce the chance of a bad model reaching the next generation due to luck.
The ensemble was then tested using data from 2024 to 2026 inclusive, and you can find the accuracies as a screenshot or run tester.exe.

# How to replicate or setup for a custom region
1. Use the link: https://archive-api.open-meteo.com/v1/archive?latitude=19.1334&longitude=72.9133&start_date=2017-01-01&end_date=2026-12-31&hourly=temperature_2m,relative_humidity_2m,surface_pressure,wind_speed_10m,wind_direction_10m,precipitation&timezone=auto&format=csv to download your region's csv (make sure you swap the latitude and longitude for your region's coordinates, and move it into raw_data using the name weather.csv)
2. Run csv_parser.py
3. Recompile trainer.cpp
4. Run trainer.exe 10 times, and each time when prompted for the process number enter a new number from 0 to 9 inclusive.
5. Recompile tester.cpp and forecast.cpp
6. Run tester.exe if you want benchmarks and forecast.exe for making use of the ensemble for its intended purpose

# Keep in mind
Please make sure to replace the latitude and longitude in the API call for the csv and the API call in forecast.cpp.
Also make sure to enter the process numbers in trainer.exe correctly.
The code will not work properly for CPUs without AVX2 or AVX-512 registers, please recompile locally if you do not have them.

# Screenshot of tester.exe
#### this is a screenshot of its accuracies as a percentage, showing overall accuracy, accuracy for drizzles, accuracy for moderate rains, and accuracy for heavy rains respectively
![alt text](image/image.png)

# Credit
Credits to open-meteo for the satellite data, IMD for rain classification values, Visual Studio Code as an IDE, nlohmann json for the json string parsing, and cpp-httplib for making the API calls.

# AI usage
The usage of AI was only for assistance with the open-meteo API.
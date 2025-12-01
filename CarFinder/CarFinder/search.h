#pragma once
#include <vector>
#include <string>
#include "Car.h"


//defaults to -1 and "" to avoid filtering
vector<Car> filterCars
(
    const vector<Car>& cars,
    const string& company = "",
    const string& name = "",
    const string& engine = "",
    int minCC = -1,
    int minHorsepower = -1,
    int minTopSpeed = -1,
    int maxZeroToHundred = -1,
    int minPrice = -1,
    int maxPrice = -1,
    const string& fuelType = "",
    int minSeats = -1
);
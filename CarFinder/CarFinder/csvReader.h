#pragma once

#include <string>
#include <vector>
#include <sstream>
#include "car.h"
#include <fstream>
#include <iostream>

using namespace std;

vector<string> splitCSV(const string& line);
vector<Car> loadCarsFromCSV(const string& filename);
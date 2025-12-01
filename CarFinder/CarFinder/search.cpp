#include "search.h"
#include <algorithm>


//this makes a copy of the string but converts all chars to lower case
//I should mention that I learned about the transform function on stack overflow again
string toLower(const string& s) 
{
    string result = s;
    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) { return tolower(c); });
    return result;
}


//This function creates a new vector of cars that match the filters given in the menu
vector<Car> filterCars
(
    const vector<Car>& cars,
    const string& company,
    const string& name,
    const string& engine,
    int minCC,
    int minHorsepower,
    int minTopSpeed,
    int maxZeroToHundred,
    int minPrice,
    int maxPrice,
    const string& fuelType,
    int minSeats
) {
    vector<Car> result;

    //this checks for any cars matching the specified filters and stores them in the result vector
    //it ignores any blank string filter or any -1 value numerical filter
    for (const Car& c : cars)
    {
        if (!company.empty() && toLower(c.company) != toLower(company)) 
        {
            continue;
        }
        if (!name.empty() && toLower(c.name) != toLower(name)) 
        {
            continue;
        }
        if (!engine.empty() && toLower(c.engine) != toLower(engine)) 
        {
            continue;
        }

        if (minCC != -1 && c.cc < minCC) 
        {
            continue;
        }
        if (minHorsepower != -1 && c.horsepower < minHorsepower) 
        {
            continue;
        }
        if (minTopSpeed != -1 && c.topSpeed < minTopSpeed) 
        {
            continue;
        }
        if (maxZeroToHundred != -1 && c.zeroToHundred > maxZeroToHundred) 
        {
            continue;
        }

        if (minPrice != -1 && c.price < minPrice) 
        {
            continue;
        }
        if (maxPrice != -1 && c.price > maxPrice) 
        {
            continue;
        }

        if (!fuelType.empty() && toLower(c.fuelType) != toLower(fuelType)) 
        {
            continue;
        }
        if (minSeats != -1 && c.seats < minSeats) 
        {
            continue;
        }

        result.push_back(c);
    }

    return result;
}
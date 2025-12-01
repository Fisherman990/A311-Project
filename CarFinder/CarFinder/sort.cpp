#include "sort.h"
#include <algorithm>


//This function takes the given vector and a field and sorts it by ascending or descending value
void sortCars(vector<Car>& cars, const string& field, bool ascending) 
{
    sort(cars.begin(), cars.end(), [field, ascending](const Car& a, const Car& b)
        {
            if (field == "company")
            {
                return ascending ? a.company < b.company : a.company > b.company;
            }
            else if (field == "name")
            {
                return ascending ? a.name < b.name : a.name > b.name;
            }
            else if (field == "engine")
            {
                return ascending ? a.engine < b.engine : a.engine > b.engine;
            }
            else if (field == "cc")
            {
                return ascending ? a.cc < b.cc : a.cc > b.cc;
            }
            else if (field == "horsepower")
            {
                return ascending ? a.horsepower < b.horsepower : a.horsepower > b.horsepower;
            }
            else if (field == "topSpeed")
            {
                return ascending ? a.topSpeed < b.topSpeed : a.topSpeed > b.topSpeed;
            }
            else if (field == "zeroToHundred")
            {
                return ascending ? a.zeroToHundred < b.zeroToHundred : a.zeroToHundred > b.zeroToHundred;
            }
            else if (field == "price")
            {
                return ascending ? a.price < b.price : a.price > b.price;
            }
            else if (field == "fuelType")
            {
                return ascending ? a.fuelType < b.fuelType : a.fuelType > b.fuelType;
            }
            else if (field == "seats")
            {
                return ascending ? a.seats < b.seats : a.seats > b.seats;
            }
        }
    );
}
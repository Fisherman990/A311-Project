//Here's our Car object, this is what the data from the csv will be loaded into

#pragma once
#include <string>
using namespace std;

class Car 
{
public:
    string company;
    string name;
    string engine;
    int cc; //battery storage
    int horsepower;
    int topSpeed;
    int zeroToHundred; //time in seconds it takes the car to go from 0 to 100 km/h
    int price;
    string fuelType;
    int seats;

    Car() = default;

    Car
    (
        const string& company,
        const string& name,
        const string& engine,
        int cc,
        int horsepower,
        int topSpeed,
        int zeroToHundred,
        int price,
        const string& fuelType,
        int seats) 
        :
        company(company),
        name(name),
        engine(engine),
        cc(cc),
        horsepower(horsepower),
        topSpeed(topSpeed),
        zeroToHundred(zeroToHundred),
        price(price),
        fuelType(fuelType),
        seats(seats) {}
};
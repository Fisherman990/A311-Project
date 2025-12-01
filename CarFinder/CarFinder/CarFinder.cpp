#include <iostream>
#include "csvReader.h"
#include "menu.h"
#include "indexing.h"

using namespace std;

int main() 
{
    //Loads cars from CSV
    vector<Car> cars = loadCarsFromCSV("Cars Datasets 2025.csv");
    cout << "Loaded " << cars.size() << " cars\n";

    //Creates a vector of pointers to cars to use for indexing
    vector<Car*> carPtrs;
    for (Car& c : cars) {
        carPtrs.push_back(&c);
    }

    //Build the BST, ordered and unordered map indexes using the vector of pointers
    CarIndexes indexes;
    indexes.build(carPtrs);

    //Runs the menu
    runMenu(cars, indexes);

    return 0;
}
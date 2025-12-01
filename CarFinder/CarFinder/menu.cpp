#include "menu.h"
#include "search.h"
#include "sort.h"
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <conio.h>
using namespace std;


/*
I learned most of this from stack overflow again.
This function lets you traverse through the menu using the arrow keys and the enter key
*/
int interactiveMenu(const vector<string>& options) 
{
    int selected = 0;
    int key;

    while (true) 
    {
        system("cls");
        cout << "Use UP/DOWN arrows. Press ENTER to select.\n\n";

        for (int i = 0; i < options.size(); i++) //runs through each menu option and shows which you currently have selected
        {
            if (i == selected)
            {
                cout << "> " << options[i] << "\n";
            }
            else
            {
                cout << "  " << options[i] << "\n";
            }
        }

        key = _getch(); //this function reads which key the user presses

        //this traverses through the menu
        if (key == 224) 
        {
            key = _getch();
            if (key == 72) //up key
            {
                selected--;
            }
            else if (key == 80) //down key
            {
                selected++;
            }
            if (selected < 0)
            {
                selected = options.size() - 1;
            }
            if (selected >= options.size()) 
            {
                selected = 0;
            }
        }
        else if (key == 13) //enter key
        {
            return selected;
        }
    }
}

//This function just adds the dollar sign and the commas back to the prices in the menu
string formatPrice(int price) 
{
    if (price == 0) 
    {
        return "$0";
    }

    string s = to_string(price);
    int insertPosition = s.length() - 3;

    while (insertPosition > 0) 
    {
        s.insert(insertPosition, ",");
        insertPosition -= 3;
    }

    return s;
}


void runMenu(vector<Car>& cars, CarIndexes& indexes) 
{
    vector<Car> currentCars = cars;
    bool running = true;

    while (running) {

        //shows the main menu options
        vector<string> menuItems = 
        {
            "Filter cars",
            "Sort cars",
            "Show cars",
            "Reset filters",
            "Exit"
        };

        int choice = interactiveMenu(menuItems); //sends the options to the interactiveMenu function to allow arrow traversal

        switch (choice) 
        {
            
            // ---------------- FILTER ----------------
        case 0: 
        {
            system("cls"); //clears screen
            cout << "Enter filter values. Leave blank to skip.\n\n";

            string company, name, engine, fuelType;

            //defaults to -1 for no filter
            int minCC = -1, minHorsepower = -1, minTopSpeed = -1;
            int maxZeroToHundred = -1, minPrice = -1, maxPrice = -1, minSeats = -1;

            string input;

            //accept string for filtering
            cout << "Company: ";
            getline(cin, company);
            cout << "Name: ";
            getline(cin, name);
            cout << "Engine: ";
            getline(cin, engine);

            //accepts string for minimum or maximum values and converts input to int to use for filtering
            cout << "CC (min): ";
            getline(cin, input);
            if (!input.empty()) minCC = stoi(input);
            cout << "Horsepower (min): ";
            getline(cin, input);
            if (!input.empty()) minHorsepower = stoi(input);
            cout << "TopSpeed (min): ";
            getline(cin, input);
            if (!input.empty()) minTopSpeed = stoi(input);
            cout << "0-100 km/h (max): ";
            getline(cin, input);
            if (!input.empty()) maxZeroToHundred = stoi(input);
            cout << "Price (min): ";
            getline(cin, input);
            if (!input.empty()) minPrice = stoi(input);
            cout << "Price (max): ";
            getline(cin, input);
            if (!input.empty()) maxPrice = stoi(input);

            //accepts a string for filtering
            cout << "Fuel Type: ";
            getline(cin, fuelType);
            
            //converts input to int for minumum number of seats to use for filtering
            cout << "Seats (min): ";
            getline(cin, input);
            if (!input.empty()) minSeats = stoi(input);


            //this takes the data we collected and calls the filerCars function with it
            currentCars = filterCars
            (
                cars, 
                company, 
                name, 
                engine,
                minCC, 
                minHorsepower, 
                minTopSpeed,
                maxZeroToHundred, 
                minPrice, 
                maxPrice,
                fuelType, 
                minSeats
            );


            cout << "\nFiltered count: " << currentCars.size() << "\n";
            system("pause");
            break;
        }

        // ---------------- SORT ----------------
        case 1: 
        {
            vector<string> sortOptions = 
            {
                "Company", 
                "Name", 
                "Engine", 
                "CC", 
                "Horsepower",
                "TopSpeed", 
                "0-100 km/h", 
                "Price", 
                "Fuel Type", 
                "Seats"
            };

            int sortField = interactiveMenu(sortOptions); //sends the sort options to the menu


            //asks the user if they want ascending or descending values
            vector<string> ascDesc = 
            {
                "Ascending",
                "Descending"
            };
            int order = interactiveMenu(ascDesc);
            bool ascending = (order == 0);


            //sends the chosen sorting option to the sortCars function
            string fieldName;
            switch (sortField) 
            {
            case 0: fieldName = "company"; break;
            case 1: fieldName = "name"; break;
            case 2: fieldName = "engine"; break;
            case 3: fieldName = "cc"; break;
            case 4: fieldName = "horsepower"; break;
            case 5: fieldName = "topSpeed"; break;
            case 6: fieldName = "zeroToHundred"; break;
            case 7: fieldName = "price"; break;
            case 8: fieldName = "fuelType"; break;
            case 9: fieldName = "seats"; break;
            }

            sortCars(currentCars, fieldName, ascending);
            cout << "\nSorted by " << fieldName << "\n";
            system("pause");
            break;
        }

        // ---------------- SHOW CARS ----------------
        //This just prints out the vector of currentCars and displays all their info
        case 2:
            system("cls");
            for (const Car& c : currentCars) 
            {
                cout << c.company << " " << c.name
                    << " | Engine: " << c.engine
                    << " | CC: " << c.cc
                    << " | HP: " << c.horsepower
                    << " | TopSpeed: " << c.topSpeed << "km/h"
                    << " | 0-100 km/h: " << c.zeroToHundred << " secs"
                    << " | Price: $" << formatPrice(c.price)
                    << " | Fuel: " << c.fuelType
                    << " | Seats: " << c.seats
                    << "\n";
            }
            cout << "\nTotal: " << currentCars.size() << "\n";
            system("pause");
            break;

        // ---------------- RESET ----------------
        //This sets currentCars back to the default vector to clear any filters
        case 3:
            currentCars = cars;
            cout << "Filters reset\n";
            system("pause");
            break;

        // ---------------- EXIT ----------------
        case 4:
            running = false;
            break;
        }
    }
}
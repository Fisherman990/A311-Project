#include "csvReader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cctype>
#include <algorithm>

using namespace std;

//This function cleans a string from the csv of non relevent characters.
//I should note I did find this solution from stack overflow
string trim(const string& s) 
{
    if (s.empty()) //return if empty
    {
        return "";
    }

    size_t start = s.find_first_not_of(" \t\n\r"); //find the first non whitespace char

    if (start == string::npos)
    {
        return ""; //return if string is only whitespace
    }
    size_t end = s.find_last_not_of(" \t\n\r"); //find last non whitespace character

    string result = s.substr(start, end - start + 1); //creates a substring from the start to end of the non whitespace characters

    return result;
}

//This function takes a string and removes any non relevent characters
int parseIntField(const string& s) 
{
    string clean = trim(s);

    //Removes surrounding quotes if they exist
    if (!clean.empty() && clean.front() == '"')
    {
        clean.erase(0, 1);
    }
    if (!clean.empty() && clean.back() == '"') 
    {
        clean.pop_back();
    }

    //Removes $ and commas if they exist
    clean.erase(remove(clean.begin(), clean.end(), '$'), clean.end());
    clean.erase(remove(clean.begin(), clean.end(), ','), clean.end());

    if (clean.empty())
    {
        return 0;
    }

    try 
    {
        return stoi(clean);
    }
    catch (...) 
    {
        return 0;
    }
}

//This functions splits the csv columns into separate categories
vector<string> splitCSV(const string& line) 
{
    vector<string> fields;
    string current;
    bool insideQuotes = false;

    for (char c : line) 
    {
        if (c == '"') //sets insideQuotes to true to avoid confusion when checking for commas
        {
            insideQuotes = !insideQuotes;
        }
        else if (c == ',' && !insideQuotes) //if we find a comma and we're not inside quotes then we save the data we found and reset our string
        {
            fields.push_back(current);
            current.clear();
        }
        else //adds the character to the current string
        {
            current += c;
        }
    }

    fields.push_back(current); //adds the string to fields after the loop is finished
    return fields;
}

//This reads the csv file, cleans and trims the data where needed, converts strings to numerical value and builds a vector of Car objects
vector<Car> loadCarsFromCSV(const string& filename) 
{
    vector<Car> cars; //creates a vector of Car objects to store each line
    ifstream file(filename);

    if (!file.is_open()) 
    {
        cerr << "Cannot open CSV file " << filename << "\n";
        return cars;
    }

    string line;

    //Skips the header row in the csv
    getline(file, line);

    while (getline(file, line)) 
    {
        if (line.empty()) //skips blank lines
        {
            continue;
        }

        vector<string> f = splitCSV(line);
        for (auto& field : f) //separates the columns in each line and sends them to the trim function
        {
            field = trim(field);
        }

        if (f.size() < 10)
        {
            cerr << "Incorrect line formatting: " << line << "\n";
            continue;
        }


        //Converts the numerical data to integers
        int cc = parseIntField(f[3]);
        int horsepower = parseIntField(f[4]);
        int topSpeed = parseIntField(f[5]);
        int zeroToHundred = parseIntField(f[6]);
        int price = parseIntField(f[7]);
        int seats = parseIntField(f[9]);

        //Creates a Car object using the data we just collected
        cars.emplace_back
        (
            f[0], 
            f[1], 
            f[2],
            cc, 
            horsepower, 
            topSpeed,
            zeroToHundred, 
            price,
            f[8], 
            seats
        );
    }

    return cars;
}
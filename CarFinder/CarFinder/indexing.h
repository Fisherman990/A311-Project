#pragma once
#include <map>
#include <unordered_map>
#include <vector>
#include "Car.h"
#include "sort.h"

// =========================
// Creatings a binary search tree structure
// CarBST will use this to sort through specific min-max values
// =========================

struct BSTNode 
{
    int key;
    vector<Car*> cars;
    BSTNode* left = nullptr;
    BSTNode* right = nullptr;

    BSTNode(int k) : key(k), left(nullptr), right(nullptr) {}
};

class CarBST 
{
public:
    BSTNode* root = nullptr;

    void insert(int key, Car* car); //This function works with insertNode to take an int value and ptr and inserts a car into the bst.
    void rangeQuery(int minVal, int maxVal, vector<Car*>& output); //This works with rangeSearch to takes a min and max value and then searches for any car in the given vector that falls within it's range

private:
    void insertNode(BSTNode*& node, int key, Car* car);
    void rangeSearch(BSTNode* node, int minVal, int maxVal, vector<Car*>& output);
};

// ===================================================
// This assigns each column in the car data csv to their relevent data structures
// I chose BSTs for numerical values where you'd want to specify a minimum and maximum value
// The rest of the data uses maps 
// ===================================================

struct CarIndexes 
{
    //ordered maps
    map<string, vector<Car*>> byCompany;
    map<string, vector<Car*>> byFuel;
    map<string, vector<Car*>> byName;

    //unordered maps
    unordered_map<int, vector<Car*>> bySeats;
    unordered_map<int, vector<Car*>> byHorsepower;

    //BSTs
    CarBST priceBST;
    CarBST hpBST;
    CarBST ccBST;
    CarBST topSpeedBST;

    // Build all indexes from a car list
    void build(const vector<Car*>& cars);
};
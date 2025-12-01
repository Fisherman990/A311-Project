#include "indexing.h"
#include "search.h"


//Allows inseration into the car binary search tree
void CarBST::insert(int key, Car* car) 
{
    insertNode(root, key, car);
}

//Helper for the insert function, this makes sure the tree is formatted correctly
void CarBST::insertNode(BSTNode*& node, int key, Car* car) 
{
    if (!node) 
    {
        node = new BSTNode(key);
        node->cars.push_back(car);
        return;
    }

    if (key < node->key)
    {
        insertNode(node->left, key, car);
    }
    else if (key > node->key)
    {
        insertNode(node->right, key, car);
    }
    else
    {
        node->cars.push_back(car);
    }
}


void CarBST::rangeQuery(int minVal, int maxVal, vector<Car*>& output)
{
    rangeSearch(root, minVal, maxVal, output);
}


//Works with rangeQuery to find the data that matches our search in the BST
void CarBST::rangeSearch(BSTNode* node, int minVal, int maxVal, vector<Car*>& output) 
{
    if (!node) 
    {
        return;
    }

    if (node->key >= minVal) //checks the left branch if the key is greater than our min value
    {
        rangeSearch(node->left, minVal, maxVal, output);
    }

    if (node->key >= minVal && node->key <= maxVal) //add all cars to the output vector while the key is inside the range
    {
        for (Car* c : node->cars) output.push_back(c);
    }

    if (node->key <= maxVal)//checks the right branch if the key is less than than our max value
    {
        rangeSearch(node->right, minVal, maxVal, output);
    }
}


//This function inserts each field in every car into the relevent data structure to improve our searching and sorting efficiency
void CarIndexes::build(const vector<Car*>& cars) 
{
    for (Car* c : cars) 
    {
        //maps
        byCompany[c->company].push_back(c);
        byFuel[c->fuelType].push_back(c);
        byName[c->name].push_back(c);

        //unordered_maps
        bySeats[c->seats].push_back(c);
        byHorsepower[c->horsepower].push_back(c);

        //BST numeric indexes
        priceBST.insert(c->price, c);
        hpBST.insert(c->horsepower, c);
        ccBST.insert(c->cc, c);
        topSpeedBST.insert(c->topSpeed, c);
    }
}
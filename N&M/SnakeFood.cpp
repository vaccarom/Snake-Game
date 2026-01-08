#include "SnakeFood.h"
#include "MacUILib.h"

Food::Food()
{
    foodPos = objPos(0,0,'f');
    fridge = new objPosArrayList();
}


Food::Food(int x, int y, char symbol)
{
    foodPos = objPos(x,y,symbol);
}

Food::~Food()
{
    delete fridge;
}

Food& Food::operator=(const Food& yum)
{
    if(this == &yum)
        return *this;
    
    foodPos = yum.foodPos;
    *fridge = *yum.fridge;
    return *this;

    
}

const objPosArrayList& Food::getFoodPos() const
{
    return *fridge;
}

void Food::genFood(const objPos& blockOff, int boardX, int boardY)
{

    int fx, fy;
    char fig;

    int acceptable = 0;

    while (!acceptable)
    {
        acceptable = 1;

        fx = rand() % (boardX -2);
        fx++;
        //random x position for food
        fy = rand() % (boardY -2);
        fy++;
        //random y position for food
         
        objPos checkPos(fx,fy,fig);
        //temporary object to check food isnt overlapping
        if (checkPos.isPosEqual(&blockOff)) 
            acceptable = 0;
        //if the space is free use the values for the food
        for (int i = 0; i < fridge->getSize(); i++)
        {
            if((fridge->getElement(i).pos->y == fy)&&(fridge->getElement(i).pos->x == fx))
                acceptable = 0;
        }
    
    }
    
    fig = (rand()%94) + 33;
    //generate random symbol
    while ((fig == 42)||(fig==35)||(fig==43))
        fig = (rand()%94) + 33;
    //make sure its not the same symbol as the snake or walls or powerups
foodPos.setObjPos(fx,fy,fig);

}

void Food::storeFood()
{

    fridge->insertHead(foodPos);
    //Adds new food to the list
}

void Food::clearFood()
{
    for (int i =0; i< FOOD_NUM; i++)
    {
        fridge->removeHead();
    }
    //removes all the food to reset it
}

void Food::deleteFood(int eaten)
{

    fridge->removeBody(eaten);

}

const int Food::getX(int index) const
{

    return fridge->getElement(index).pos->x;

}
const int Food::getY(int index) const
{  

    return fridge->getElement(index).pos->y;

}

const char Food::getS(int index) const
{
   return fridge->getElement(index).symbol; 
}

void Food::powerUp()
{

    foodPos.symbol = '+';
    //Makes the food a powerup

}


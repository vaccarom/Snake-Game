#ifndef SNAKEFOOD_H
#define SNAKEFOOD_H
#define FOOD_NUM 5
#include "objPos.h"
#include <vector>
#include "objPosArrayList.h"



class Food
{

    private:
       objPos foodPos;



       objPosArrayList* fridge;
       //Food storage array


    public:
        Food();
        Food(int x, int y, char symbol);
        ~Food();
        Food& operator=(const Food& yum);

        const objPosArrayList& getFoodPos() const;
        void genFood(const objPos& blockOff, int boardX, int boardY);
        void storeFood();
        void clearFood();
        void deleteFood(int eaten);
        const int getX(int index) const;
        const int getY(int index) const;
        const char getS(int index) const;

        void powerUp();





};















#endif
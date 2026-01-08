#include <iostream>
#include "MacUILib.h"
#include "objPos.h"
#include "GameMechs.h"
#include "Player.h"
#include "SnakeFood.h"
#include "Player.h"
#include <cstdlib>
#include <ctime>
#include <vector>
//MIA- imports for random, time, ad lists

using namespace std;

#define DELAY_CONST 100000


GameMechs* gmp;
Player* player;
Food* fp;


void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);



int main(void)
{

    srand(time(NULL));
    //generate random numbers
    Initialize();

    while((gmp->getExitFlagStatus() == false) && (gmp->getLoseFlagStatus() == false))  
    {
        GetInput();
        RunLogic();
        DrawScreen();
        LoopDelay();
    }

    CleanUp();

}


void Initialize(void)
{
    MacUILib_init();
    MacUILib_clearScreen();

    //creating objects of the main classes
    gmp = new GameMechs;
    fp = new Food;
    player = new Player(gmp,fp);
    
    //intializing food to the board
    for (int i=0; i<FOOD_NUM; i++)
    {
        fp-> genFood(objPos(0,0,'f'),gmp-> getBoardSizeX(), gmp -> getBoardSizeY());
        //MIA- print the initial food 
        if(i==0)
        {
            fp->powerUp();
        }

        fp-> storeFood();
    }
}

void GetInput(void)
{
   
    gmp->clearInput(); //clears input
    if (MacUILib_hasChar()) //checking if there is a new input
    {
        gmp-> setInput(MacUILib_getChar());
    }
    
}

void RunLogic(void)
{
   /* 
    if (gmp->getInput() == 'z') //
    {
        gmp->incrementScore();
    }
    //score debuging key
    else if (gmp-> getInput() == 'x')
    {
        fp-> clearFood();
        for (int i=0; i<FOOD_NUM; i++)
        {
            fp-> genFood(objPos(0,0,'f'),gmp-> getBoardSizeX(), gmp -> getBoardSizeY());
            if(i==0)
            {
                fp->powerUp();
            }
    
            fp-> storeFood();
        }
    }
//MIA- food generation debugging key

*/

    player->updatePlayerDir();
    player->movePlayer();
    //player->checkFood(fp,gmp);



}

void DrawScreen(void)
{
    MacUILib_clearScreen();    

    // getting board parameters
    int i,j,height,width;
    width = gmp->getBoardSizeX();
    height = gmp->getBoardSizeY();

    char gameBoard[height][width]; //creating buffer array

    // adding boarders to buffer array
    for(i=1;i<height-1;i++){
        for(j=1;j<width-1;j++)
            gameBoard[i][j] = ' ';
            //MIA- j=1
    }

    for(i=0;i<height;i++){
        gameBoard[i][0] = '#';
        gameBoard[i][width-1] = '#';
    }


    for(j=1;j<width-1;j++){
        gameBoard[0][j] = '#';
        gameBoard[height-1][j] = '#';
    }

    //adding food to buffer array
    for (int i = 0; i < FOOD_NUM; i++)
    {
        gameBoard[fp->getY(i)][fp->getX(i)] = fp->getS(i);
    }

    //adding snake to buffer array
    const objPosArrayList& snakeList = player->getPlayerPos();
    objPos snakeElement;
    for(i=0;i<snakeList.getSize();i++){
        snakeElement = snakeList.getElement(i);
        gameBoard[snakeElement.pos->y][snakeElement.pos->x] = snakeElement.getSymbol();
    }
    
    
    //printing board
    for(i=0;i<height;i++){
        for(j=0;j<width;j++){
            MacUILib_printf("%c",gameBoard[i][j]);
        }
        MacUILib_printf("\n");
    }
    //printing instructions
    MacUILib_printf("Score: %d\nHit + to get 5 bonus points\nPress space to quit", gmp->getScore());

    
} 


void LoopDelay(void)
{
    MacUILib_Delay(DELAY_CONST); // 0.1s delay
}


void CleanUp(void)
{
    MacUILib_clearScreen();    
    //printing apporite end game message
    if(gmp->getLoseFlagStatus()){
        MacUILib_printf("you lost with a score of %d",gmp->getScore());
    }
    else{
        MacUILib_printf("you quit with a score of %d",gmp->getScore());
    }

    MacUILib_uninit();

    delete gmp;

}

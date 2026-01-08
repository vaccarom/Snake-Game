#include "GameMechs.h"
#include "MacUILib.h"


GameMechs::GameMechs()
{
   
    input = 0;
    exitFlag=0;
    loseFlag=0;
    score=0;
    boardSizeX = 30;
    boardSizeY = 15;
}

GameMechs::GameMechs(int boardX, int boardY)
{
    
    input = 0;
    exitFlag=0;
    loseFlag=0;
    score=0;
    boardSizeX = boardX;
    boardSizeY = boardY;
}



GameMechs::~GameMechs()
{
}



GameMechs& GameMechs::operator=(const GameMechs& gp)
{
    if (this == &gp)
    {
        return *this;
    }

    input = gp.input;
    exitFlag = gp.exitFlag;
    loseFlag = gp.loseFlag;
    score = gp.score;
    boardSizeX = gp.boardSizeX;
    boardSizeY = gp.boardSizeY;
    symbol = gp.symbol;
    return *this;
        
}
bool GameMechs::getExitFlagStatus() const
{
    return exitFlag;
}

bool GameMechs::getLoseFlagStatus() const
{
    return loseFlag;
}
    

char GameMechs::getInput() const
{
    return input;
}

int GameMechs::getScore() const
{
    return score;
}

void GameMechs::incrementScore()
{
    score++;
}

int GameMechs::getBoardSizeX() const
{
    return boardSizeX;
}

int GameMechs::getBoardSizeY() const
{
    return boardSizeY;
}


void GameMechs::setExitTrue()
{
    exitFlag = 1;
}

void GameMechs::setLoseFlag()
{
    loseFlag = 1;
}

void GameMechs::setInput(char this_input)
{
    input = this_input;
}

void GameMechs::clearInput()
{
    input = 0;
}




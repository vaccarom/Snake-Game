#include "Player.h"
#include "GameMechs.h"


Player::Player(GameMechs* thisGMRef,Food* thisFood)
{
    mainGameMechsRef = thisGMRef; 
    gameFood = thisFood;
    snake = new objPosArrayList(); //might be cooked
    myDir = STOP;

    //getting board parameters
    boardX = mainGameMechsRef->getBoardSizeX();
    boardY = mainGameMechsRef->getBoardSizeY(); 

    //creating the snake head
    objPos startingHead(boardX/2,boardY/2,'*'); 
    snake->insertHead(startingHead);

    //intalizing direction
    myDir = STOP;
    
}


Player::~Player()
{
    delete snake; //cleaning up array
    
}

const objPosArrayList& Player::getPlayerPos() const
{
    return *snake; //returning objarraylist
}

void Player::updatePlayerDir() 
{   
    if(mainGameMechsRef->getInput() != 0){
    switch (mainGameMechsRef->getInput()) { //checks if enum should be changed based on input and current direction
        case ' ': 
            mainGameMechsRef->setExitTrue(); //game exit
            break;
        case 'w': //switching Move Directions
            if(!(myDir == DOWN)){
                    myDir = UP;
                }
            break;
        case 's':
                if(!(myDir == UP)){
                    myDir = DOWN;
                }
            break;
        case 'd':
                if (!(myDir == LEFT)){
                    myDir = RIGHT;
                }
            break;
        case 'a':
                if(!(myDir == RIGHT)){
                    myDir = LEFT;
                }
            break;    
        default:
            //myDir = STOP;
            break;
        }
    }
    mainGameMechsRef->setInput(0); //clearing input to null value
}

void Player::movePlayer() {
    //getting current postions
    currentPosition = snake->getHeadElement();
    int X = currentPosition.pos->x;
    int Y = currentPosition.pos->y;



    switch (myDir) //iterates position for next head
        {
        case LEFT:
            X--;
            break;
        case RIGHT:
            X++;
            break;
        case UP:
            Y--;
            break;
        case DOWN:
            Y++;
        break;
        case STOP:
        default:
            break;
    }
    
    //wraps snake around at boundaries
    if(X > (boardX-2)){  
        X = 1;
    }
    else if (X < 1){
        X = boardX-2;
    }
    if (Y<1){ 
        Y = boardY-2;
    }
    else if(Y>(boardY-2)){
        Y = 1;
    }

    //adds head to snake
    if(myDir!=STOP){
        objPos newHead(X,Y,currentPosition.getSymbol()); //creates an position object where the next head should be
        
        snake->insertHead(newHead); // 

        //checks if tail should be removed 
        if(!checkFood()){
            snake->removeTail();
        } 
        //checks if snake is now dead
        if(checkCollisions()){
            mainGameMechsRef->setLoseFlag();
            mainGameMechsRef->setExitTrue();
        }
    }

}

// More methods to be added

bool Player::checkFood()
{
    
    const objPosArrayList& fridge = gameFood->getFoodPos(); //gets food array

    int acceptable = 0;

int i;
    for (i = 0; i < gameFood->getFoodPos().getSize(); i++) //checks for collission with each food item
    {
        if ((gameFood->getX(i) == currentPosition.pos->x) && (gameFood->getY(i) == currentPosition.pos->y))
        {
            acceptable = 1;
            break;
        }
    }
    //check if the snake hits any of the foods

    if (acceptable)
    {
        if(gameFood->getS(i)=='+') //iterates score if by bonus amount
        {
            for(int j =0; j< 5; j++)
            {
                mainGameMechsRef->incrementScore();
            }
            gameFood->deleteFood(i);
            gameFood->genFood(objPos(0,0,'f'),mainGameMechsRef-> getBoardSizeX(), mainGameMechsRef -> getBoardSizeY());
            gameFood->powerUp();
            gameFood->storeFood();
            return false;
        } //adds next food to board
        mainGameMechsRef->incrementScore(); //iterates score if food is hit
        gameFood->deleteFood(i);
        gameFood->genFood(objPos(0,0,'f'),mainGameMechsRef-> getBoardSizeX(), mainGameMechsRef -> getBoardSizeY());
        gameFood->storeFood();
        return true;
    }
    else{
        return false;
    }
    

}

bool Player::checkCollisions(){
    
    int X = snake->getHeadElement().pos->x;
    int Y = snake->getHeadElement().pos->y;

    for(int i=1; i<snake->getSize();i++){ //checks if head element has collided with any other element
        if(X == snake->getElement(i).pos->x && Y == snake->getElement(i).pos->y)
            return true;
    }
    return false;
}
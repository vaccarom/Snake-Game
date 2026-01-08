#include "objPosArrayList.h"
#include <iostream>

// Check lecture contents on general purpose array list construction, 
// and modify it to support objPos array list construction.

using namespace std;
//MIA

objPosArrayList::objPosArrayList()
{
    
    listSize = 0; // empty list
    arrayCapacity = ARRAY_MAX_CAP;
    aList = new objPos[arrayCapacity]; 
    for(int i=0;i<ARRAY_MAX_CAP;i++){
        aList[i] = objPos(); // creates empty objects in each array position
    }
}

objPosArrayList::~objPosArrayList()
{
    delete[] aList;
}

int objPosArrayList::getSize() const
{
    return listSize; 
}

void objPosArrayList::insertHead(objPos thisPos) 
{   
    if(listSize<arrayCapacity){ //shifts objs down and adds in object at index[0]
        for(int i=listSize-1;i>=0;i--){
            aList[i+1] = aList[i];
        }
        aList[0] = thisPos;
        listSize++;
    }
    else{
        throw std::runtime_error("Array is out of space for head"); 
    }
}

void objPosArrayList::insertTail(objPos thisPos)
{
    if(listSize<arrayCapacity){ //appends tail to last filled position of the array
        aList[listSize] = thisPos;
        listSize++;
    }
    else{
        throw std::runtime_error("Array is out of space for tail"); 
    }
}

void objPosArrayList::removeHead()
{
    if(listSize>0){ //removes head object then shifts all objects down
    for(int i=1;i<listSize;i++){
        aList[i-1] = aList[i];
    }
    listSize--;
    aList[listSize] = objPos(); //clears the extra copy of the last object
    }   
    else{
        throw std::runtime_error("Array is alredy Empty no head to remove");
    }
}

void objPosArrayList::removeTail()
{
    if(listSize>0){
        listSize--;
        aList[listSize] = objPos();
    } 
    else{
        throw std::runtime_error("Array is alredy Empty no tail to remove");
    }
}

objPos objPosArrayList::getHeadElement() const
{
    
    return aList[0].getObjPos();
}

objPos objPosArrayList::getTailElement() const
{
    return aList[listSize-1].getObjPos();
}

objPos objPosArrayList::getElement(int index) const
{   
    if(index<arrayCapacity){
    return aList[index].getObjPos();
    }
    else{
        throw std::runtime_error("Index is not intalized in array");;
    }
}

void objPosArrayList::removeBody(int index)
{

    for (int i = index; i< listSize; i++)
    {
        aList[i] = aList[i+1];
    }
    //MIA- copies over the unwanted item
    listSize--; 
    aList[listSize] = objPos();
    //MIA- shrink the list size and make the last value empty

}



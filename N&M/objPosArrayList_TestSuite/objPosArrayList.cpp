#include "objPosArrayList.h"

// Check lecture contents on general purpose array list construction, 
// and modify it to support objPos array list construction.

objPosArrayList::objPosArrayList()
{
    
    listSize = 0;
    arrayCapacity = ARRAY_MAX_CAP;
    aList = new objPos[arrayCapacity]; 
    for(int i=0;i<ARRAY_MAX_CAP;i++){
        aList[i] = objPos();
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
    if(listSize<arrayCapacity){ //NATHAN shifts objs down and adds in object at index[0]
        for(int i=listSize-1;i>=0;i--){
            aList[i+1] = aList[i];
        }
        aList[0] = thisPos;
        listSize++;
    }
    else{
        //throw error
    }
}

void objPosArrayList::insertTail(objPos thisPos)
{
    if(listSize<arrayCapacity){ //NATHAN appends tail to last filled position of the array
        aList[listSize] = thisPos;
        listSize++;
    }
    else{
        //throw error
    }
}

void objPosArrayList::removeHead()
{
    if(listSize>0){
    for(int i=1;i<listSize;i++){
        aList[i-1] = aList[i];
    }
    listSize--;
    aList[listSize] = objPos();
    }   
    else{
        //throw error: nothing to remove
    }
}

void objPosArrayList::removeTail()
{
    listSize--;
    aList[listSize] = objPos();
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
        //throw error
    }
}
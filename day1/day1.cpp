//
//  day1.cpp
//  aoc2026
//
//  Created by David Laskey on 12/23/26.
//

#include "utils.h"
#include "day1.h"

#define FIRST 0
#define SECOND 1
#define THIRD 2

void run_part_one(int *countMap)
{
    int highestIndices[3] = {0};
    for (int currentIndex = 0; currentIndex < 1000; ++currentIndex)
    {
        int numTimes = countMap[currentIndex];
        
        int firstIndex = highestIndices[FIRST];
        int secondIndex = highestIndices[SECOND];
        int thirdIndex = highestIndices[THIRD];
        
        if (countMap[firstIndex] < numTimes)
        {
            highestIndices[THIRD] = highestIndices[SECOND];
            highestIndices[SECOND] = highestIndices[FIRST];
            highestIndices[FIRST] = currentIndex;
        }
        else if(countMap[secondIndex] < numTimes)
        {
            highestIndices[THIRD] = highestIndices[SECOND];
            highestIndices[SECOND] = currentIndex;
        }
        else if (countMap[thirdIndex] < numTimes)
        {
            highestIndices[THIRD] = currentIndex;
        }
    }
    
    int firstIndex = highestIndices[FIRST];
    int secondIndex = highestIndices[SECOND];
    int thirdIndex = highestIndices[THIRD];
    
    int valueFirst = countMap[firstIndex];
    int valueSecond = countMap[secondIndex];
    int valueThird = countMap[thirdIndex];
    
    int total = firstIndex * secondIndex * thirdIndex;
    
    printf("%d: %d\n", firstIndex, valueFirst);
    printf("%d: %d\n", secondIndex, valueSecond);
    printf("%d: %d\n", thirdIndex, valueThird);
    printf("day one pt.1 answer: %d * %d * %d = %d\n", firstIndex, secondIndex, thirdIndex, total);
}

void run_part_two(int *countMap)
{
    int lowestIndices[3] = {-1};
    for (int currentIndex = 0; currentIndex < 1000; ++currentIndex)
    {
        int numTimes = countMap[currentIndex];
        if (numTimes == 0)
            continue;
        
        int firstIndex = lowestIndices[FIRST];
        int secondIndex = lowestIndices[SECOND];
        int thirdIndex = lowestIndices[THIRD];
        
        if (firstIndex == -1 || countMap[firstIndex] > numTimes)
        {
            lowestIndices[THIRD] = lowestIndices[SECOND];
            lowestIndices[SECOND] = lowestIndices[FIRST];
            lowestIndices[FIRST] = currentIndex;
        }
        else if(secondIndex == - 1 || countMap[secondIndex] > numTimes)
        {
            lowestIndices[THIRD] = lowestIndices[SECOND];
            lowestIndices[SECOND] = currentIndex;
        }
        else if (thirdIndex == -1 || countMap[thirdIndex] > numTimes)
        {
            lowestIndices[THIRD] = currentIndex;
        }
    }
    
    int firstIndex = lowestIndices[FIRST];
    int secondIndex = lowestIndices[SECOND];
    int thirdIndex = lowestIndices[THIRD];
    
    int valueFirst = countMap[firstIndex];
    int valueSecond = countMap[secondIndex];
    int valueThird = countMap[thirdIndex];
    
    int total = firstIndex * secondIndex * thirdIndex;
    
    printf("%d: %d\n", firstIndex, valueFirst);
    printf("%d: %d\n", secondIndex, valueSecond);
    printf("%d: %d\n", thirdIndex, valueThird);
    printf("day one pt.2 answer: %d * %d * %d = %d\n", firstIndex, secondIndex, thirdIndex, total);
}

void run_day1()
{
    const char *fileToLoad = "/Users/dlask/Documents/projects/advent-of-code-2026/day1/files/aoc1.txt";
    int fileLength = 0;
    char *text = (char *)utils_read_file(fileToLoad, &fileLength);
    
    int countMap[1000] = {0};
    char *ptr = std::strtok(text, "\n");
    while(ptr != NULL)
    {
        int numberIndex = atoi(ptr);
        countMap[numberIndex]++;
        
        ptr = std::strtok(NULL, "\n");
    }
    
    run_part_one(countMap);
    run_part_two(countMap);
    
    free(text);
}

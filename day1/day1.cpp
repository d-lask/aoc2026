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

void run_day1()
{
    const char *fileToLoad = "/Users/dlask/Documents/projects/advent-of-code-2026/day1/files/aoc1.txt";
    int32_t fileLength = 0;
    char *text = (char *)utils_read_file(fileToLoad, &fileLength);
    
    int countMap[1000] = {0};
    int highestIndices[3] = {0};
    
    char *ptr = std::strtok(text, "\n");
    while(ptr != NULL)
    {
        int numberIndex = atoi(ptr);
        countMap[numberIndex]++;
        
        ptr = std::strtok(NULL, "\n");
    }
    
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
    printf("day one answer: %d * %d * %d = %d\n", firstIndex, secondIndex, thirdIndex, total);
}

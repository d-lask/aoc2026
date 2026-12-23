//
//  day4.cpp
//  aoc2026
//
//  Created by David Laskey on 12/23/26.
//

#include "utils.h"
#include "day4.h"

void run_day4()
{
    const char *fileToLoad = "/Users/dlask/Documents/projects/advent-of-code-2026/day4/files/aoc4.txt";
    int fileLength = 0;
    char *text = (char *)utils_read_file(fileToLoad, &fileLength);
    
    free(text);
    
    printf("hello day 4\n");
}

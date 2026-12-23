//
//  day3.cpp
//  aoc2026
//
//  Created by David Laskey on 12/23/26.
//

#include "utils.h"
#include "day3.h"

void run_day3()
{
    const char *fileToLoad = "/Users/dlask/Documents/projects/advent-of-code-2026/day3/files/aoc3.txt";
    int fileLength = 0;
    char *text = (char *)utils_read_file(fileToLoad, &fileLength);
    
    free(text);
}

//
//  day1.cpp
//  aoc2026
//
//  Created by David Laskey on 12/23/26.
//

#include "utils.h"
#include "day2.h"

void run_day2()
{
    const char *fileToLoad = "/Users/dlask/Documents/projects/advent-of-code-2026/day2/files/aoc2.txt";
    int32_t fileLength = 0;
    char *text = (char *)utils_read_file(fileToLoad, &fileLength);
    
    printf("%s", text);
}

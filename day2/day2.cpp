//
//  day1.cpp
//  aoc2026
//
//  Created by David Laskey on 12/23/26.
//

#include "utils.h"
#include "day2.h"

#define RED 0
#define ORANGE 1
#define YELLOW 2
#define GREEN 3
#define BLUE 4
#define VIOLET 5

#define TOTAL_WAYPOINTS 6

void run_day2()
{
    const char *fileToLoad = "/Users/dlask/Documents/projects/advent-of-code-2026/day2/files/aoc2.txt";
    int fileLength = 0;
    char *text = (char *)utils_read_file(fileToLoad, &fileLength);
    
    printf("%s\n\n", text);
    
    int currentWaypoint = RED;
    int totalDistance = 0;
    for (int i = 0; i < fileLength; i++)
    {
        char nextInstruction = text[i];
        int nextWaypoint = -1;
        switch(nextInstruction)
        {
            case 'r': nextWaypoint = RED; break;
            case 'o': nextWaypoint = ORANGE; break;
            case 'y': nextWaypoint = YELLOW; break;
            case 'g': nextWaypoint = GREEN; break;
            case 'b': nextWaypoint = BLUE; break;
            case 'v': nextWaypoint = VIOLET; break;
            default: continue;
        }
        
        int distance = nextWaypoint - currentWaypoint;
        if (distance <= 0)
            distance += TOTAL_WAYPOINTS;
        
        totalDistance += distance;
        currentWaypoint = nextWaypoint;
    }
    
    printf("Total Distance: %d\n", totalDistance);
}

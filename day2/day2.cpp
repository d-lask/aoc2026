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

void travel_distance(int programID, int startWaypoint, char *instructions, int length)
{
    int currentWaypoint = startWaypoint;
    int totalDistance = 0;
    for (int i = 0; i < length; i++)
    {
        char nextInstruction = instructions[i];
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
    
    printf("Program ID: %d, Total Distance: %d\n", programID, totalDistance);
}

void maximize_distance(int startWaypoint, char *source, char *destination, int length)
{
    // Total number of all waypoints
    int countMap[TOTAL_WAYPOINTS] = {0};
    for(int i = 0; i < length; i++)
    {
        char nextInstruction = source[i];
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
        countMap[nextWaypoint]++;
    }
    
    // Sequence in most optimal way
    int currentIndex = 0;
    int currentWaypoint = startWaypoint;
    for (int processedCount = 0; processedCount < TOTAL_WAYPOINTS; ++processedCount)
    {
        int totalInstructions = countMap[currentWaypoint];
        if (totalInstructions > 0)
        {
            char instruction = ' ';
            switch(currentWaypoint)
            {
                case RED: instruction = 'r'; break;
                case ORANGE: instruction = 'o'; break;
                case YELLOW: instruction = 'y'; break;
                case GREEN: instruction = 'g'; break;
                case BLUE: instruction = 'b'; break;
                case VIOLET: instruction = 'v'; break;
            }
            
            for (int i = 0; i < totalInstructions; i++)
            {
                destination[currentIndex] = instruction;
                currentIndex++;
            }
            
            // flush out all instructions for this waypoint
            countMap[currentWaypoint] = 0;
        }
        
        // try stepping back to the furthest point away from the current position and see if any points exist
        currentWaypoint = ((currentWaypoint - 1) + TOTAL_WAYPOINTS) % TOTAL_WAYPOINTS;
    }
}

void run_day2()
{
    const char *fileToLoad = "/Users/dlask/Documents/projects/advent-of-code-2026/day2/files/aoc2.txt";
    int fileLength = 0;
    char *text = (char *)utils_read_file(fileToLoad, &fileLength);
    
    // Part One
    travel_distance(1, RED, text, fileLength);
    
    // Part Two
    char *maximized = (char *)malloc(fileLength);
    maximize_distance(RED, text, maximized, fileLength);
    
    // TODO: Rearrange instructions, then run travel_distance
    travel_distance(2, RED, maximized, fileLength);
    
    free(maximized);
}

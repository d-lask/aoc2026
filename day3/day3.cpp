//
//  day3.cpp
//  aoc2026
//
//  Created by David Laskey on 12/23/26.
//

#include "utils.h"
#include "day3.h"

struct Grid
{
    int sizeX;
    int sizeY;
    bool *data;
};

bool get_grid_value(Grid grid, int x, int y)
{
    if (x >= grid.sizeX || y >= grid.sizeY)
        return false;
    
    int index = x + (grid.sizeX * y);
    return grid.data[index];
}

void set_grid_value(Grid grid, int x, int y, bool value)
{
    if (x >= grid.sizeX || y >= grid.sizeY)
        return;
    
    int index = x + (grid.sizeX * y);
    grid.data[index] = value;
}

int count_squares_in_grid(Grid grid, int squareSize)
{
    int squareCount = 0;
    for (int y = 0; y < grid.sizeY; ++y)
    {
        for (int x = 0; x < grid.sizeX; ++x)
        {
            int xEdge = x + squareSize;
            int yEdge = y + squareSize;
            
            if (get_grid_value(grid, x, y)
             && get_grid_value(grid, xEdge, y)
             && get_grid_value(grid, x, yEdge)
             && get_grid_value(grid, xEdge, yEdge))
            {
                squareCount++;
            }
        }
    }
    return squareCount;
}

int count_squares_in_grid_with_rotation(Grid grid, int squareSize)
{
    int squareCount = 0;
    int squareSizeAdjusted = squareSize - 1;
    for (int y = 0; y < grid.sizeY; ++y)
    {
        for (int x = 0; x < grid.sizeX; ++x)
        {
            for (int rotation = 0; rotation < squareSizeAdjusted; ++rotation)
            {
                int xEdge = x + squareSizeAdjusted;
                int yEdge = y + squareSizeAdjusted;
                
                if (get_grid_value(grid, x + rotation, y)
                 && get_grid_value(grid, xEdge, y + rotation)
                 && get_grid_value(grid, x, yEdge - rotation)
                 && get_grid_value(grid, xEdge - rotation, yEdge))
                {
                    squareCount++;
                }
            }
        }
    }
    
    //printf("Size %d: %d\n", squareSize, squareCount);
    return squareCount;
}

Grid build_grid(char *text, int fileLength)
{
    int sizeX = 0;
    int sizeY = 0;
    
    char *textCopy = (char *)malloc(fileLength);
    memcpy(textCopy, text, fileLength);
    
    // confirm size
    char *ptr = std::strtok(text, "\n");
    while(ptr != NULL)
    {
        sizeX++;
        sizeY = (int)strlen(ptr);
        ptr = std::strtok(NULL, "\n");
    }
    
    int totalElements = sizeX * sizeY;
    
    Grid newGrid;
    newGrid.sizeX = sizeX;
    newGrid.sizeY = sizeY;
    newGrid.data = (bool *)malloc(totalElements* sizeof(bool));
    
    char *readPtr = std::strtok(textCopy, "\n");
    int row = 0;
    while(readPtr != NULL)
    {
        for (int column = 0; column < sizeX; ++column)
        {
            char element = readPtr[column];
            bool isTree = element == '#';
            set_grid_value(newGrid, row, column, isTree);
        }
        row++;
        readPtr = std::strtok(NULL, "\n");
    }
    free(textCopy);
    
    return newGrid;
}

void run_part_one(Grid grid)
{
    int totalSquares = 0;
    for (int size = 2; size < grid.sizeX; ++size)
    {
        totalSquares += count_squares_in_grid(grid, size);
    }
    
    printf("Part One, Total Squares: %d\n", totalSquares);
}

void run_part_two(Grid grid)
{
    int totalSquares = 0;
    for (int size = 2; size <= grid.sizeX; ++size)
    {
        totalSquares += count_squares_in_grid_with_rotation(grid, size);
    }
    
    printf("Part Two, Total Squares: %d\n", totalSquares);
}

void run_day3()
{
    const char *fileOne = "/Users/dlask/Documents/projects/advent-of-code-2026/day3/files/test-rotation-small-3.txt";
    const char *fileTwo = "/Users/dlask/Documents/projects/advent-of-code-2026/day3/files/aoc3.txt";
   
    int fileLength = 0;
    char *text = (char *)utils_read_file(fileOne, &fileLength);
    Grid gridOne = build_grid(text, fileLength);
    free(text);
    text = NULL;
    
    text = (char *)utils_read_file(fileTwo, &fileLength);
    Grid gridTwo = build_grid(text, fileLength);
    free(text);
    text = NULL;
    
    run_part_one(gridOne);
    run_part_two(gridTwo);
}

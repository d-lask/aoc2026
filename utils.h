//
//  utils.h
//  aoc2026
//
//  Created by David Laskey on 12/23/26.
//

#include <CoreFoundation/CoreFoundation.h>
#include <Foundation/Foundation.h>

#include <cstring>
#include <cstdio>

void *utils_read_file(const char *filePath, int32_t *outSize);

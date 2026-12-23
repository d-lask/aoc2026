//
//  utils.cpp
//  aoc2026
//
//  Created by David Laskey on 12/23/26.
//
#include "utils.h"

void *utils_read_file(const char *filePath, int32_t *outSize)
{
    NSError *err;
    NSDataReadingOptions readOptions = NSDataReadingMappedAlways;
    NSData *file = [[NSData alloc] initWithContentsOfFile: [NSString stringWithUTF8String : filePath] options: readOptions error: &err];
    
    if(file == nil) {
        printf("Error: %s\n", [[err description] UTF8String]);
    }
    
    uint64_t fileSize = [file length] + 1;
    void *pBuffer = malloc(fileSize);

    memcpy(pBuffer, [file bytes], fileSize);
    ((char *)pBuffer)[fileSize - 1] = '\0';
    
    *outSize = static_cast<int32_t>(fileSize);
    return pBuffer;
}

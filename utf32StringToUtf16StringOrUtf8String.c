//in an actual program, the max path size will be user-decided, and there will be one operating system path per file to be opened.
#include <stdint.h>

#define TE_OPERATING_SYSTEM_WINDOWS 0
#define TE_OPERATING_SYSTEM_LINUX 1

#define TE_OPERATING_SYSTEM TE_OPERATING_SYSTEM_WINDOWS  

#if TE_OPERATING_SYSTEM ==  TE_OPERATING_SYSTEM_WINDOWS
#define TE_MAX_PATH 260
#define TE_CHAR uint16_t
#elif TE_OPERATING_SYSTEM == TE_OPERATING_SYSTEM_LINUX
#define TE_MAX_PATH 4096
#define TE_CHAR uint8_t
#endif

#define TE_RETURN_SUCCESS 0
#define TE_RETURN_FAILURE 1
#define TE_RETURN_UNDEFINED 2

#define TE_UTF32_FORWARD_SLASH 0b00000000'00000000'00000000'00101111

#define TE_WINDOWS_SLASH 0b00000000'01011100
#define TE_LINUX_SLASH 0b00101111

struct te_Program { //use calloc to allocate
  uint32_t pathUtf32[TE_MAX_PATH];
  TE_CHAR pathOperatingSystem[TE_MAX_PATH];
};

int utf32StringToUtf16String(struct te_Program* program) {
  int returnValue = TE_RETURN_UNDEFINED;
  for(size_t utf32Index = UINTMAX_C(0), utf16Index = UINTMAX_C(0); returnValue == TE_RETURN_UNDEFINED; ++utf32Index) {
    if(program->pathUtf32[utf32Index] == UINT32_C(0b00000000'00000000'00000000'00000000)) //if the current utf32 character is the null byte, tell the loop to stop after writing it to the utf16 string
      returnValue = TE_RETURN_SUCCESS;
    if(program->pathUtf32[utf32Index] == UINT32_C(TE_UTF32_FORWARD_SLASH))
      program->pathOperatingSystem[utf16Index] = UINT16_C(TE_WINDOWS_SLASH);
    else if(program->pathUtf32[utf32Index] <= UINT32_C(0b00000000'00000000'11111111'11111111)) //if the current utf32 character is within the range of the lower 16 bits, just copy it
      program->pathOperatingSystem[utf16Index++] = (uint16_t)program->pathUtf32[utf32Index];
    else { //if the current utf32 character requires 32 bits to represent
      program->pathUtf32[utf32Index] -= UINT32_C(0b00000000'00000001'00000000'00000000);
      program->pathOperatingSystem[utf16Index++] = (uint16_t)((program->pathUtf32[utf32Index] >> 10) + UINT32_C(0b00000000'00000000'11011000'00000000));
      program->pathOperatingSystem[utf16Index++] = (uint16_t)((program->pathUtf32[utf32Index] & UINT32_C(0b00000000'00000000'00000011'11111111)) + UINT32_C(0b00000000'00000000'11011100'00000000));
    }
    if((utf32Index >= 260) || (utf16Index > 260)) //if the length of either string exceeds 260 return an error
      returnValue = TE_RETURN_FAILURE;
  }
  return returnValue;
}

int utf32StringToUtf8String(struct te_Program* program) {
  int returnValue = TE_RETURN_UNDEFINED;
  for(size_t utf32Index = UINTMAX_C(0), utf8Index = UINTMAX_C(0); returnValue == TE_RETURN_UNDEFINED; ++utf32Index) {
    if(program->pathUtf32[utf32Index] == UINT32_C(0b00000000'00000000'00000000'00000000)) //if the current utf32 character is the null byte, tell the loop to stop after writing it to the utf16 string
      returnValue = TE_RETURN_SUCCESS;
    if(program->pathUtf32[utf32Index] == UINT32_C(TE_UTF32_FORWARD_SLASH))
      program->pathOperatingSystem[utf8Index] = UINT8_C(TE_LINUX_SLASH);
    else if(program->pathUtf32[utf32Index] <= UINT32_C(0b00000000'00000000'00000000'01111111)) //if the current utf32 character is within the range of a 1 byte utf8 character, just copy it
      program->pathOperatingSystem[utf8Index++] = (uint8_t)program->pathUtf32[utf32Index];
    else if(program->pathUtf32[utf32Index] <= UINT32_C(0b00000000'00000000'00000111'11111111)) { //if the current utf32 character is within the range of a 2 byte utf8 character
      program->pathOperatingSystem[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'11000000) | (program->pathUtf32[utf32Index] >> 6));
      program->pathOperatingSystem[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | (program->pathUtf32[utf32Index] & UINT32_C(0b00000000'00000000'00000000'00111111)));
    }
    else if(program->pathUtf32[utf32Index] <= UINT32_C(0b00000000'00000000'11111111'11111111)) { //if the current utf32 character is within the range of a 3 byte utf8 character
      program->pathOperatingSystem[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'11100000) | (program->pathUtf32[utf32Index] >> 12));
      program->pathOperatingSystem[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | ((program->pathUtf32[utf32Index] >> 6) & UINT32_C(0b00000000'00000000'00000000'00111111)));
      program->pathOperatingSystem[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | (program->pathUtf32[utf32Index] & UINT32_C(0b00000000'00000000'00000000'00111111)));
    }
    else { //if the current utf32 character is within the range of a 4 byte utf8 character
      program->pathOperatingSystem[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'11110000) | (program->pathUtf32[utf32Index] >> 12));
      program->pathOperatingSystem[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | ((program->pathUtf32[utf32Index] >> 12) & UINT32_C(0b00000000'00000000'00000000'00111111)));
      program->pathOperatingSystem[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | ((program->pathUtf32[utf32Index] >> 6) & UINT32_C(0b00000000'00000000'00000000'00111111)));
      program->pathOperatingSystem[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | (program->pathUtf32[utf32Index] & UINT32_C(0b00000000'00000000'00000000'00111111)));
    }
    if((utf32Index >= 4096) || (utf8Index > 4096)) //if the length of either string exceeds 4096 return an error
      returnValue = TE_RETURN_FAILURE;
  }
  return returnValue;
}

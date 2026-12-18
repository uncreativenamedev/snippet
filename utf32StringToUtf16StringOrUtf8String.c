#include <stdint.h>

#define TE_RETURN_SUCCESS 0
#define TE_RETURN_FAILURE 1
#define TE_RETURN_UNDEFINED 2

int utf32StringToUtf16String(uint32_t* utf32, uint16_t* utf16) {
  int returnValue = TE_RETURN_UNDEFINED;
  for(size_t utf32Index = UINTMAX_C(0), utf16Index = UINTMAX_C(0); returnValue == TE_RETURN_UNDEFINED; ++utf32Index) {
    if(utf32[utf32Index] == UINT32_C(0b00000000'00000000'00000000'00000000)) //if the current utf32 character is the null byte, tell the loop to stop after writing it to the utf16 string
      returnValue = TE_RETURN_SUCCESS;
    if(utf32[utf32Index] <= UINT32_C(0b00000000'00000000'11111111'11111111)) //if the current utf32 character is within the range of the lower 16 bits, just copy it
      utf16[utf16Index++] = (uint16_t)utf32[utf32Index];
    else { //if the current utf32 character requires 32 bits to represent
      utf32[utf32Index] -= UINT32_C(0b00000000'00000001'00000000'00000000);
      utf16[utf16Index++] = (uint16_t)((utf32[utf32Index] >> 10) + UINT32_C(0b00000000'00000000'11011000'00000000));
      utf16[utf16Index++] = (uint16_t)((utf32[utf32Index] & UINT32_C(0b00000000'00000000'00000011'11111111)) + UINT32_C(0b00000000'00000000'11011100'00000000));
    }
    if((utf32Index >= 260) || (utf16Index > 260)) //if the length of either string exceeds 260 return an error
      returnValue = TE_RETURN_FAILURE;
  }
  return returnValue;
}

int utf32StringToUtf8String(uint32_t* utf32, uint8_t* utf8) {
  int returnValue = TE_RETURN_UNDEFINED;
  for(size_t utf32Index = UINTMAX_C(0), utf8Index = UINTMAX_C(0); returnValue == TE_RETURN_UNDEFINED; ++utf32Index) {
    if(utf32[utf32Index] == UINT32_C(0b00000000'00000000'00000000'00000000)) //if the current utf32 character is the null byte, tell the loop to stop after writing it to the utf16 string
      returnValue = TE_RETURN_SUCCESS;
    if(utf32[utf32Index] <= UINT32_C(0b00000000'00000000'00000000'01111111)) //if the current utf32 character is within the range of a 1 byte utf8 character, just copy it
      utf8[utf8Index++] = (uint8_t)utf32[utf32Index];
    else if(utf32[utf32Index] <= UINT32_C(0b00000000'00000000'00000111'11111111)) { //if the current utf32 character is within the range of a 2 byte utf8 character
      utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'11000000) | (utf32[utf32Index] >> 6));
      utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | (utf32[utf32Index] & UINT32_C(0b00000000'00000000'00000000'00111111)));
    }
    else if(utf32[utf32Index] <= UINT32_C(0b00000000'00000000'11111111'11111111)) { //if the current utf32 character is within the range of a 3 byte utf8 character
      utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'11100000) | (utf32[utf32Index] >> 12));
      utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | ((utf32[utf32Index] >> 6) & UINT32_C(0b00000000'00000000'00000000'00111111)));
      utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | (utf32[utf32Index] & UINT32_C(0b00000000'00000000'00000000'00111111)));
    }
    else { //if the current utf32 character is within the range of a 4 byte utf8 character
      utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'11110000) | (utf32[utf32Index] >> 12));
      utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | ((utf32[utf32Index] >> 12) & UINT32_C(0b00000000'00000000'00000000'00111111)));
      utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | ((utf32[utf32Index] >> 6) & UINT32_C(0b00000000'00000000'00000000'00111111)));
      utf8[utf8Index++] = (uint8_t)(UINT32_C(0b00000000'00000000'00000000'10000000) | (utf32[utf32Index] & UINT32_C(0b00000000'00000000'00000000'00111111)));
    }
    if((utf32Index >= 4096) || (utf8Index > 4096)) //if the length of either string exceeds 4096 return an error
      returnValue = TE_RETURN_FAILURE;
  }
  return returnValue;
}

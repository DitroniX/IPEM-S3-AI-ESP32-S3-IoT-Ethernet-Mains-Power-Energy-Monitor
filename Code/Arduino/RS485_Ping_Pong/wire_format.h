/*
  DitroniX | IPEM S3-AI | diagnostic RS485 wire format | 0.1.0-dev.1
  Dave Williams / DitroniX | https://ditronix.net | SPDX-License-Identifier: MIT

  RS485 supplies the electrical link. This ORIGINAL diagnostic protocol adds
  addressed frames, sequence numbers, a length and CRC32. COBS encoding keeps
  zero bytes out of each encoded frame; a zero delimiter permits resynchronising.
  It is not Modbus or DMX, and CRC32 is not authentication or encryption.
*/
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "integrity.h"
namespace wire {
constexpr size_t MAX_PAYLOAD=1024,HEADER=10,CRC_BYTES=4;
constexpr size_t MAX_RAW=HEADER+MAX_PAYLOAD+CRC_BYTES,MAX_ENCODED=MAX_RAW+MAX_RAW/254+2;
constexpr uint8_t VERSION=1,PING=1,DISCOVER=2,SET_RGB=3,DATA=4,RESPONSE=0x80;
using integrity::read16;using integrity::read32;
using integrity::write16;using integrity::write32;using integrity::crc32;
/* Both codecs reject overrun rather than truncating a frame. The caller keeps
 * encoded bytes until the zero delimiter, then validates decoded length/CRC.
 */
inline size_t encode(const uint8_t *input,size_t n,uint8_t *output,size_t capacity){
  if(!capacity)return 0;
  size_t codeAt=0,w=1;uint8_t code=1;
  for(size_t r=0;r<n;++r){
    if(!input[r]){
      output[codeAt]=code;if(w>=capacity)return 0;codeAt=w++;code=1;
    }else{
      if(w>=capacity)return 0;output[w++]=input[r];
      if(++code==0xFF){output[codeAt]=code;if(w>=capacity)return 0;codeAt=w++;code=1;}
    }
  }
  output[codeAt]=code;return w;
}
inline size_t decode(const uint8_t *input,size_t n,uint8_t *output,size_t capacity){
  size_t r=0,w=0;
  while(r<n){
    uint8_t code=input[r++];if(!code||size_t(code-1)>n-r||size_t(code-1)>capacity-w)return 0;
    for(uint16_t i=1;i<code;++i)output[w++]=input[r++];
    if(code!=0xFF&&r<n){if(w>=capacity)return 0;output[w++]=0;}
  }
  return w;
}
inline bool selfTest(){
  const uint8_t input[]={0,1,2,0,3},expected[]={1,3,1,2,2,3},invalid[]={3,1};
  uint8_t encoded[16],decoded[16];
  size_t n=encode(input,sizeof input,encoded,sizeof encoded);
  return crc32((const uint8_t*)"123456789",9)==0xCBF43926u && n==sizeof expected &&
    !memcmp(encoded,expected,n) && decode(encoded,n,decoded,sizeof decoded)==sizeof input &&
    !memcmp(decoded,input,sizeof input) && decode(invalid,sizeof invalid,decoded,sizeof decoded)==0;
}
}

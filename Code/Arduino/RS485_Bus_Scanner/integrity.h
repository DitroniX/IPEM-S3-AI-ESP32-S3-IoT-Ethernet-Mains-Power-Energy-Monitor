/* DitroniX.net | byte helpers and accidental-corruption check | MIT.
 * Integers use little-endian byte order. CRC32 is not authentication/encryption.
 */
#pragma once
#include <stdint.h>
#include <stddef.h>
namespace integrity {
inline uint16_t read16(const uint8_t *p){return uint16_t(p[0])|uint16_t(p[1])<<8;}
inline uint32_t read32(const uint8_t *p){return uint32_t(p[0])|uint32_t(p[1])<<8|uint32_t(p[2])<<16|uint32_t(p[3])<<24;}
inline void write16(uint8_t *p,uint16_t n){p[0]=uint8_t(n);p[1]=uint8_t(n>>8);}
inline void write32(uint8_t *p,uint32_t n){for(int i=0;i<4;++i)p[i]=uint8_t(n>>(8*i));}
inline uint32_t crc32(const uint8_t *data,size_t n){
  uint32_t crc=0xFFFFFFFFu;
  for(size_t i=0;i<n;++i){crc^=data[i];for(int bit=0;bit<8;++bit)crc=(crc>>1)^((0u-(crc&1u))&0xEDB88320u);}
  return crc^0xFFFFFFFFu;
}
}

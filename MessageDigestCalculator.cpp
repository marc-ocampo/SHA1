#include "MessageDigestCalculator.hpp"
#include <algorithm>
#include <iostream>

namespace sha1
{

namespace
{
  constexpr uint8_t BIT_MASK_8    = 0xFF;
  constexpr uint32_t INVALID_OUT  = 0xFFFFFFFF;
}

// For debugging purposes only
void print(const std::vector<char>& input)
{
  std::cout << "DBG: ";
  for(auto it = input.begin(); it != input.end(); ++it)
  {
    std::cout << std::hex << (static_cast<uint32_t>(*it)) << " ";
  }
  std::cout << std::endl;
}

MessageDigestCalculator::MessageDigestCalculator(const charv_t& input)
{
  calculateMsgDigest(input);
}

void MessageDigestCalculator::calculateMsgDigest(const charv_t& input)
{
  const auto completeLength = input.size() - (input.size() % ESizeMInBytes);

  for(charv_t::size_type idx = 0; idx < completeLength; idx += ESizeMInBytes)
  {
    fillW(w, input.data() + idx);
    calculatePartOfMsgDigest(w);
  }

  constexpr charv_t::size_type lengthBytes = ELengthBitsInOrigMsg / ELengthBitsInByte;
  const auto remainingLength = input.size() - completeLength;
  const charv_t::size_type finalBlockCount =
    remainingLength + sizeof(SHA1_PADDING) + lengthBytes <= ESizeMInBytes ? 1 : 2;
  const auto finalLengthOffset = finalBlockCount * ESizeMInBytes - lengthBytes;
  std::array<char, ESizeMInBytes * 2> finalBlocks = {};

  std::copy(input.begin() + completeLength, input.end(), finalBlocks.begin());
  finalBlocks[remainingLength] = SHA1_PADDING;

  const uint64_t lengthInBits = static_cast<uint64_t>(input.size()) * ELengthBitsInByte;
  for(charv_t::size_type idx = 0; idx < lengthBytes; ++idx)
  {
    const auto shift = (lengthBytes - 1 - idx) * ELengthBitsInByte;
    finalBlocks[finalLengthOffset + idx] = static_cast<char>(lengthInBits >> shift);
  }

  for(charv_t::size_type idx = 0; idx < finalBlockCount * ESizeMInBytes; idx += ESizeMInBytes)
  {
    fillW(w, finalBlocks.data() + idx);
    calculatePartOfMsgDigest(w);
  }
}

void MessageDigestCalculator::fillW(arrw_t& w, const char* block)
{
  fillWFrom00To15(w, block);
  fillWFrom16To79(w);
}

void MessageDigestCalculator::fillWFrom00To15(arrw_t& w, const char* block)
{
  const uint8_t MULT = sizeof(uint32_t) / sizeof(char);

  for(auto idx = 0u; idx < ESizeWFirstPart; ++idx)
  {
    const auto byteIdx = idx * MULT;
    w[idx] = convertCharToUnsigned(block[byteIdx]);
    w[idx] = (w[idx] << ELengthBitsInByte) | convertCharToUnsigned(block[byteIdx + 1]);
    w[idx] = (w[idx] << ELengthBitsInByte) | convertCharToUnsigned(block[byteIdx + 2]);
    w[idx] = (w[idx] << ELengthBitsInByte) | convertCharToUnsigned(block[byteIdx + 3]);
  }
}

void MessageDigestCalculator::fillWFrom16To79(arrw_t& w)
{
  for(auto idx = static_cast<uint8_t>(ESizeWFirstPart); idx < ESizeW; ++idx)
  {
    const auto expr = w[idx - 3] ^ w[idx - 8] ^ w[idx-14] ^ w[idx - 16];
    w[idx] = circularLeftShift32(expr, 1);
  }
}

void MessageDigestCalculator::calculatePartOfMsgDigest(const arrw_t& w)
{
  uint32_t  a = _h[0],  // RFC 3174 Section 6.1 Step c
            b = _h[1],
            c = _h[2],
            d = _h[3],
            e = _h[4],
            temp = 0;

  for(auto idx = 0u; idx < ESizeW; ++idx)
  {
    temp = circularLeftShift32(a, 5) + sha1Function(idx, b, c, d) + e + w[idx] + sha1KConstants(idx);

    e = d;
    d = c;
    c = circularLeftShift32(b, 30);
    b = a;
    a = temp;
  }

    _h[0] += a;
    _h[1] += b;
    _h[2] += c;
    _h[3] += d;
    _h[4] += e;
}

uint32_t MessageDigestCalculator::convertCharToUnsigned(const char byte)
{
  return (static_cast<uint32_t>(byte) & BIT_MASK_8);
}

uint32_t MessageDigestCalculator::circularLeftShift32(const uint32_t word, const uint8_t byte)
{
  return ((word << byte) | (word >> (ELengthBitsInWord - byte)));
}


uint32_t MessageDigestCalculator::sha1Function(const uint8_t t,
                                               const uint32_t b,
                                               const uint32_t c,
                                               const uint32_t d)
{
  if((t >= 0) && (t <= 19))
  {
    return ((b & c) | ((~b) & d));
  }
  else if((t >= 20) && (t <= 39))
  {
    return (b ^ c ^ d);
  }
  else if((t >= 40) && (t <= 59))
  {
    return ((b & c) | (b & d) | (c & d));
  }
  else if((t >= 60) && (t <= 79))
  {
    return (b ^ c ^ d);
  }
  else
  {
    std::cout << "ERR: No function available for t(" << std::dec << static_cast<int>(t) << ")." << std::endl;
    return INVALID_OUT;
  }
}

uint32_t MessageDigestCalculator::sha1KConstants(const uint8_t t)
{
  if((t >= 0) && (t <= 19))
  {
    return 0x5A827999;
  }
  else if((t >= 20) && (t <= 39))
  {
    return 0x6ED9EBA1;
  }
  else if((t >= 40) && (t <= 59))
  {
    return 0x8F1BBCDC;
  }
  else if((t >= 60) && (t <= 79))
  {
    return 0xCA62C1D6;
  }
  else
  {
    std::cout << "ERR: No constant available for t(" << std::dec << static_cast<int>(t) << ")." << std::endl;
    return INVALID_OUT;
  }
}

} // namespace sha1

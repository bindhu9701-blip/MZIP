#pragma once 
#include<vector>
#include <string>
#include <cstdint>

class BitWriter{
  public:
    void write_bit(bool bit);
    void write_string(const std::string& bits);
    std:: vector<uint8_t> get_packed_bits() const ;

  private:
    std:: vector<uint8_t> buffer;
    uint8_t curr_byte=0;
    int bit_count=0;
};

class BitReader{
  public:
    BitReader(const std:: vector<uint8_t> & data,int total_bits);
    bool read_bit();
    std::string read_bits(int count);
  private:
    const std::vector<uint8_t> & data;
    int total_bits;
    int curr_bit_idx=0;
};

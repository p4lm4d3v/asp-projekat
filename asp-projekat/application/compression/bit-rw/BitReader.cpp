#include "BitReader.h"

namespace compression {

BitReader::BitReader(const Byte* data, const Size size)
    : data_(data),
      size_(size),
      byte_index_(0),
      current_byte_(0),
      bits_left_(0) {
}

bool BitReader::read_bit(Bit& out_bit) {
    if (bits_left_ == 0) {
        if (data_ == nullptr || byte_index_ >= size_) return false;
        current_byte_ = data_[byte_index_++];
        bits_left_ = 8;
    }

    out_bit = (current_byte_ & 0x80U) != 0;
    current_byte_ = static_cast<Byte>(current_byte_ << 1U);
    --bits_left_;
    return true;
}

bool BitReader::read_bits(const int num_bits, Frequency& out_value) {
    if (num_bits < 0 || num_bits > 64) return false;

    Frequency result = 0;
    for (int i = 0; i < num_bits; ++i) {
        Bit bit = false;
        if (!read_bit(bit)) return false;
        result = (result << 1U) | (bit ? Frequency{1} : Frequency{0});
    }

    out_value = result;
    return true;
}

Size BitReader::bytes_consumed() const {
    return byte_index_;
}

Size BitReader::bits_remaining() const {
    return static_cast<Size>(bits_left_) + (size_ - byte_index_) * 8U;
}

}

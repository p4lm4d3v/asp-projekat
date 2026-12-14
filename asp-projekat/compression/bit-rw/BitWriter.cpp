#include "BitWriter.h"

#include <limits>

namespace compression {

BitWriter::BitWriter()
    : buffer_(nullptr),
      size_(0),
      capacity_(0),
      current_byte_(0),
      bits_in_byte_(0),
      failed_(false) {
}

BitWriter::~BitWriter() {
    delete[] buffer_;
}

bool BitWriter::reserve(const Size required) {
    if (required <= capacity_) return true;
    if (required > std::numeric_limits<Size>::max() / sizeof(Byte)) {
        failed_ = true;
        return false;
    }

    Size new_capacity = capacity_ == 0 ? 8 : capacity_;
    while (new_capacity < required) {
        if (new_capacity > std::numeric_limits<Size>::max() / 2) {
            new_capacity = required;
            break;
        }
        new_capacity *= 2;
    }

    auto* new_buffer = new Byte[new_capacity];
    for (Size i = 0; i < size_; ++i)
        new_buffer[i] = buffer_[i];

    delete[] buffer_;
    buffer_ = new_buffer;
    capacity_ = new_capacity;
    return true;
}

bool BitWriter::append_byte(const Byte byte) {
    if (size_ == std::numeric_limits<Size>::max()) {
        failed_ = true;
        return false;
    }
    if (!reserve(size_ + 1)) return false;

    buffer_[size_++] = byte;
    return true;
}

bool BitWriter::write_bit(const Bit bit) {
    if (failed_) return false;

    current_byte_ = static_cast<Byte>(
        (current_byte_ << 1U) | (bit ? 1U : 0U)
    );
    ++bits_in_byte_;

    if (bits_in_byte_ == 8) {
        if (!append_byte(current_byte_)) return false;
        current_byte_ = 0;
        bits_in_byte_ = 0;
    }
    return true;
}

bool BitWriter::write_bits(const Frequency value, const int num_bits) {
    if (num_bits < 0 || num_bits > 64 || failed_) return false;

    for (int i = num_bits - 1; i >= 0; --i) {
        const Bit bit = ((value >> i) & Frequency{1}) != 0;
        if (!write_bit(bit)) return false;
    }
    return true;
}

bool BitWriter::flush() {
    if (failed_) return false;
    if (bits_in_byte_ == 0) return true;

    const int padding = 8 - bits_in_byte_;
    current_byte_ = static_cast<Byte>(current_byte_ << padding);
    if (!append_byte(current_byte_)) return false;

    current_byte_ = 0;
    bits_in_byte_ = 0;
    return true;
}

const Byte* BitWriter::data() const {
    return buffer_;
}

Size BitWriter::size() const {
    return size_;
}

Byte* BitWriter::release(Size& out_size) {
    out_size = size_;
    Byte* result = buffer_;

    buffer_ = nullptr;
    size_ = 0;
    capacity_ = 0;
    current_byte_ = 0;
    bits_in_byte_ = 0;
    failed_ = false;

    return result;
}

}

#include "FileCompressor.h"

#include <bit>
#include <fstream>
#include <limits>

#include "decoding/Encoder.h"
#include "encoding/Decoding.h"

namespace compression {
    namespace {
        constexpr Byte FILE_SIGNATURE = 0xAB;
        constexpr Byte FILE_VERSION = 1;

        bool write_byte(std::ofstream& file, const Byte value) {
            file.put(static_cast<char>(value));
            return file.good();
        }

        bool read_byte(std::ifstream& file, Byte& value) {
            char byte = 0;
            if (!file.get(byte)) return false;
            value = static_cast<Byte>(static_cast<unsigned char>(byte));
            return true;
        }

        bool write_u64(std::ofstream& file, const uint64_t value) {
            for (int i = 0; i < 8; ++i) {
                const Byte byte = static_cast<Byte>((value >> (i * 8)) & 0xFFU);
                if (!write_byte(file, byte)) return false;
            }
            return true;
        }

        bool read_u64(std::ifstream& file, uint64_t& value) {
            uint64_t result = 0;

            for (int i = 0; i < 8; ++i) {
                Byte byte = 0;
                if (!read_byte(file, byte)) return false;
                result |= static_cast<uint64_t>(byte) << (i * 8);
            }

            value = result;
            return true;
        }

        bool write_double(std::ofstream& file, const double value) {
            static_assert(sizeof(double) == sizeof(uint64_t));
            return write_u64(file, std::bit_cast<uint64_t>(value));
        }

        bool read_double(std::ifstream& file, double& value) {
            static_assert(sizeof(double) == sizeof(uint64_t));
            uint64_t representation = 0;
            if (!read_u64(file, representation)) return false;

            value = std::bit_cast<double>(representation);
            return true;
        }

        bool write_params(std::ofstream& file, const GameParams& params) {
            return write_u64(file, params.size)
                && write_u64(file, params.frame_count)
                && write_u64(file, params.game_generator_seed)
                && write_u64(file, params.player_generator_seed)
                && write_double(file, params.probabilities.repeat_action_probability)
                && write_double(file, params.probabilities.deactivation_probability)
                && write_double(file, params.probabilities.activation_probability)
                && write_u64(file, params.starting_frame)
                && write_u64(file, params.ending_frame);
        }

        bool read_params(std::ifstream& file, GameParams& params) {
            return read_u64(file, params.size)
                && read_u64(file, params.frame_count)
                && read_u64(file, params.game_generator_seed)
                && read_u64(file, params.player_generator_seed)
                && read_double(file, params.probabilities.repeat_action_probability)
                && read_double(file, params.probabilities.deactivation_probability)
                && read_double(file, params.probabilities.activation_probability)
                && read_u64(file, params.starting_frame)
                && read_u64(file, params.ending_frame);
        }

        bool write_bytes(std::ofstream& file, const Byte* data, const Size size) {
            if (size == 0) return true;
            if (data == nullptr || size > static_cast<Size>(std::numeric_limits<std::streamsize>::max()))
                return false;

            file.write(reinterpret_cast<const char*>(data), static_cast<std::streamsize>(size));
            return file.good();
        }

        bool read_bytes(std::ifstream& file, Byte* data, const Size size) {
            if (size == 0) return true;
            if (data == nullptr || size > static_cast<Size>(std::numeric_limits<std::streamsize>::max()))
                return false;

            file.read(reinterpret_cast<char*>(data), static_cast<std::streamsize>(size));
            return file.good();
        }
    }

    bool FileCompressor::save(
        const char* filename,
        const GameParams& params,
        const char* actions,
        const uint64_t block_size
    ) {
        if (filename == nullptr || block_size == 0) return false;
        if (params.frame_count > 0 && actions == nullptr) return false;

        std::ofstream file(filename, std::ios::binary);
        if (!file.is_open()) return false;

        if (!write_byte(file, FILE_SIGNATURE)
            || !write_byte(file, FILE_VERSION)
            || !write_params(file, params)
            || !write_u64(file, block_size)) {
            return false;
        }

        uint64_t offset = 0;
        while (offset < params.frame_count) {
            const uint64_t current_block_size =
                block_size < params.frame_count - offset
                    ? block_size
                    : params.frame_count - offset;

            if (current_block_size > static_cast<uint64_t>(std::numeric_limits<Size>::max()))
                return false;

            Frequency frequencies[SYMBOL_COUNT]{};
            Byte* compressed_data = nullptr;
            Size compressed_size = 0;

            const auto* block = reinterpret_cast<const Byte*>(actions + offset);
            const bool encoded = Encoder::encode_block(
                block,
                static_cast<Size>(current_block_size),
                frequencies,
                compressed_data,
                compressed_size
            );

            if (!encoded) {
                delete[] compressed_data;
                return false;
            }

            uint64_t distinct_symbols = 0;
            for (Size i = 0; i < SYMBOL_COUNT; ++i)
                if (frequencies[i] > 0) ++distinct_symbols;

            bool written = write_u64(file, distinct_symbols);

            for (Size i = 0; written && i < SYMBOL_COUNT; ++i) {
                if (frequencies[i] == 0) continue;

                written = write_byte(file, static_cast<Byte>(i))
                    && write_u64(file, frequencies[i]);
            }

            written = written
                && write_u64(file, static_cast<uint64_t>(compressed_size))
                && write_bytes(file, compressed_data, compressed_size);

            delete[] compressed_data;
            if (!written) return false;

            offset += current_block_size;
        }

        return file.good();
    }

    bool FileCompressor::load(
        const char* filename,
        GameParams& params,
        uint64_t& block_size,
        char*& actions
    ) {
        actions = nullptr;
        if (filename == nullptr) return false;

        std::ifstream file(filename, std::ios::binary);
        if (!file.is_open()) return false;

        Byte signature = 0;
        Byte version = 0;
        if (!read_byte(file, signature) || signature != FILE_SIGNATURE
            || !read_byte(file, version) || version != FILE_VERSION) {
            return false;
        }

        GameParams loaded_params{};
        uint64_t loaded_block_size = 0;
        if (!read_params(file, loaded_params)
            || !read_u64(file, loaded_block_size)
            || loaded_block_size == 0) {
            return false;
        }

        if (loaded_params.frame_count > static_cast<uint64_t>(std::numeric_limits<Size>::max()))
            return false;

        char* loaded_actions = nullptr;
        if (loaded_params.frame_count > 0)
            loaded_actions = new char[static_cast<Size>(loaded_params.frame_count)];

        uint64_t offset = 0;
        while (offset < loaded_params.frame_count) {
            const uint64_t current_block_size =
                loaded_block_size < loaded_params.frame_count - offset
                    ? loaded_block_size
                    : loaded_params.frame_count - offset;

            uint64_t distinct_symbols = 0;
            if (!read_u64(file, distinct_symbols) || distinct_symbols == 0 || distinct_symbols > SYMBOL_COUNT) {
                delete[] loaded_actions;
                return false;
            }

            Frequency frequencies[SYMBOL_COUNT]{};
            uint64_t frequency_sum = 0;

            for (uint64_t i = 0; i < distinct_symbols; ++i) {
                Byte symbol = 0;
                uint64_t frequency = 0;

                if (!read_byte(file, symbol) || !read_u64(file, frequency)
                    || frequency == 0 || frequencies[symbol] != 0
                    || frequency > std::numeric_limits<Frequency>::max() - frequency_sum) {
                    delete[] loaded_actions;
                    return false;
                }

                frequencies[symbol] = frequency;
                frequency_sum += frequency;
            }

            if (frequency_sum != current_block_size) {
                delete[] loaded_actions;
                return false;
            }

            uint64_t compressed_size_u64 = 0;
            if (!read_u64(file, compressed_size_u64)
                || compressed_size_u64 > static_cast<uint64_t>(std::numeric_limits<Size>::max())) {
                delete[] loaded_actions;
                return false;
            }

            const Size compressed_size = static_cast<Size>(compressed_size_u64);
            Byte* compressed_data = nullptr;
            if (compressed_size > 0)
                compressed_data = new Byte[compressed_size];

            if (!read_bytes(file, compressed_data, compressed_size)) {
                delete[] compressed_data;
                delete[] loaded_actions;
                return false;
            }

            auto* output = reinterpret_cast<Byte*>(loaded_actions + offset);
            const bool decoded = Decoder::decode_block(
                frequencies,
                compressed_data,
                compressed_size,
                output,
                static_cast<Size>(current_block_size)
            );

            delete[] compressed_data;
            if (!decoded) {
                delete[] loaded_actions;
                return false;
            }

            offset += current_block_size;
        }

        if (file.peek() != std::ifstream::traits_type::eof()) {
            delete[] loaded_actions;
            return false;
        }

        params = loaded_params;
        block_size = loaded_block_size;
        actions = loaded_actions;
        return true;
    }
}

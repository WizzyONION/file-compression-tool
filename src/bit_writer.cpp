#include <cstdint>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>


// BitWriter: packs individual bits into bytes (MSB-first)

class BitWriter {
public:
    // Optionally reserve space if the bit count is known in advance
    explicit BitWriter(std::size_t expectedBits = 0) {
        bytes_.reserve((expectedBits + 7) / 8);
    }

    // Append a single bit
    void writeBit(bool bit) {
        acc_ = static_cast<std::uint8_t>((acc_ << 1) | static_cast<std::uint8_t>(bit));
        ++totalBits_;

        if (++filled_ == 8) {
            bytes_.push_back(acc_);
            acc_ = 0;
            filled_ = 0;
        }
    }

    // Append a string of '0'/'1' characters.
    // Validates the whole input first, so a bad string writes nothing.
    void writeBits(std::string_view bits) {
        for (char c : bits) {
            if (c != '0' && c != '1') {
                throw std::invalid_argument(
                    std::string("Invalid bit character: '") + c + "'");
            }
        }
        for (char c : bits) {
            writeBit(c == '1');
        }
    }

    // Pad the final partial byte with zeros (idempotent).
    // Returns the number of padding bits added.
    int flush() {
        if (filled_ == 0) {
            return 0;
        }
        padding_ = 8 - filled_;
        bytes_.push_back(static_cast<std::uint8_t>(acc_ << padding_));
        acc_ = 0;
        filled_ = 0;
        return padding_;
    }

    const std::vector<std::uint8_t>& bytes() const { return bytes_; }
    std::size_t totalBits() const { return totalBits_; }
    int paddingBits() const { return padding_; }

private:
    std::vector<std::uint8_t> bytes_;
    std::uint8_t acc_ = 0;     // bits waiting to be completed into a byte
    int filled_ = 0;           // how many bits are in acc_
    int padding_ = 0;          // padding added by flush()
    std::size_t totalBits_ = 0;
};


// Display helpers (take an ostream so they're testable)

void printBinary(std::ostream& os, std::uint8_t byte) {
    for (int i = 7; i >= 0; --i) {
        os << ((byte >> i) & 1);
    }
}

void printPackedBytes(std::ostream& os, const std::vector<std::uint8_t>& bytes) {
    os << "\nPacked Bytes\n------------\n";

    for (std::size_t i = 0; i < bytes.size(); ++i) {
        os << "Byte " << i + 1 << ": Binary = ";
        printBinary(os, bytes[i]);

        // Unary + promotes uint8_t to int so it prints as a number, not a char
        os << " | Decimal = " << +bytes[i]
           << " | Hex = 0x" << std::hex << std::uppercase
           << std::setw(2) << std::setfill('0') << +bytes[i]
           << std::dec << std::nouppercase << std::setfill(' ') << '\n';
    }
}


// Main

int main() {
    const std::string encodedBits = "0100101011";

    std::cout << "Day 7: Huffman Bit Packing\n"
              << "-------------------------\n"
              << "Original encoded bits: " << encodedBits << '\n'
              << "Total bits: " << encodedBits.size() << '\n';

    try {
        BitWriter writer(encodedBits.size());
        writer.writeBits(encodedBits);
        writer.flush();

        printPackedBytes(std::cout, writer.bytes());

        std::cout << "\nPacking Summary\n"
                  << "---------------\n"
                  << "Original bit count: " << writer.totalBits() << '\n'
                  << "Packed byte count: " << writer.bytes().size() << '\n'
                  << "Padding bits: " << writer.paddingBits() << '\n'
                  << "Total stored bits: " << writer.bytes().size() * 8 << '\n'
                  << "\nBit packing completed successfully!\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
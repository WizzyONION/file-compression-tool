#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <iomanip>
#include <stdexcept>
#include <bitset>

using namespace std;

struct PackedData {
    vector<uint8_t> bytes;
    size_t originalBitCount;
    int paddingBits;
};

class BitPacker {
    uint8_t currentByte = 0;
    int bitCount = 0;
    vector<uint8_t> packedBytes;

public:
    void writeBit(int bit) {
        currentByte = static_cast<uint8_t>((currentByte << 1) | (bit & 1));
        if (++bitCount == 8) {
            packedBytes.push_back(currentByte);
            currentByte = 0;
            bitCount = 0;
        }
    }

    void writeBits(const string& bits) {
        packedBytes.reserve((bits.size() + 7) / 8);
        for (char bit : bits) {
            if (bit != '0' && bit != '1')
                throw invalid_argument("Invalid character in bit sequence");
            writeBit(bit - '0');
        }
    }

    void finish() {
        if (bitCount > 0) {
            packedBytes.push_back(static_cast<uint8_t>(currentByte << (8 - bitCount)));
            currentByte = 0;
            bitCount = 0;
        }
    }

    const vector<uint8_t>& getPackedBytes() const { return packedBytes; }

    void reset() {
        currentByte = 0;
        bitCount = 0;
        packedBytes.clear();
    }
};

PackedData convertToBytes(const string& encodedBits) {
    BitPacker packer;
    packer.writeBits(encodedBits);
    int paddingBits = (8 - (encodedBits.size() % 8)) % 8;
    packer.finish();
    return { packer.getPackedBytes(), encodedBits.size(), paddingBits };
}

void displayPackedData(const PackedData& data) {
    cout << "\nPacked Byte Information\n-----------------------\n";
    for (size_t i = 0; i < data.bytes.size(); ++i) {
        auto byte = data.bytes[i];
        cout << "Byte " << i + 1
             << "\nBinary: " << bitset<8>(byte)
             << "\nDecimal: " << static_cast<int>(byte)
             << "\nHexadecimal: 0x" << hex << uppercase
             << setw(2) << setfill('0') << static_cast<int>(byte)
             << dec << nouppercase << "\n\n";
    }
}

int main() {
    cout << "DAY 8: BITS TO BYTES CONVERSION\n==============================\n";

    string encodedBits = "0100101011";
    cout << "\nOriginal encoded bits: " << encodedBits << '\n';
    cout << "Original bit count: " << encodedBits.size() << '\n';

    auto result = convertToBytes(encodedBits);
    displayPackedData(result);

    cout << "Conversion Summary\n------------------\n";
    cout << "Original bits: "      << result.originalBitCount     << '\n';
    cout << "Packed bytes: "       << result.bytes.size()         << '\n';
    cout << "Padding bits: "       << result.paddingBits          << '\n';
    cout << "Total physical bits: " << result.bytes.size() * 8    << '\n';
    cout << "\nConversion completed successfully!\n";
}
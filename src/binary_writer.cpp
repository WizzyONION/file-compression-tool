#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>
#include <iomanip>
#include <stdexcept>
#include <algorithm>

using namespace std;

constexpr int kBitsPerByte = 8;

struct PackedData {
    vector<uint8_t> bytes;
    size_t originalBitCount = 0;
    int paddingBits = 0;
};

class BitPacker {
    uint8_t currentByte_ = 0;
    int bitCount_ = 0;
    size_t totalBits_ = 0;
    bool finished_ = false;
    vector<uint8_t> packedBytes_;

public:
    explicit BitPacker(size_t expectedBits = 0) {
        packedBytes_.reserve((expectedBits + kBitsPerByte - 1) / kBitsPerByte);
    }

    void writeBit(int bit) {
        if (finished_) throw logic_error("Cannot write after finish()");
        currentByte_ = static_cast<uint8_t>((currentByte_ << 1) | (bit & 1));
        ++totalBits_;
        if (++bitCount_ == kBitsPerByte) {
            packedBytes_.push_back(currentByte_);
            currentByte_ = 0;
            bitCount_ = 0;
        }
    }

    void writeBits(const string& bits) {
        if (!all_of(bits.begin(), bits.end(),
                    [](char c) { return c == '0' || c == '1'; })) {
            throw invalid_argument("Bit sequence may contain only '0' and '1'");
        }
        for (char bit : bits) writeBit(bit - '0');
    }

    void finish() {
        if (finished_) return;
        if (bitCount_ > 0) {
            currentByte_ = static_cast<uint8_t>(currentByte_ << (kBitsPerByte - bitCount_));
            packedBytes_.push_back(currentByte_);
            currentByte_ = 0;
            bitCount_ = 0;
        }
        finished_ = true;
    }

    const vector<uint8_t>& bytes() const { return packedBytes_; }
    size_t bitCount() const { return totalBits_; }
};

PackedData convertToBytes(const string& encodedBits) {
    BitPacker packer(encodedBits.size());
    packer.writeBits(encodedBits);
    packer.finish();

    PackedData result;
    result.originalBitCount = packer.bitCount();
    const size_t remainder = result.originalBitCount % kBitsPerByte;
    result.paddingBits = remainder == 0 ? 0 : kBitsPerByte - static_cast<int>(remainder);
    result.bytes = packer.bytes();
    return result;
}

bool writeBinaryFile(const string& filename, const vector<uint8_t>& bytes) {
    ofstream out(filename, ios::binary | ios::trunc);
    if (!out) {
        cerr << "Error: Could not create binary file: " << filename << '\n';
        return false;
    }
    if (!bytes.empty()) {
        out.write(reinterpret_cast<const char*>(bytes.data()),
                  static_cast<streamsize>(bytes.size()));
    }
    if (!out) {
        cerr << "Error: Failed while writing binary data\n";
        return false;
    }
    out.close();
    if (!out) {
        cerr << "Error: Failed to close output file\n";
        return false;
    }
    return true;
}

vector<uint8_t> readBinaryFile(const string& filename) {
    ifstream in(filename, ios::binary | ios::ate);
    if (!in) throw runtime_error("Could not open binary file: " + filename);

    const streamoff end = in.tellg();
    if (end < 0) throw runtime_error("Could not determine size of: " + filename);

    vector<uint8_t> bytes(static_cast<size_t>(end));
    in.seekg(0, ios::beg);
    if (!bytes.empty()) {
        in.read(reinterpret_cast<char*>(bytes.data()),
                static_cast<streamsize>(bytes.size()));
        if (!in) throw runtime_error("Error while reading binary file: " + filename);
    }
    return bytes;
}

void printBinary(uint8_t byte) {
    for (int i = kBitsPerByte - 1; i >= 0; --i) cout << ((byte >> i) & 1);
}

void displayBytes(const vector<uint8_t>& bytes) {
    for (size_t i = 0; i < bytes.size(); ++i) {
        cout << "Byte " << i + 1 << ": Binary = ";
        printBinary(bytes[i]);
        cout << " | Decimal = " << static_cast<int>(bytes[i])
             << " | Hex = 0x" << hex << uppercase << setw(2) << setfill('0')
             << static_cast<int>(bytes[i])
             << dec << nouppercase << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    try {
        cout << "DAY 9: BINARY FILE WRITING\n"
                "==========================\n";

        // Example Huffman-encoded sequence: 10 bits -> 2 bytes, 6 padding bits
        const string encodedBits = "0100101011";
        cout << "\nOriginal encoded bits: " << encodedBits << '\n';

        const PackedData packedData = convertToBytes(encodedBits);
        cout << "\nPacked Bytes\n------------\n";
        displayBytes(packedData.bytes);

        const string filename = "compressed.huff";
        cout << "\nWriting binary file...\n";
        if (!writeBinaryFile(filename, packedData.bytes)) return 1;
        cout << "Binary file created: " << filename << '\n';

        const vector<uint8_t> storedBytes = readBinaryFile(filename);
        cout << "\nReading binary file...\n";
        displayBytes(storedBytes);

        cout << "\nVerification\n------------\n";
        if (storedBytes == packedData.bytes) {
            cout << "SUCCESS: Written bytes match the original packed bytes.\n";
        } else {
            cout << "ERROR: Binary data does not match!\n";
            return 1;
        }

        cout << "\nFile Information\n----------------\n"
             << "Original bit count: " << packedData.originalBitCount << '\n'
             << "Packed byte count:  " << storedBytes.size() << '\n'
             << "Padding bits:       " << packedData.paddingBits << '\n'
             << "File size:          " << storedBytes.size() << " bytes\n"
             << "\nDay 9 completed successfully!\n";
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
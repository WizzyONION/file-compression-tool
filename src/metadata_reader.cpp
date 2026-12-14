#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

struct FileMetadata {
    uint8_t version = 0;
    uint64_t originalSize = 0;
    uint16_t uniqueSymbols = 0;
    array<uint64_t, 256> frequency{};
    uint64_t encodedBitCount = 0;
    uint8_t paddingBits = 0;
    vector<uint8_t> payload;
};

class ByteReader {
public:
    ByteReader(const uint8_t* data, size_t size) : data_(data), size_(size) {}

    uint64_t readBigEndian(size_t bytes) {
        require(bytes);
        uint64_t value = 0;
        for (size_t i = 0; i < bytes; ++i)
            value = (value << 8) | data_[pos_++];
        return value;
    }

    uint8_t readByte() {
        require(1);
        return data_[pos_++];
    }

    const uint8_t* readBytes(size_t n) {
        require(n);
        const uint8_t* p = data_ + pos_;
        pos_ += n;
        return p;
    }

    bool atEnd() const noexcept { return pos_ == size_; }

private:
    void require(size_t n) const {
        if (n > size_ - pos_)
            throw runtime_error("Unexpected end of file.");
    }

    const uint8_t* data_;
    size_t size_;
    size_t pos_ = 0;
};

static vector<uint8_t> loadFile(const string& filename) {
    ifstream file(filename, ios::binary | ios::ate);
    if (!file)
        throw runtime_error("Cannot open compressed file.");

    const auto endPos = file.tellg();
    if (endPos < 0)
        throw runtime_error("Cannot determine file size.");

    const auto fileSize = static_cast<size_t>(endPos);
    file.seekg(0);

    vector<uint8_t> data(fileSize);
    if (fileSize > 0 &&
        !file.read(reinterpret_cast<char*>(data.data()),
                   static_cast<streamsize>(fileSize))) {
        throw runtime_error("Failed to read compressed file.");
    }

    return data;
}

static void readMagicNumber(ByteReader& reader) {
    const uint8_t* magic = reader.readBytes(4);
    if (memcmp(magic, "HUF1", 4) != 0)
        throw runtime_error("Invalid file format. Expected HUF1.");
}

static void readFrequencyTable(ByteReader& reader, FileMetadata& metadata) {
    uint64_t totalFrequency = 0;

    for (uint16_t i = 0; i < metadata.uniqueSymbols; ++i) {
        const uint8_t symbol = reader.readByte();
        const uint64_t frequency = reader.readBigEndian(8);

        if (frequency == 0)
            throw runtime_error("Invalid zero symbol frequency.");
        if (metadata.frequency[symbol] != 0)
            throw runtime_error("Duplicate symbol in frequency table.");
        if (frequency > numeric_limits<uint64_t>::max() - totalFrequency)
            throw runtime_error("Frequency total overflow.");

        metadata.frequency[symbol] = frequency;
        totalFrequency += frequency;
    }

    if (totalFrequency != metadata.originalSize)
        throw runtime_error("Frequency total does not match original size.");
}

static FileMetadata readCompressedFile(const string& filename) {
    const vector<uint8_t> data = loadFile(filename);
    ByteReader reader(data.data(), data.size());

    FileMetadata metadata;

    readMagicNumber(reader);

    metadata.version = reader.readByte();
    if (metadata.version != 1)
        throw runtime_error("Unsupported file version.");

    metadata.originalSize  = reader.readBigEndian(8);
    metadata.uniqueSymbols = static_cast<uint16_t>(reader.readBigEndian(2));

    if (metadata.uniqueSymbols > 256)
        throw runtime_error("Invalid unique symbol count.");

    readFrequencyTable(reader, metadata);

    metadata.encodedBitCount = reader.readBigEndian(8);
    metadata.paddingBits     = reader.readByte();

    if (metadata.paddingBits > 7)
        throw runtime_error("Invalid padding value.");

    const auto expectedPadding =
        static_cast<uint8_t>((8 - (metadata.encodedBitCount % 8)) % 8);
    if (metadata.paddingBits != expectedPadding)
        throw runtime_error("Padding metadata is inconsistent.");

    if (metadata.originalSize == 0) {
        if (metadata.uniqueSymbols != 0 || metadata.encodedBitCount != 0)
            throw runtime_error("Invalid empty-file metadata.");
    } else {
        if (metadata.uniqueSymbols == 0 || metadata.encodedBitCount == 0)
            throw runtime_error("Invalid non-empty file metadata.");
    }

    const uint64_t payloadSize64 =
        metadata.encodedBitCount / 8 + (metadata.encodedBitCount % 8 != 0);
    if (payloadSize64 > numeric_limits<size_t>::max())
        throw runtime_error("Payload is too large for this system.");

    const auto payloadSize = static_cast<size_t>(payloadSize64);
    const uint8_t* payloadPtr = reader.readBytes(payloadSize);
    if (payloadSize > 0)
        metadata.payload.assign(payloadPtr, payloadPtr + payloadSize);

    if (!reader.atEnd())
        throw runtime_error("Unexpected extra data after payload.");

    return metadata;
}

static void displayMetadata(const FileMetadata& metadata) {
    cout << "\n========== FILE METADATA ==========\n";
    cout << "Version: "        << static_cast<int>(metadata.version) << '\n';
    cout << "Original size: "  << metadata.originalSize             << " bytes\n";
    cout << "Unique symbols: " << metadata.uniqueSymbols            << '\n';
    cout << "\nFrequency Table:\n";

    for (int i = 0; i < 256; ++i) {
        if (metadata.frequency[i] == 0) continue;

        cout << "Symbol: ";
        if (i >= 32 && i <= 126)
            cout << '\'' << static_cast<char>(i) << '\'';
        else
            cout << "0x" << hex << uppercase << i << dec << nouppercase;

        cout << " | Frequency: " << metadata.frequency[i] << '\n';
    }

    cout << "\nEncoded bits: "  << metadata.encodedBitCount << '\n';
    cout << "Padding bits: "    << static_cast<int>(metadata.paddingBits) << '\n';
    cout << "Payload bytes: "   << metadata.payload.size() << '\n';

    cout << "\nPayload (hexadecimal):\n";
    for (uint8_t byte : metadata.payload) {
        cout << hex << uppercase << setw(2) << setfill('0')
             << static_cast<int>(byte) << ' ';
    }
    cout << dec << nouppercase << '\n';
    cout << "===================================\n";
}

int main() {
    try {
        cout << "Reading compressed file...\n";
        const FileMetadata metadata = readCompressedFile("compressed.huff");
        cout << "File metadata read successfully!\n";
        displayMetadata(metadata);
    } catch (const exception& error) {
        cerr << "\nError: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
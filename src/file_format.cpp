#include <iostream>
#include <fstream>
#include <vector>
#include <array>
#include <queue>
#include <string>
#include <cstdint>
#include <stdexcept>
#include <algorithm>

using namespace std;

struct Node {
    unsigned char data;
    uint64_t frequency;
    unsigned char minSymbol;
    Node* left;
    Node* right;

    Node(unsigned char symbol, uint64_t freq)
        : data(symbol), frequency(freq), minSymbol(symbol),
          left(nullptr), right(nullptr) {}

    Node(Node* l, Node* r)
        : data(0), frequency(l->frequency + r->frequency),
          minSymbol(min(l->minSymbol, r->minSymbol)),
          left(l), right(r) {}

    bool isLeaf() const { return left == nullptr && right == nullptr; }
};

struct Compare {
    bool operator()(Node* a, Node* b) const {
        if (a->frequency != b->frequency)
            return a->frequency > b->frequency;
        return a->minSymbol > b->minSymbol;
    }
};

Node* buildHuffmanTree(const array<uint64_t, 256>& frequency) {
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (int i = 0; i < 256; ++i) {
        if (frequency[i] > 0)
            pq.push(new Node(static_cast<unsigned char>(i), frequency[i]));
    }
    if (pq.empty()) return nullptr;

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        pq.push(new Node(left, right));
    }
    return pq.top();
}

void generateCodes(Node* root, string& code, array<string, 256>& codes) {
    if (!root) return;
    if (root->isLeaf()) {
        codes[root->data] = code.empty() ? "0" : code;
        return;
    }
    code.push_back('0');
    generateCodes(root->left, code, codes);
    code.back() = '1';
    generateCodes(root->right, code, codes);
    code.pop_back();
}

void deleteTree(Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

vector<unsigned char> readInputFile(const string& filename) {
    ifstream file(filename, ios::binary | ios::ate);
    if (!file) throw runtime_error("Cannot open input file.");

    streamsize size = file.tellg();
    if (size < 0) throw runtime_error("Cannot determine file size.");

    file.seekg(0, ios::beg);
    vector<unsigned char> data(static_cast<size_t>(size));

    if (size > 0 && !file.read(reinterpret_cast<char*>(data.data()), size))
        throw runtime_error("Error while reading input file.");

    return data;
}

struct BitWriter {
    vector<uint8_t> bytes;
    uint64_t totalBits = 0;
    uint8_t paddingBits = 0;
    uint8_t currentByte = 0;
    int bitCount = 0;

    void writeCode(const string& code) {
        for (char bit : code) {
            currentByte = static_cast<uint8_t>((currentByte << 1) | (bit - '0'));
            ++totalBits;
            if (++bitCount == 8) {
                bytes.push_back(currentByte);
                currentByte = 0;
                bitCount = 0;
            }
        }
    }

    void finish() {
        if (bitCount > 0) {
            paddingBits = static_cast<uint8_t>(8 - bitCount);
            currentByte <<= paddingBits;
            bytes.push_back(currentByte);
        }
    }
};

void writeInteger(ofstream& file, uint64_t value, int byteCount) {
    for (int i = byteCount - 1; i >= 0; --i)
        file.put(static_cast<char>((value >> (i * 8)) & 0xFF));
    if (!file) throw runtime_error("Failed to write integer.");
}

void writeCompressedFile(
    const string& filename,
    const array<uint64_t, 256>& frequency,
    uint64_t originalSize,
    const BitWriter& writer
) {
    ofstream file(filename, ios::binary | ios::out | ios::trunc);
    if (!file) throw runtime_error("Cannot create compressed file.");

    file.write("HUF1", 4);
    file.put(static_cast<char>(1));
    writeInteger(file, originalSize, 8);

    uint16_t uniqueSymbols = 0;
    for (uint64_t count : frequency)
        if (count > 0) ++uniqueSymbols;
    writeInteger(file, uniqueSymbols, 2);

    for (int i = 0; i < 256; ++i) {
        if (frequency[i] > 0) {
            file.put(static_cast<char>(i));
            writeInteger(file, frequency[i], 8);
        }
    }

    writeInteger(file, writer.totalBits, 8);
    file.put(static_cast<char>(writer.paddingBits));

    if (!writer.bytes.empty())
        file.write(reinterpret_cast<const char*>(writer.bytes.data()),
                   static_cast<streamsize>(writer.bytes.size()));

    if (!file) throw runtime_error("Failed to write compressed data.");
}

int main() {
    try {
        const string inputFilename = "sample.txt";
        const string outputFilename = "compressed.huff";

        vector<unsigned char> originalData = readInputFile(inputFilename);
        cout << "Original file size: " << originalData.size() << " bytes\n";

        if (originalData.empty()) {
            cout << "Empty input file. Nothing to compress.\n";
            return 0;
        }

        array<uint64_t, 256> frequency{};
        for (unsigned char byte : originalData)
            ++frequency[byte];

        Node* root = buildHuffmanTree(frequency);

        array<string, 256> codes{};
        string codeBuffer;
        generateCodes(root, codeBuffer, codes);

        size_t estimatedBits = 0;
        for (int i = 0; i < 256; ++i)
            estimatedBits += frequency[i] * codes[i].size();

        BitWriter writer;
        writer.bytes.reserve(estimatedBits / 8 + 16);
        for (unsigned char byte : originalData)
            writer.writeCode(codes[byte]);
        writer.finish();

        cout << "\nGenerated Huffman codes:\n";
        for (int i = 0; i < 256; ++i) {
            if (frequency[i] > 0) {
                cout << static_cast<char>(i) << " : " << codes[i]
                     << " (frequency: " << frequency[i] << ")\n";
            }
        }

        writeCompressedFile(outputFilename, frequency,
                            originalData.size(), writer);

        cout << "\nCompression file created successfully!\n";
        cout << "Output: " << outputFilename << "\n";
        cout << "Original bytes: " << originalData.size() << "\n";
        cout << "Encoded bits: " << writer.totalBits << "\n";
        cout << "Packed bytes: " << writer.bytes.size() << "\n";
        cout << "Padding bits: " << static_cast<int>(writer.paddingBits) << "\n";
        cout << "\nFile format sections:\n";
        cout << "1. Magic number: HUF1\n";
        cout << "2. Version: 1\n";
        cout << "3. Original file size\n";
        cout << "4. Unique symbol count\n";
        cout << "5. Frequency table\n";
        cout << "6. Encoded bit count\n";
        cout << "7. Padding bits\n";
        cout << "8. Compressed payload\n";

        deleteTree(root);
    }
    catch (const exception& error) {
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
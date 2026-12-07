# File Compression Tool (C++)

A C++ project focused on understanding file handling, binary data, data structures, Huffman coding, and lossless file compression.

## Project Progress

### Day 1 — Project Setup & Environment

**Goal:** Set up the C++ development environment and initialize the project.

Implemented:
- Created the File Compression Tool project.
- Configured the C++ development environment.
- Created the initial project structure.
- Wrote and executed the first C++ program.
- Initialized Git and created a GitHub repository.
- Set up the basic workflow for version control.

Concepts learned:
- C++ project structure
- Compilation and execution
- Git basics
- GitHub repository management
- Version control

### Day 2 — File Handling & Binary Data

**Goal:** Understand how files are stored and how to read their contents byte by byte.

Implemented:
- Created a sample input file.
- Opened files using `std::ifstream`.
- Read files in binary mode.
- Read file contents byte by byte.
- Used `file.get()` to extract individual bytes.
- Examined file contents using terminal commands.

Concepts learned:
- File handling in C++
- `ifstream`
- Binary file mode
- Bits and bytes
- ASCII representation
- Byte-by-byte reading
- File streams

### Day 3 — Byte Frequency Analysis

**Goal:** Analyze the frequency of each byte present in an input file.

Implemented:
- Implemented byte frequency counting using a 256-element array.
- Read input files byte by byte in binary mode.
- Converted bytes to unsigned values (0–255).
- Counted occurrences of each byte.
- Displayed frequencies of bytes present in the file.
- Calculated total bytes processed.

Concepts learned:
- ASCII values
- Unsigned bytes
- Frequency arrays
- Array indexing
- Binary file processing
- EOF and file stream behavior

### Day 4 — Compression Mathematics & Huffman Coding Fundamentals

**Goal:** Understand the mathematical foundation behind lossless compression and Huffman coding.

Studied:
- Fixed-length encoding.
- Variable-length encoding.
- Symbol frequencies and code lengths.
- Prefix-free codes.
- Huffman coding fundamentals.
- Compression ratio.
- Space savings calculation.
- Comparison between original and encoded data sizes.

Concepts learned:
- Fixed-length vs variable-length coding
- Prefix property
- Frequency-based encoding
- Binary representation
- Compression efficiency
- Huffman coding fundamentals

### Day 5 — Huffman Tree Foundation

**Goal:** Build a Huffman tree using the frequency of each byte.

Implemented:
- Implemented a Huffman tree node.
- Added leaf and internal node creation.
- Implemented a min-priority queue.
- Built the Huffman tree from byte frequencies.
- Generated binary Huffman codes using tree traversal.
- Added recursive tree cleanup to free allocated memory.

Concepts learned:
- Binary trees
- Leaf and internal nodes
- Pointers
- Recursion
- Priority queues
- Min-heaps
- Huffman coding

### Day 6 — Huffman Code Generation & Encoding

**Goal:** Generate Huffman binary codes from the Huffman tree and encode the input file.

Implemented:
- Generated Huffman codes using recursive tree traversal.
- Used `0` for left branches and `1` for right branches.
- Stored generated codes in a lookup table using `array<string, 256>`.
- Encoded the input file by replacing each byte with its corresponding Huffman code.
- Displayed the encoded bit sequence.
- Calculated the encoded size in bits.
- Calculated compression ratio and percentage of space saved.

Concepts learned:
- Recursive tree traversal
- Huffman encoding
- Lookup tables
- Byte-to-code mapping
- Binary encoding
- Compression ratio
- Space savings calculation

Current progress:

The program can generate Huffman codes and encode the input into a bit string in memory.

**Note:** The encoded data is currently represented as a string of `0` and `1`. Writing the compressed data into a binary output file will be implemented in a future stage.

### Day 7 — Bit Manipulation & Binary Packing

**Goal:** Convert individual encoded bits into groups of 8 bits (bytes).

Implemented:
- Created a `BitWriter` class.
- Implemented writing individual bits.
- Used bitwise left shift (`<<`) to shift existing bits.
- Used bitwise OR (`|`) to insert new bits.
- Collected 8 bits to form a complete byte.
- Stored completed bytes in a vector.
- Implemented padding for incomplete final bytes.
- Displayed packed bytes in binary, decimal and hexadecimal formats.

Concepts learned:
- Bit manipulation
- Bitwise left shift
- Bitwise OR
- Bit masking
- Byte construction
- Bit packing
- Padding bits
- Binary-to-decimal conversion
- Hexadecimal representation

Current progress:

The program can pack an encoded bit sequence into bytes in memory.

**Note:** This stage demonstrates bit packing independently. The packed bytes are not yet written to a compressed output file.

### Day 8 — Huffman Bit-to-Byte Conversion

**Goal:** Convert an encoded bit sequence into actual bytes using a reusable conversion module.

Implemented:
- Created a reusable `BitPacker` class.
- Implemented bit-to-byte conversion.
- Used `uint8_t` to represent individual bytes.
- Used `vector<uint8_t>` to store packed bytes.
- Implemented zero-padding for incomplete bytes.
- Tracked the original bit count and padding bits.
- Created a `PackedData` structure to store packed bytes and metadata.
- Displayed packed bytes in binary, decimal and hexadecimal formats.
- Tested the conversion using a sample encoded bit sequence.

Concepts learned:
- `uint8_t`
- `vector<uint8_t>`
- Classes and objects
- Data structures
- Bit-to-byte conversion
- Zero padding
- Metadata management
- Binary representation
- Hexadecimal representation

Test result:

Input:
`0100101011`

Output:

| Property | Result |
|---|---|
| Original bits | 10 |
| Packed bytes | 2 |
| Padding bits | 6 |
| Total physical bits | 16 |
| Byte 1 | `0x4A` |
| Byte 2 | `0xC0` |

Current progress:

The program can convert an encoded bit string into actual packed bytes in memory.

**Note:** Writing these bytes into a compressed binary file and integrating the complete Huffman compression pipeline are upcoming tasks.

---



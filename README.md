# 🗜️ Huffman File Compressor

![C++](https://img.shields.io/badge/c++-%2300599C.svg?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Algorithms](https://img.shields.io/badge/Algorithm-Huffman_Coding-blue?style=for-the-badge)

A fast, lossless file compression and decompression utility implemented in **C++** utilizing the **Huffman Coding** algorithm.

This tool safely compresses both text and binary files into a custom `.huff` format. It embeds the necessary metadata (such as the frequency map and original filename) directly into the compressed file, ensuring an exact, lossless reconstruction during decompression.

---

## ✨ Features

* **Lossless Compression:** Guarantees zero data loss during the compression and decompression cycles.
* **Universal File Support:** Capable of processing both plain text (`.txt`, `.csv`) and binary files.
* **Self-Contained Archives:** Stores all required tree reconstruction metadata directly inside the `.huff` file.
* **Smart Restoration:** Automatically preserves and restores the original file name upon decompression.
* **Performance Metrics:** Outputs real-time statistics including execution time, original/new sizes, and compression ratios.

---

## 📂 Project Structure

~~~text
huffman/
│
├── include/           # Header files defining core logic and data structures
│   ├── compress.h
│   ├── decompress.h
│   ├── fileInfo.h
│   ├── huffman.h
│   └── node.h
│
├── input/             # ⚠️ Source directory for all files to be processed
│   └── sample1.txt
│
├── output/            # Destination directory for all generated files
│
└── src/               # Core implementation source files
    ├── compress.cpp
    ├── decompress.cpp
    ├── fileInfo.cpp
    ├── huffman.cpp
    └── main.cpp
~~~

---

## 🚀 Quick Start & Usage

> **⚠️ CRITICAL NOTE:** The compressor strictly reads from the `input/` directory and writes to the `output/` directory. **You must place the file you wish to compress or decompress inside the `input/` folder before running the program.**

### 1. Compilation
Navigate to the `src` directory and compile the project using `g++`:

~~~bash
cd src
g++ *.cpp -o huffman_cli
~~~

### 2. Compress a File
Ensure your target file (e.g., `sample1.txt`) is inside the `input/` folder, then run:

~~~bash
./huffman_cli -c sample1.txt
~~~
*The compressed file (`sample1.huff`) will be generated in the `output/` folder.*

### 3. Decompress a File
Ensure the compressed file (e.g., `sample1.huff`) is inside the `input/` folder, then run:

~~~bash
./huffman_cli -d sample1.huff
~~~
*The restored file will be generated in the `output/` folder with its original name.*

---

## 📊 Output Metrics Example

**Compression Output:**
~~~text
Input File: sample1.txt
Original Size: 15438 B
Compressed Size: 8012 B
Compression Ratio: 51.90 %
Space Saved: 48.10 %
Output File: sample1.huff
Time Taken: 5.83 ms
~~~

**Decompression Output:**
~~~text
Input File: sample1.huff
Compressed Size: 8012 B
Recovered Size: 15438 B
Output File: sample1.txt
Time Taken: 3.42 ms
~~~

---

## 📈 Compression Performance

Because Huffman Coding is a *lossless* algorithm based on character frequency, the compression ratio depends entirely on the variance of the input data.

| File Type | Typical Size Reduction |
| :--- | :--- |
| **Plain Text / Source Code** | 30% – 70% |
| **CSV / Log Files** | 30% – 80% |
| **Random Binary Data** | 0% – 5% |
| **Pre-compressed (ZIP, MP4, JPG)** | None (May slightly increase due to metadata header) |

---

## 🛠️ The `.huff` File Architecture

Each compressed file is entirely self-contained. The binary layout is structured as follows to ensure seamless decompression:

~~~text
+--------------------------------------------------+
| Magic Key ("huffmanEncoded")                     |
+--------------------------------------------------+
| Original File Size (uint64_t)                    |
+--------------------------------------------------+
| Length of Original File Name (uint16_t)          |
+--------------------------------------------------+
| Original File Name (String)                      |
+--------------------------------------------------+
| Number of Unique Characters (uint32_t)           |
+--------------------------------------------------+
| Frequency Table (Char -> Frequency pairs)        |
+--------------------------------------------------+
| Huffman Encoded Bit Stream (Payload)             |
+--------------------------------------------------+
~~~

---

## ⏱️ Time & Space Complexity

Let **N** = size of the input file in bytes, and **K** = number of distinct characters (Maximum 256).

| Phase | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Frequency Analysis** | O(N) | O(K) |
| **Tree Construction** | O(K log K) | O(K) |
| **Data Encoding/Decoding** | O(N) | O(1) Streamed |
| **Overall Execution** | **O(N)** | **O(1)** |

*Because **K** is capped at 256, tree operations are strictly bound to constant time O(1).*

---

## ⚠️ System Limits

The current architecture establishes the following technical limits:
* **Max Character Frequency:** `2,147,483,647` occurrences per distinct byte (constrained by `int32_t`).
* **Max File Size:** `~8 EiB` (Exabytes), constrained by `int64_t` original file size tracking. (Practical limits are dictated by your OS and disk I/O speeds).

---

## 🔮 Future Improvements

* Implement a chunk-based memory buffer (`std::vector<char>`) to optimize disk I/O system calls for 1GB+ files.
* Serialize the tree structure directly rather than the frequency table to reduce header footprint.
* Add progress indicators for large file processing.
* Explore Canonical Huffman Coding for further optimization.

---

## 👨‍💻 Author

**Atharva Kudale**

If you found this project useful, feel free to ⭐ the repository.
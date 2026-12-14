# Huffman Save/Load Implementation Plan

## Context

This project implements STD (Algorithms and Data Structures) assignment variant 0:
- Static Huffman coding per block for saving/loading game sessions
- Ternary search over key snapshots

The game simulates movement on an M×M grid with actions stored as a sequence of N characters. Each action character represents a movement direction or game event. The Save and Load menu items (menu options 2 and 3) must encode/decode these action sequences using block-wise Huffman coding.

---

## Glossary

- **Block**: A contiguous chunk of B characters from the action sequence.
- **B**: Block size in bytes (characters). Each block holds up to B characters. The last block may be shorter than B.
- **Symbol**: An 8-bit character value (0–255) from the action sequence.
- **Frequency**: How many times a symbol appears in a given block. Used to build the Huffman tree for that block.
- **Huffman code**: A variable-length bit sequence assigned to a symbol. Shorter codes go to more frequent symbols.
- **Code length**: Number of bits in a Huffman code. Minimum 1 bit; maximum 64 bits fits in uint64_t.
- **Key frame**: A snapshot of the game state at a specific action index. Used for ternary search and rewind.
- **Action sequence**: The full sequence of N characters representing all player actions in a simulation.

---

## Header structure (binary layout)

Each saved file has:

1. **File header** (written once, at the very beginning):
   - `uint8_t` signature byte: `0xAB` (magic number)
   - `uint64_t` seed
   - `uint64_t` M (grid size)
   - `uint64_t` N (total number of actions)
   - `uint64_t` B (block size in characters)

2. **Per-block data** (repeated for each block):
   - `uint64_t` number_of_distinct_symbols (call it K)
   - For each distinct symbol:
     - `uint8_t` symbol value
     - `uint64_t` frequency count
   - `uint64_t` compressed_size_in_bytes (size of the packed bitstream that follows)
   - `uint8_t[]` compressed bitstream (padded to a full byte at the end; last bits are zero-padded)

---

## Bit-level I/O

Because Huffman codes are variable-length bit sequences, we need bit-level packing and unpacking. The standard approach: pack bits into bytes, MSB first, and write full bytes to the file. The last byte may be partially filled; remaining bits are set to zero.

### BitWriter

- Maintain an internal `uint8_t current_byte` and a count `int bits_in_byte` (0..7).
- `write_bit(bool bit)`:
  - Shift `current_byte` left by 1.
  - OR the new bit into the least significant position.
  - Increment `bits_in_byte`.
  - If `bits_in_byte == 8`, flush `current_byte` to the output buffer and reset.
- `write_bits(uint64_t value, int num_bits)`:
  - Write `num_bits` from `value` MSB first, one bit at a time. Call this when writing a Huffman code.
- `flush()`:
  - If `bits_in_byte > 0`, left-shift `current_byte` by `8 - bits_in_byte` to move the valid bits to the MSB positions, write the byte, reset.
- Output: a byte buffer that grows as needed (std::vector<uint8_t> is fine here; this is implementation code, not the no-STL game logic). If you prefer no vector, use a preallocated array with a size counter.

### BitReader

- Maintain a pointer/index into the byte buffer, plus `uint8_t current_byte` and `int bits_left` (bits remaining in current_byte, 0..8).
- `read_bit()`:
  - If `bits_left == 0`, advance to next byte, reload `current_byte`, set `bits_left = 8`. If no next byte, signal EOF.
  - Extract the MSB (bit 7) as the next bit, shift `current_byte` left by 1, decrement `bits_left`, return the bit.
- `read_bits(int num_bits)`:
  - Read `num_bits` one by one, assembling them MSB first into a uint64_t.
- Usage for decoding: repeatedly read bits and walk the Huffman tree from the root until a leaf is reached, then emit the symbol and restart from the root.

### Why int for bits_in_byte / bits_left

`bits_in_byte` and `bits_left` are counters in the range 0–8. An `int` is fine and avoids unsigned-wrap confusion in the comparisons. If you prefer, use `unsigned int` or `uint8_t`; it does not matter for correctness. Keep the type consistent between writer and reader.

---

## Huffman tree construction (deterministic, no STL priority_queue)

Constraints: no recursion, no STL containers, no std::priority_queue. Use an array of node pointers and manual selection of the two smallest-frequency nodes.

### Node structure

```
struct HuffmanNode {
    uint8_t symbol;          // valid only for leaves; 0..255
    uint64_t freq;           // frequency
    HuffmanNode* left;
    HuffmanNode* right;
    bool is_leaf() const { return left == nullptr && right == nullptr; }
};
```

### Building the tree for one block

Input: an array of (symbol, frequency) pairs, one per distinct symbol in the block.

Algorithm:

1. Create a leaf node for each distinct symbol; store pointers in a flat array `nodes[]`, size = K.
2. Sort `nodes[]` by frequency ascending. Tie-break: smaller symbol ASCII value wins. For internal nodes during construction, use a stable tie-break such as: lower frequency first; if equal, the node that was created earlier (lower pointer address order or a sequence number) wins. Keep it deterministic.
3. While more than one node remains:
   - Pick the first two nodes in the sorted order (smallest frequencies).
   - Create a new internal node whose frequency = sum of the two children's frequencies.
   - Set left = first picked, right = second picked (this ordering matters for code assignment; keep it consistent).
   - Remove the two children from the array, insert the new internal node in the correct sorted position (maintain ascending order).
4. When one node remains, that is the root of the Huffman tree for the block.

How to pick "first two" without a heap:

- Maintain the array sorted. After removing the first two elements, insert the new internal node at the correct position by shifting elements. This is O(K^2) in the worst case, but K per block is small (number of distinct symbols ≤ 256, typically far less). That is acceptable.
- Alternative: keep a simple unsorted array and each step scan for the two smallest. Also O(K^2). Pick whichever is simpler to implement correctly.

### Tie-breaking detail

When two nodes have equal frequency, decide order deterministically.

Option A: compare symbol for leaves; for internal nodes use a "creation order" counter stored in each node. Smaller creation order wins.

Option B: just compare pointer values — not deterministic across runs unless allocation order is fixed. Not recommended.

Use Option A: add a `uint64_t creation_index` to `HuffmanNode`. When creating any node (leaf or internal), assign an incrementing counter. During sorting, compare by (freq, creation_index). This gives a total order, deterministic across runs.

### Code assignment

After the tree is built, do an iterative walk (no recursion) to assign a code to each leaf:

- Use an explicit stack of (node, current_code, current_length).
- Start with (root, 0, 0).
- While stack not empty:
  - Pop.
  - If leaf: record `code[leaf.symbol] = current_code`, `length[leaf.symbol] = current_length`.
  - If internal: push right child with (current_code << 1) | 1, length+1; push left child with (current_code << 1), length+1. Push right first then left so that left is processed first if using a stack (LIFO). Order of code bits: going left appends 0, going right appends 1, at the MSB side. Confirm with your bit writer convention (MSB-first).
- Code length must be at least 1. For the special case of a single distinct symbol, the tree is just one leaf; assign code = 1 (or 0) with length = 1 bit. Handle this explicitly: if K == 1, code for that symbol is a single bit (e.g., 0), length = 1. Do not attempt to build a normal tree with two children.

Store the resulting codes in a lookup table indexed by symbol value: `uint64_t code_for_symbol[256]` and `int length_for_symbol[256]`, filled with 0/0 for unused symbols.

---

## Compression of a single block

Function: `compress_block(const char* input, uint64_t B, uint64_t* out_compressed_size, ...)`

Steps:

1. Count frequencies: iterate over the B input characters, tally into `freq[256]`.
2. Build the list of distinct symbols: any symbol with freq > 0.
3. Build the Huffman tree from that list (as above).
4. Assign codes.
5. Write the block header (for the file, not the bitstream):
   - K = number of distinct symbols.
   - For each distinct symbol: write symbol (uint8_t) and freq (uint64_t).
6. Serialize the bitstream:
   - For each of the B characters in order, look up its code and length, call `write_bits(code, length)`.
   - After all characters, call `flush()` on the BitWriter.
   - The resulting byte buffer is the compressed bitstream. Record its size in bytes.
7. Write the compressed_size_in_bytes (uint64_t) followed by the byte buffer.

Output for the block: a block blob consisting of [K][symbol,freq pairs][compressed_size][byte buffer].

Edge case: B can be 0? If a block has zero characters (only possible if N=0), handle gracefully: K=0, no symbols, compressed_size=0, write an empty bitstream.

---

## Decompression of a single block

Function: `decompress_block(block_blob, B, output_buffer)`

Steps:

1. Read K.
2. Read the K (symbol, freq) pairs.
3. Read compressed_size and the byte buffer.
4. Build the Huffman tree from the (symbol, freq) pairs — identical algorithm to compression, so codes match.
5. Assign codes, but for decoding we do not need the full code table; we can walk the tree bit by bit.
6. Decoding loop:
   - For i = 0 to B-1:
     - Start at root.
     - While not at a leaf:
       - Read one bit from the bitstream.
       - If bit == 0, go left; if bit == 1, go right.
       - If a read fails (EOF before reaching a leaf), that is an error; stop.
     - When leaf reached, output leaf.symbol to output_buffer[i], then reset to root for the next symbol.
7. Verify the output_buffer contains exactly B characters.

Special case K=1: the tree is a single leaf. Any bit read yields that symbol. To decode B characters, read B bits (each yields the same symbol). Ensure the bitstream has at least B bits (it should, because encoding wrote B bits). Handle padding bits correctly: they are zero bits after flush; the decoder will read them as symbol bits only if we ask for more bits than were written. Since we know B exactly, decode exactly B symbols and stop, ignoring any trailing padding bits. Do not read past B symbols.

---

## File-level save

Function: `save_game(const char* filename, uint64_t seed, uint64_t M, uint64_t N, uint64_t B, const char* actions)`

Steps:

1. Open file in binary write mode.
2. Write file header: signature 0xAB, seed, M, N, B.
3. For block_index = 0; block_index * B < N; ++block_index:
   - block_start = block_index * B
   - block_B = min(B, N - block_start)
   - copy block_B characters from actions into a temporary buffer
   - compress that block (frequency count, tree, codes, bitstream)
   - write block header: K, then (symbol, freq) for each distinct symbol, then compressed_size, then the byte buffer
4. Close file.

The file is a sequence of: [file header][block 0 blob][block 1 blob]...[last block blob].

---

## File-level load

Function: `load_game(const char* filename, uint64_t B, uint64_t N, char* out_actions)`

Steps:

1. Open file in binary read mode.
2. Read and validate signature byte 0xAB.
3. Read seed, M, N, B. (Optionally verify B and N match what the app expects; if not, return error.)
4. For block_index = 0; block_index * B < N; ++block_index:
   - Read K.
   - Read K (symbol, freq) pairs.
   - Read compressed_size and the byte buffer of that size.
   - Build Huffman tree from the pairs.
   - Decompress into the appropriate slice of out_actions: block_start = block_index * B, block_B = min(B, N - block_start).
   - Write block_B characters into out_actions[block_start ... block_start+block_B-1].
5. Close file.
6. Return success or error code.

---

## Special cases and edge conditions

- **N = 0**: No actions. File header still written. No blocks. Load returns empty action array.
- **B larger than N**: Only one block, with block_B = N.
- **Single distinct symbol in a block**: Huffman code length = 1 bit. Tree is one leaf. Encoding writes 1 bit per character. Decoding reads 1 bit per character. Padding: after writing B bits, flush produces a final byte with (8 - (B % 8)) zero bits if B % 8 != 0. The decoder reads exactly B bits and stops; extra padding bits are not consumed.
- **Block_B < B for the last block**: Compression works on the shorter input. Decompression uses block_B as the symbol count, not B. Do not assume all blocks have exactly B symbols.
- **EOF during decode**: If the bitstream runs out before B symbols are decoded, the file is corrupt. Return an error.
- **Tie-breaking determinism**: Must be identical between save and load (same tree, same codes). Use creation_index-based ordering.

---

## Integration with the menu

- **Save (menu 2)**:
  1. Ask for a filename (or use a fixed name like "save.dat").
  2. Obtain current game parameters: seed, M, N, B, and the full action sequence.
  3. Call save_game.
  4. Report success or failure.

- **Load (menu 3)**:
  1. Ask for a filename.
  2. Read file header to get B, N, M, seed.
  3. Allocate action buffer of size N.
  4. Call load_game.
  5. Reconstruct GameState / Player from loaded actions and parameters.
  6. Set the app's current game to the loaded state so Rewind/Continue and Play can use it.

- **Continue / Rewind (menu 4)**:
  - Uses key frames (see below) to jump to a prior action index and resume from there. Save/Load provides persistence; Continue/Rewind provides in-session navigation. They are related but separate.

---

## Key frames (snapshots for rewind and ternary search)

A key frame stores enough to restore the game state at a given action index:

- action_index (uint64_t): how many actions have been applied.
- player position (uint64_t x, uint64_t y) or whatever the game state tracks.
- coin position if the game tracks it.
- any other stateful fields needed to resume deterministically.

Store key frames at regular intervals (e.g., every K actions) or at specific "interesting" points. For ternary search over the action sequence, key frames let us evaluate a midpoint without replaying from the start every time.

Ternary search usage: we have a function f(action_index) that we can evaluate by restoring the state at that index and simulating a few more actions. Ternary search finds the index that minimizes or maximizes f. To evaluate f(mid), restore the key frame nearest to mid (or exactly at mid if we store every index), then simulate forward to mid + lookahead.

Implementation outline:

- After a simulation runs, store key frames periodically.
- Key frame struct: { uint64_t index; uint64_t x; uint64_t y; /* ... */ }.
- Keep an array of key frames sorted by index.
- Restore function: find key frame with index <= target, copy its state, then replay actions from that index up to target. If frames are stored every S actions, replay at most S actions — a trade-off between memory and time.

For ternary search: pick a range [lo, hi] of action indices, evaluate f at m1 = lo + (hi-lo)/3 and m2 = hi - (hi-lo)/3, narrow the range. Use key frames to make each evaluation fast.

---

## No-STL and no-recursion constraints

- BitWriter and BitReader: internal byte buffer can use std::vector for convenience (implementation helper, not the no-STL game logic). If you want to avoid vector entirely, preallocate a fixed-size buffer (e.g., 1 MiB) and track used size; resize manually if needed.
- Huffman tree construction: use a fixed-size array of node pointers (max 256 nodes per block) and manual scanning/insertion. No recursion anywhere — use an explicit stack for tree traversal.
- All loops are iterative.
- File I/O: use standard C file functions (fopen, fread, fwrite, fclose) or C++ fstream. This is I/O, not game logic; either is acceptable.

---

## Testing approach

1. Create a small action sequence with known content (e.g., "AAAAABBBCC" repeated, or purely synthetic bytes).
2. Save it with a known B (e.g., B = 8).
3. Load it back.
4. Compare the loaded action sequence byte-for-byte with the original.
5. Test edge cases: N=0, N=B (one full block), N=B+1 (two blocks, second shorter), single-symbol block, all-distinct block.
6. For ternary search / key frames, test that restoring a frame and replaying a few actions reproduces the same state as a full run up to that point.

---

## Order of implementation

Implement in this order:

1. BitWriter and BitReader with unit tests (encode some bits, decode them, verify round-trip; test flush and padding).
2. Huffman tree construction and code assignment for a small set of frequencies (manual test with known frequencies, verify codes are prefix-free and shorter for higher-frequency symbols).
3. Single-block compress and decompress round-trip (compress a block, decompress it, compare input and output).
4. Multi-block compress/decompress round-trip (simulate several blocks with different content, including a shorter last block).
5. File save and load (write a file, read it back, compare full action sequence).
6. Menu integration for Save and Load.
7. Key frame storage and restore.
8. Ternary search using key frames.
9. Rewind/Continue menu using key frames.

Do not move to the next step until the current step round-trips correctly on a small manual test.

---

## Open decisions to confirm

- File format signature byte value: using 0xAB.
- Block header: K followed by (symbol, freq) pairs, then compressed_size, then byte buffer. Confirm this matches what you want; alternative is to write compressed_size before the pairs, but this order is fine.
- B and N types: using uint64_t throughout for consistency with the LCG and grid size.
- BitWriter buffer: std::vector<uint8_t> allowed as implementation helper. Confirm if you want a pure array instead.
- Key frame interval: how often to store frames (every action, every S actions, or at specific indices). Decide based on memory budget and lookup speed.


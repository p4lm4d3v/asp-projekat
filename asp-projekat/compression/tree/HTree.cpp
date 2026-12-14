#include "HTree.h"

#include <limits>

namespace compression {

HTree::HTree()
    : nodes_(nullptr),
      node_count_(0),
      root_(nullptr),
      frequencies_{},
      codes_{},
      code_lengths_{} {
}

HTree::~HTree() {
    clear();
}

void HTree::clear() {
    delete[] nodes_;
    nodes_ = nullptr;
    node_count_ = 0;
    root_ = nullptr;

    for (Size i = 0; i < SYMBOL_COUNT; ++i) {
        frequencies_[i] = 0;
        code_lengths_[i] = 0;
    }
}

bool HTree::build(const Frequency frequencies[SYMBOL_COUNT]) {
    if (frequencies == nullptr) return false;
    clear();

    nodes_ = new HNode[MAX_HUFFMAN_NODES];
    HNode* active[MAX_HUFFMAN_NODES]{};
    Frequency next_creation_index = 0;

    for (Size symbol = 0; symbol < SYMBOL_COUNT; ++symbol) {
        frequencies_[symbol] = frequencies[symbol];
        if (frequencies[symbol] == 0) continue;

        HNode& node = nodes_[node_count_++];
        node.symbol = static_cast<Symbol>(symbol);
        node.frequency = frequencies[symbol];
        node.creation_index = next_creation_index++;
        node.left = nullptr;
        node.right = nullptr;
        node.parent = nullptr;
        active[node_count_ - 1] = &node;
    }

    if (node_count_ == 0) {
        clear();
        return false;
    }

    Size active_count = node_count_;

    const auto comes_before = [](const HNode* a, const HNode* b) {
        if (a->frequency != b->frequency)
            return a->frequency < b->frequency;
        return a->creation_index < b->creation_index;
    };

    for (Size i = 1; i < active_count; ++i) {
        HNode* value = active[i];
        Size j = i;
        while (j > 0 && comes_before(value, active[j - 1])) {
            active[j] = active[j - 1];
            --j;
        }
        active[j] = value;
    }

    while (active_count > 1) {
        HNode* left = active[0];
        HNode* right = active[1];

        if (std::numeric_limits<Frequency>::max() - left->frequency < right->frequency) {
            clear();
            return false;
        }

        HNode& parent = nodes_[node_count_++];
        parent.symbol = 0;
        parent.frequency = left->frequency + right->frequency;
        parent.creation_index = next_creation_index++;
        parent.left = left;
        parent.right = right;
        parent.parent = nullptr;
        left->parent = &parent;
        right->parent = &parent;

        for (Size i = 2; i < active_count; ++i)
            active[i - 2] = active[i];
        active_count -= 2;

        Size insert_at = 0;
        while (insert_at < active_count && comes_before(active[insert_at], &parent))
            ++insert_at;

        for (Size i = active_count; i > insert_at; --i)
            active[i] = active[i - 1];

        active[insert_at] = &parent;
        ++active_count;
    }

    root_ = active[0];
    if (!assign_codes()) {
        clear();
        return false;
    }

    return true;
}

bool HTree::assign_codes() {
    if (root_ == nullptr) return false;

    if (root_->is_leaf()) {
        codes_[root_->symbol][0] = false;
        code_lengths_[root_->symbol] = 1;
        return true;
    }

    struct WalkEntry {
        HNode* node;
        Bit path[MAX_HUFFMAN_CODE_BITS];
        BitCount depth;
    };

    WalkEntry stack[MAX_HUFFMAN_NODES]{};
    Size stack_size = 0;

    stack[stack_size].node = root_;
    stack[stack_size].depth = 0;
    ++stack_size;

    while (stack_size > 0) {
        const WalkEntry current = stack[--stack_size];
        const HNode* node = current.node;

        if (node->is_leaf()) {
            if (current.depth == 0 || current.depth > MAX_HUFFMAN_CODE_BITS)
                return false;

            code_lengths_[node->symbol] = current.depth;
            for (BitCount i = 0; i < current.depth; ++i)
                codes_[node->symbol][i] = current.path[i];
            continue;
        }

        if (current.depth >= MAX_HUFFMAN_CODE_BITS)
            return false;

        WalkEntry right_entry = current;
        right_entry.node = node->right;
        right_entry.path[right_entry.depth] = true;
        ++right_entry.depth;
        stack[stack_size++] = right_entry;

        WalkEntry left_entry = current;
        left_entry.node = node->left;
        left_entry.path[left_entry.depth] = false;
        ++left_entry.depth;
        stack[stack_size++] = left_entry;
    }

    return true;
}

const HNode* HTree::root() const {
    return root_;
}

Frequency HTree::frequency(const Symbol symbol) const {
    return frequencies_[symbol];
}

bool HTree::get_code(const Symbol symbol, const Bit*& bits, BitCount& bit_count) const {
    bit_count = code_lengths_[symbol];
    bits = codes_[symbol];
    return bit_count != 0;
}

}

#pragma once

#include "../types.h"

namespace compression {

struct HNode {
    Symbol symbol;
    Frequency frequency;
    Frequency creation_index;
    HNode* left;
    HNode* right;
    HNode* parent;

    bool is_leaf() const;
};

}

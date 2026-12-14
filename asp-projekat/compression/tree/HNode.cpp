#include "HNode.h"

namespace compression {

bool HNode::is_leaf() const {
    return left == nullptr && right == nullptr;
}

}

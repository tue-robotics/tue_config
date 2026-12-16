#include "tue/config/reader.hpp"
#include "tue/config/data.hpp"
#include "tue/config/data_pointer.hpp"
#include "tue/config/label.hpp"
#include "tue/config/node.hpp"
#include "tue/config/node_type.hpp"
#include "tue/config/types.hpp"
#include <string>

namespace tue::config
{

// ----------------------------------------------------------------------------------------------------

Reader::Reader(const DataConstPointer& ptr) : idx_(ptr.idx), cfg_(ptr.data) {}

// ----------------------------------------------------------------------------------------------------

Reader::~Reader() = default;

// ----------------------------------------------------------------------------------------------------

bool Reader::read(const std::string& name, NodeType type, const RequiredOrOptional /*opt*/)
{
    Label label;
    NodeIdx child_idx = 0; // Needed for checking if the child node is indeed the type(map/array) we are looking for.
    if (cfg_->getLabel(name, label) && cfg_->nodes[idx_]->readGroup(label, child_idx))
    {
        // check if child matches the type you want to read.
        if (cfg_->nodes[child_idx]->type() == type)
        {
            idx_ = child_idx;
            return true;
        }
    }

    return false;
}

// ----------------------------------------------------------------------------------------------------

bool Reader::end()
{
    NodeIdx const parent = cfg_->getParent(idx_);
    if (parent == static_cast<NodeIdx>(-1))
        return false;

    idx_ = parent;

    // If the parent is an array, go up one more
    if (cfg_->nodes[idx_]->type() == ARRAY)
        idx_ = cfg_->getParent(idx_);

    return true;
}

// ----------------------------------------------------------------------------------------------------

bool Reader::next()
{
    if (cfg_->nodes[idx_]->type() == ARRAY)
        return cfg_->nodes[idx_]->firstChild(idx_);

    NodeIdx const right_sibling = cfg_->getRightSibling(idx_);
    if (right_sibling == static_cast<NodeIdx>(-1))
        return false;

    idx_ = right_sibling;
    return true;
}

// ----------------------------------------------------------------------------------------------------

bool Reader::hasChild(const std::string& name, NodeType type) const
{
    Label label;
    NodeIdx child_idx = 0; // Needed for checking if the child node is indeed the type(map/array) we are looking for.
    if (cfg_->getLabel(name, label) && cfg_->nodes[idx_]->readGroup(label, child_idx))
    {
        // check if child matches the type you want to read.
        return cfg_->nodes[child_idx]->type() == type;
    }
    return false;
}

} // namespace tue::config

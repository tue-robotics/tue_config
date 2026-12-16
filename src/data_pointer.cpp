#include "tue/config/data_pointer.hpp"
#include "tue/config/data.hpp"
#include "tue/config/label.hpp"
#include "tue/config/map.hpp"
#include "tue/config/node_type.hpp"
#include "tue/config/types.hpp"
#include "tue/config/variant.hpp"
#include "tue/config/yaml_emitter.hpp"

#include <boost/smart_ptr/make_shared_object.hpp>
#include <boost/smart_ptr/shared_ptr.hpp>
#include <console_bridge/console.h>
#include <map>
#include <ostream>
#include <string>

namespace tue::config
{

// ----------------------------------------------------------------------------------------------------

namespace
{

// NOLINTNEXTLINE(misc-no-recursion) — recursive merge of nested config trees.
void dataMerge(Data& c1, NodeIdx me_idx, const Data& c2, NodeIdx other_idx, std::string& error)
{
    const NodePtr& n1 = c1.nodes[me_idx];
    const NodePtr& n2 = c2.nodes[other_idx];

    if (n1->type() != n2->type())
    {
        error += "Trying to merge two nodes of different types.\n";
        return;
    }

    if (n1->type() == ARRAY)
    {
        // n1's sequence is completely replaced by n2's sequence
        c1.nodes[me_idx] = n2->deepCopy(c2, me_idx, c1);
    }
    else
    {
        const Map* map1 = dynamic_cast<const Map*>(n1.get());
        const Map* map2 = dynamic_cast<const Map*>(n2.get());

        const boost::shared_ptr<Map> new_map = boost::make_shared<Map>(*map1);

        // Merge children
        const std::map<Label, NodeIdx>& children = map2->map_;
        for (const auto& it2 : children)
        {
            const Label& label2 = it2.first;
            const auto it1 = map1->map_.find(label2);
            if (it1 == map1->map_.end())
            {
                // c1 does not have that child, so add it
                const NodeIdx child_idx = c1.addNode(NodePtr(), me_idx);
                c1.nodes[child_idx] = c2.nodes[it2.second]->deepCopy(c2, child_idx, c1);
                new_map->map_[label2] = child_idx;
            }
            else
            {
                // n1 already has that child. Merge them.
                dataMerge(c1, it1->second, c2, it2.second, error);
            }
        }

        // Merge values
        const std::map<Label, Variant>& values = map2->values;
        for (const auto& it2 : values)
        {
            new_map->values[it2.first] = it2.second;
        }

        c1.nodes[me_idx] = new_map;
    }
}

} // namespace

// ----------------------------------------------------------------------------------------------------

bool DataPointer::add(const DataConstPointer& ptr)
{
    if (!data)
    {
        data = boost::make_shared<Data>(*ptr.data);
        return true;
    }

    if (!ptr.data)
        return true;

    //    std::cout << std::endl;
    //    std::cout << "----- MERGING ----" << std::endl;
    //    std::cout << *this << std::endl;
    //    std::cout << "-----  WITH   ----" << std::endl;
    //    std::cout << ptr << std::endl;

    std::string error;
    dataMerge(*data, idx, *ptr.data, ptr.idx, error);

    if (!error.empty())
    {
        CONSOLE_BRIDGE_logError("DataPointer::add: %s", error.c_str());
        return false;
    }

    //    std::cout << "------ RESULT -------" << std::endl;
    //    std::cout << *this << std::endl;
    //    std::cout << "------ ---- -------" << std::endl;

    return true;
}

// ----------------------------------------------------------------------------------------------------

DataPointer::DataPointer() : data(new Data), idx(0) {}

// ----------------------------------------------------------------------------------------------------

bool DataPointer::empty() const
{
    return (data->nodes.empty() || (data->nodes.size() == 1 && data->nodes[0]->empty()));
}

// ----------------------------------------------------------------------------------------------------

DataConstPointer::DataConstPointer() : data(new Data), idx(0) {}

// ----------------------------------------------------------------------------------------------------

bool DataConstPointer::empty() const
{
    return (data->nodes.empty() || (data->nodes.size() == 1 && data->nodes[0]->empty()));
}

// ----------------------------------------------------------------------------------------------------

std::ostream& operator<<(std::ostream& out, const DataConstPointer& d)
{
    YAMLEmitter::emit(d, out);
    return out;
}

// ----------------------------------------------------------------------------------------------------

std::ostream& operator<<(std::ostream& out, const DataPointer& d)
{
    YAMLEmitter::emit(d, out);
    return out;
}

} // namespace tue::config

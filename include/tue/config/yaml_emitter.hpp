#ifndef TUE_CONFIG_YAML_EMITTER_HPP_
#define TUE_CONFIG_YAML_EMITTER_HPP_

#include "tue/config/types.hpp"

#include <string>

namespace tue
{

namespace config
{

class Data;

class YAMLEmitter
{

public:
    YAMLEmitter();

    static void emit(const tue::config::DataConstPointer& cfg, std::ostream& out, const std::string& indent = "");
};

} // end namespace config

} // end namespace tue

#endif

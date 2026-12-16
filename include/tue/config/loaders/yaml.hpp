#ifndef TUE_CONFIG_LOADERS_YAML_HPP_
#define TUE_CONFIG_LOADERS_YAML_HPP_

#include "tue/config/resolve_config.hpp"

#include <istream>
#include <string>

namespace tue
{

namespace config
{

/**
 * Forward declaration of ReaderWriter class
 */
class ReaderWriter;

/**
 * @brief loadFromYAMLStream loads a yaml stream into a ReaderWriter class
 * @param stream input stream
 * @param config object in which the data is stored
 * @return indicates success
 */
bool loadFromYAMLStream(std::istream& stream,
                        ReaderWriter& config,
                        const ResolveConfig& resolve_config = ResolveConfig::defaultConfig());

/**
 * @brief loadFromYAMLString loads a yaml string into a ReaderWriter class
 * @param string input string (yaml)
 * @param config object in which the data is stored
 * @return indicates success
 */
bool loadFromYAMLString(const std::string& string,
                        ReaderWriter& config,
                        const ResolveConfig& resolve_config = ResolveConfig::defaultConfig());

/**
 * @brief loadFromYAMLFile loads a yaml file into a ReaderWriter class
 * @param filename input file
 * @param config object in which the data is stored
 * @return indicates success
 */
bool loadFromYAMLFile(const std::string& filename,
                      ReaderWriter& config,
                      const ResolveConfig& resolve_config = ResolveConfig::defaultConfig());

} // namespace config

} // namespace tue

#endif

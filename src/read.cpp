#include "tue/config/read.hpp"

#include "tue/config/data_pointer.hpp"
#include "tue/config/loaders/yaml.hpp"
#include "tue/config/reader_writer.hpp"
#include "tue/config/resolve_config.hpp"
#include <istream>
#include <string>

namespace tue::config
{

// ----------------------------------------------------------------------------------------------------

DataPointer fromString(const std::string& s, const ResolveConfig& resolve_config)
{
    ReaderWriter reader;
    if (!tue::config::loadFromYAMLString(s, reader, resolve_config))
        throw ParseException(reader.error());

    return reader.data();
}

// ----------------------------------------------------------------------------------------------------

DataPointer fromStream(std::istream& s, const ResolveConfig& resolve_config)
{
    ReaderWriter reader;
    if (!tue::config::loadFromYAMLStream(s, reader, resolve_config))
        throw ParseException(reader.error());

    return reader.data();
}

// ----------------------------------------------------------------------------------------------------

DataPointer fromFile(const std::string& filename, const ResolveConfig& resolve_config)
{
    ReaderWriter reader;
    if (!tue::config::loadFromYAMLFile(filename, reader, resolve_config))
        throw ParseException("While parsing '" + filename + "':\n\n" + reader.error());

    return reader.data();
}

// ----------------------------------------------------------------------------------------------------

DataPointer fromFile(const char* filename, const ResolveConfig& resolve_config)
{
    ReaderWriter reader;
    if (!tue::config::loadFromYAMLFile(filename, reader, resolve_config))
        throw ParseException("While parsing '" + std::string(filename) + "':\n\n" + reader.error());

    return reader.data();
}

// ----------------------------------------------------------------------------------------------------

} // namespace tue::config

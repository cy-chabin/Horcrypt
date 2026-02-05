#ifndef CONFIG_H
#define CONFIG_H


#include <cstdint>


namespace Algebra::Internals
{
    namespace Types
    {
        // maximum size of a group = 4_294_967_296
        using group_size_t = std::uint32_t;

        // maximum size of a field = 256
        using field_size_t = std::uint8_t;

        // maximum degree of a polynomial = 255
        using dim_size_t = std::uint8_t;
    }

    using namespace Types;
}


#endif

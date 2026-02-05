#ifndef POWER_H
#define POWER_H


#include <μconfig.h>


namespace Algebra::Internals
{
    namespace Pow
    {
        constexpr group_size_t pow(group_size_t N, dim_size_t d)
        {
            if (d==0) return 1;
            if (d%2==0) return pow(N*N, d/2);
            return N*pow(N, d-1);
        }
    }

    using namespace Pow;
}


#endif

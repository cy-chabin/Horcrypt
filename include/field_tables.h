#ifndef FIELD_TABLES_H
#define FIELD_TABLES_H

#include <array>
#include <μconfig.h>


namespace Algebra::Internals::Fields
{
    /*  𝔽₄ is the finite field 𝔽₂[𝑥]/(𝑃) = 𝔽₂[α]
        with 𝑃 := 𝑥² + 𝑥 + 1 and α := 𝑥 mod 𝑃  */

    struct 𝔽₄Tables
    {
        /*  dictionary:

            number in base 2 <=>
            number in base α, i.e.

            0 <=> 0
            1 <=> 1
            2 <=> α
            3 <=> α + 1  */

        using Table = std::array<std::array<field_size_t, 4>, 4>;

        static constexpr Table add
        {{
            {0, 1, 2, 3},
            {1, 0, 3, 2},
            {2, 3, 0, 1},
            {3, 2, 1, 0}
        }};

        static constexpr Table mul
        {{
            {0, 0, 0, 0},
            {0, 1, 2, 3},
            {0, 2, 3, 1},
            {0, 3, 1, 2}
        }};

        static constexpr Table div
        {{
            {4, 0, 0, 0},
            {4, 1, 3, 2},
            {4, 2, 1, 3},
            {4, 3, 2, 1}
        }};
    };




    /*  𝔽₈ is the finite field 𝔽₂[𝑥]/(𝑃) = 𝔽₂[α]
        with 𝑃 := 𝑥³ + 𝑥 + 1 and α := 𝑥 mod 𝑃  */

    struct 𝔽₈Tables
    {
        /*  dictionary:

            number in base 2 <=>
            number in base α, i.e.

            0 <=> 0
            1 <=> 1
            2 <=> α
            3 <=> α + 1
            4 <=> α²
            5 <=> α² + 1
            6 <=> α² + α
            7 <=> α² + α + 1  */

        using Table = std::array<std::array<field_size_t, 8>, 8>;

        static constexpr Table add
        {{
            {0, 1, 2, 3, 4, 5, 6, 7},
            {1, 0, 3, 2, 5, 4, 7, 6},
            {2, 3, 0, 1, 6, 7, 4, 5},
            {3, 2, 1, 0, 7, 6, 5, 4},
            {4, 5, 6, 7, 0, 1, 2, 3},
            {5, 4, 7, 6, 1, 0, 3, 2},
            {6, 7, 4, 5, 2, 3, 0, 1},
            {7, 6, 5, 4, 3, 2, 1, 0}
        }};

        static constexpr Table mul
        {{
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, 1, 2, 3, 4, 5, 6, 7},
            {0, 2, 4, 6, 3, 1, 7, 5},
            {0, 3, 6, 5, 7, 4, 1, 2},
            {0, 4, 3, 7, 6, 2, 5, 1},
            {0, 5, 1, 4, 2, 7, 3, 6},
            {0, 6, 7, 1, 5, 3, 2, 4},
            {0, 7, 5, 2, 1, 6, 4, 3}
        }};

        static constexpr Table div
        {{
            {8, 0, 0, 0, 0, 0, 0, 0},
            {8, 1, 5, 6, 7, 2, 3, 4},
            {8, 2, 1, 7, 5, 4, 6, 3},
            {8, 3, 4, 1, 2, 6, 5, 7},
            {8, 4, 2, 5, 1, 3, 7, 6},
            {8, 5, 7, 3, 6, 1, 4, 2},
            {8, 6, 3, 2, 4, 7, 1, 5},
            {8, 7, 6, 4, 3, 5, 2, 1}
        }};
    };
}


#endif

#ifndef FIELDS_H
#define FIELDS_H


#include <field_class.h>
#include <field_tables.h>


namespace Algebra::Internals
{
    namespace Fields
    {
        using 𝔽₄ = 𝕂<𝔽₄Tables>;
        using 𝔽₈ = 𝕂<𝔽₈Tables>;

        inline constexpr auto 𝔽₄_elts {𝕂_elts<𝔽₄>};
        inline constexpr auto 𝔽₄_star {𝕂_star<𝔽₄>};
        inline constexpr auto 𝔽₈_elts {𝕂_elts<𝔽₈>};
        inline constexpr auto 𝔽₈_star {𝕂_star<𝔽₈>};
    }

    using namespace Fields;
}


#endif

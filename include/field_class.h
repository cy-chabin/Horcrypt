#ifndef FIELD_CLASS_H
#define FIELD_CLASS_H


#include <bit>
#include <iostream>
#include <stdexcept>
#include <cassert>
#include <μconfig.h>


namespace Algebra::Internals::Fields
{
    template <typename Tables>
    class 𝕂
    {
    public:
        static constexpr group_size_t size {(Tables::add).size()};

        constexpr 𝕂(field_size_t value = 0)
            : value_ {value}
        {
            assert(value < size && "Field constructor argument must be "
                                   "inferior to the size of the field.");
            if (value >= size)
                throw std::out_of_range("Field constructor argument "
                                        "must be inferior to the "
                                        "size of the field.");
        }
        
        friend constexpr 𝕂 operator+(const 𝕂& a, const 𝕂& b)
            { return Tables::add[a.value_][b.value_]; }

        // we will only consider fields of characteristic 2
        friend constexpr 𝕂 operator-(const 𝕂& a, const 𝕂& b)
            { return Tables::add[a.value_][b.value_]; }

        friend constexpr 𝕂 operator*(const 𝕂& a, const 𝕂& b)
            { return Tables::mul[a.value_][b.value_]; }

        friend constexpr 𝕂 operator/(const 𝕂& a, const 𝕂& b)
        {
            assert(b.value_ != 0 && "Element 0 is not invertible.");
            if (b.value_ == 0)
                throw std::invalid_argument("Element 0 is not invertible.");
            return Tables::div[a.value_][b.value_];
        }
        
        friend constexpr 𝕂 operator-(const 𝕂& a)
            { return Tables::add[0][a.value_]; }

        // increment operator to generate all elements of the field
        constexpr 𝕂& operator++()
        {
            if (++value_ == size)
                value_ = 0;
            return *this;
        }

        constexpr 𝕂& operator+=(const 𝕂& a) {return *this = *this + a;}
        constexpr 𝕂& operator-=(const 𝕂& a) {return *this = *this - a;}
        constexpr 𝕂& operator*=(const 𝕂& a) {return *this = *this * a;}
        constexpr 𝕂& operator/=(const 𝕂& a) {return *this = *this / a;}

        friend constexpr bool operator==(const 𝕂& a, const 𝕂& b)
            { return a.value_ == b.value_; }

        friend constexpr bool operator!=(const 𝕂& a, const 𝕂& b)
            { return a.value_ != b.value_; }

        template <typename tables>
        friend std::ostream& operator<<(std::ostream& os, const 𝕂<tables>& elt);

    private:
        field_size_t value_;
    };


    template <typename Tables>
    std::ostream& operator<<(std::ostream& os, const 𝕂<Tables>& elt)
    {
        if (elt.value_ == 0)
        {
            os << 0;
            return os;
        }

        auto highest {std::bit_width(elt.value_)};
        auto lowest {std::countr_zero(elt.value_)};

        for (auto i {highest}; i --> lowest;)
        {
            if (i == highest-1 && i != lowest)
                os << "(";
            if (i != highest-1)
                os << " + ";
            if ((elt.value_ >> i) & 1u)
            {
                switch (i)
                {
                case 0: os << 1; break;
                case 1: os << "α"; break;
                default: os << "α^" << i+0; break;
                }
            }
            if (i != highest-1 && i == lowest)
                os << ")";
        }
        return os;
    }


    template <typename k>
    inline constexpr k α {2};


    template <typename k, group_size_t q>
    constexpr auto generate_𝕂_elts(k start = k{})
    {
        std::array<k, q> 𝕂_elts {};
        k current_elt {start};
        𝕂_elts[0] = current_elt;

        for (group_size_t i {1}; i < q; ++i)
            𝕂_elts[i] = ++current_elt;
        return 𝕂_elts;
    }

    template <typename k>
    inline constexpr auto 𝕂_elts {generate_𝕂_elts<k, k::size>()};

    template <typename k>
    inline constexpr auto 𝕂_star {generate_𝕂_elts<k, k::size-1>(k{1})};
}


#endif

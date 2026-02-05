#ifndef POLYNOMIALS_H
#define POLYNOMIALS_H

#include <iostream>
#include <array>
#include <stdexcept>
#include <cassert>
#include <power.h>


namespace Algebra::Internals::Polynomials
{
    /*  Given a field 𝑘, Pol<𝑘, 𝑑> is the vector space 𝑘_{𝑑-1}[𝑥], that is,
        the vector space of polynomials in 𝑥 over 𝑘 of degree at most 𝑑-1.  */
    template <typename k, dim_size_t d>
    class Pol
    {
    public:
        /*  Warning on constructor Pol: {λ₀, λ₁} will be interpreted
            as the polynomial λ₁𝑥 + λ₀, i.e. the list initializer
            is in ascending order of powers of 𝑥.  */
        constexpr Pol(std::array<k, d> coeffs = {})
            : coeffs_ {coeffs}
        {
            assert(coeffs.size() == d && "Coefficient array size must be d.");
            if (coeffs.size() != d)
                throw std::out_of_range("Coefficient array size must be d.");
        }


        constexpr dim_size_t deg() const
        {
            for (dim_size_t degree {d}; degree --> 0;)
                if (coeffs_[degree] != k{})
                    return degree;

            /*  In this implementation, 0 is of degree 0.
                This is okay because the degree is only used to verify
                there is no overflow in polynomial multiplication.  */
            return 0;
        }

        template <typename K, dim_size_t D>
        friend constexpr Pol<K, D> operator+(const Pol<K, D>& pol1,
                                             const Pol<K, D>& pol2);

        template <typename K, dim_size_t D>
        friend constexpr Pol<K, D> operator-(const Pol<K, D>& pol1,
                                             const Pol<K, D>& pol2);

        template <typename K, dim_size_t D>
        friend constexpr Pol<K, D> operator*(const Pol<K, D>& pol1,
                                             const Pol<K, D>& pol2);

        constexpr Pol& operator+=(const Pol& other) { return *this = *this + other; }
        constexpr Pol& operator-=(const Pol& other) { return *this = *this - other; }    
        constexpr Pol& operator*=(const Pol& other) { return *this = *this * other; }

        friend constexpr bool operator==(const Pol<k, d>& pol1,
                                         const Pol<k, d>& pol2)
            { return pol1.coeffs_ == pol2.coeffs_; }

        friend constexpr bool operator!=(const Pol<k, d>& pol1,
                                         const Pol<k, d>& pol2)
            { return pol1.coeffs_ != pol2.coeffs_; }


        // increment operator to generate all polynomials
        constexpr Pol& operator++()
        {
            bool carry {true};
            for (dim_size_t i {}; carry && i < d; ++i)
                carry = ++coeffs_[i] == k{};
            return *this;
        }

        // polynomial evaluation
        constexpr k operator()(const k& scalar) const
        {
            k result {coeffs_[0]};
            k scalar_pow_i {1};
            for (dim_size_t i {1}; i < d; ++i)
            {
                scalar_pow_i *= scalar;
                result += coeffs_[i] * scalar_pow_i;
            }
            return result;
        }

        template <typename K, dim_size_t D>
        friend std::ostream& operator<<(std::ostream& os, const Pol<K, D>& poly);

    private:
        std::array<k, d> coeffs_;  // coeffs_[i] is the coefficient in front of 𝑥^i
    };

    template <typename k, dim_size_t d>
    inline constexpr Pol<k, d> 𝑥 {{0, 1}};


    template <typename k, dim_size_t d>
    constexpr Pol<k, d> operator+(const Pol<k, d>& pol1,
                                  const Pol<k, d>& pol2)
    {
        std::array<k, d> sum {};
        for (dim_size_t i {}; i < d; ++i)
            sum[i] = pol1.coeffs_[i] + pol2.coeffs_[i];
        return {sum};
    }

    template <typename k, dim_size_t d>
    constexpr Pol<k, d> operator-(const Pol<k, d>& pol1,
                                  const Pol<k, d>& pol2)
    {
        std::array<k, d> diff {};
        for (dim_size_t i {}; i < d; ++i)
            diff[i] = pol1.coeffs_[i] - pol2.coeffs_[i];
        return {diff};
    }

    template <typename k, dim_size_t d>
    constexpr Pol<k, d> operator*(const Pol<k, d>& pol1,
                                  const Pol<k, d>& pol2)
    {
        assert(d >= pol1.deg() + pol2.deg() && "Degree overflow.");
        if (d < pol1.deg() + pol2.deg())
            throw std::overflow_error("Degree overflow.");

        std::array<k, d> prod {};
        for (dim_size_t i {}; i < d; ++i)
            for (dim_size_t j {}; j <= i; ++j)
                prod[i] += pol1.coeffs_[j] * pol2.coeffs_[i-j];
        return {prod};
    }


    template <typename k, dim_size_t d>
    std::ostream& operator<<(std::ostream& os, const Pol<k, d>& poly)
    {
        if (poly == Pol<k, d>{})
            { os << 0; return os; }

        dim_size_t highest {static_cast<dim_size_t>(poly.deg()+1)};
        dim_size_t lowest {0};
        while (poly.coeffs_[lowest] == k{})
            ++lowest;
        
        for (dim_size_t i {highest}; i --> lowest;)
        {
            if (poly.coeffs_[i] == k{})
                continue;

            if (i != highest-1)
                os << " + ";

            if (poly.coeffs_[i] == k{1})
            {
                switch (i)
                {
                case 0: os << poly.coeffs_[i]; break;
                case 1: os << "𝑥"; break;
                default: os << "𝑥^" << i+0; break;
                }
            }
            else
            {
                switch (i)
                {
                case 0: os << poly.coeffs_[i]; break;
                case 1: os << poly.coeffs_[i] << "𝑥"; break;
                default: os << poly.coeffs_[i] << "𝑥^" << i+0; break;
                }
            }
        }
        return os;
    }


    template <typename k, group_size_t N, dim_size_t d>
    constexpr auto generate_pol_elts()
    {
        constexpr auto nb_pol {pow(N, d)};
        std::array<Pol<k, d>, nb_pol> pol_elts {};

        Pol<k, d> current_pol {};
        pol_elts[0] = current_pol;

        for (group_size_t i {1}; i < nb_pol; ++i)
            pol_elts[i] = ++current_pol;
        return pol_elts;
    } 

    template <typename k, group_size_t N, dim_size_t d>
    inline constexpr std::array<Pol<k, d>, pow(N,d)>
        Pol_elts {generate_pol_elts<k, N, d>()};


    // TODO: move lagrange interp in a new header file with
    // other functions more user-oriented (adding padding
    // if necessary and cutting secret in blocs of 2 or 3)

    // Lagrange interpolation
    template <typename k, dim_size_t d>
    constexpr Pol<k, d> lagrange(std::array<k, d> key_indexes,
                                 std::array<k, d> key_values)
    {
        Pol<k, d> result {};
        for (dim_size_t i {}; i < d; ++i)
        {
            Pol<k, d> term_i {{1}};
            for (dim_size_t j {}; j < d; ++j)
            {
                if (i==j) continue;
                term_i *= Pol<k, d> {{key_values[i] * key_indexes[j] /
                                     (key_indexes[j] - key_indexes[i]),
                                     
                                      key_values[i] /
                                     (key_indexes[i] - key_indexes[j])}};
            }
            result += term_i;
        }
        return result;
    }
}

namespace Algebra::Internals
{
    using namespace Polynomials;
}


#endif

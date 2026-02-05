#include <algebra.h>
#include <properties.h>

using namespace Algebra::Internals::Fields;
using namespace AlgebraTesting;


/*  Verifiying field axioms is sufficient to verify
    that 𝔽₄ (resp. 𝔽₈) is correctly implemented,
    as all fields of cardinal 4 (resp. 8) are isomorphic.  */

TEST(𝔽₄Test, Has_Four_Elements)
{
    EXPECT_EQ(𝔽₄::size, 4uz);
    EXPECT_EQ(𝔽₄_elts.size(), 4uz);
    for (field_size_t i {}; i < 𝔽₄_elts.size(); ++i)
        for (field_size_t j {}; j < i; ++j)
            EXPECT_NE(𝔽₄_elts[i], 𝔽₄_elts[j]);
}

TEST(𝔽₄Test, Is_Field)
{
    is_abelian_group
        <𝔽₄, 4, std::plus<𝔽₄>, std::minus<𝔽₄>>
        (𝔽₄_elts, 𝔽₄{0});
    is_abelian_group
        <𝔽₄, 3, std::multiplies<𝔽₄>, std::divides<𝔽₄>>
        (𝔽₄_star, 𝔽₄{1});
    distributivity<𝔽₄, 4>(𝔽₄_elts);
}

TEST(𝔽₈Test, Has_Eight_Elements)
{
    EXPECT_EQ(𝔽₈::size, 8uz);
    EXPECT_EQ(𝔽₈_elts.size(), 8uz);
    for (field_size_t i {}; i < 𝔽₈_elts.size(); ++i)
        for (field_size_t j {}; j < i; ++j)
            EXPECT_NE(𝔽₈_elts[i], 𝔽₈_elts[j]);
}

TEST(𝔽₈Test, Is_Field)
{
    is_abelian_group
        <𝔽₈, 8, std::plus<𝔽₈>, std::minus<𝔽₈>>
        (𝔽₈_elts, 𝔽₈{0});
    is_abelian_group
        <𝔽₈, 7, std::multiplies<𝔽₈>, std::divides<𝔽₈>>
        (𝔽₈_star, 𝔽₈{1});
    distributivity<𝔽₈, 8>(𝔽₈_elts);
}



// Testing the field class general behavior

TEST(𝕂Test, Constructor_Rejections)
{
    EXPECT_NO_THROW(𝔽₄{0});
    EXPECT_NO_THROW(𝔽₄{3});
    EXPECT_REJECTION(𝔽₄{4}, std::out_of_range);
    EXPECT_REJECTION(
        𝔽₄{std::numeric_limits<field_size_t>::max()},
        std::out_of_range
    );
}

TEST(𝕂Test, Operators_Concordance)
{
    op_equal_concordance
        <𝔽₄, 4, 4, std::plus<𝔽₄>, plus_equal>
        (𝔽₄_elts, 𝔽₄_elts);
    op_equal_concordance
        <𝔽₄, 4, 4, std::minus<𝔽₄>, minus_equal>
        (𝔽₄_elts, 𝔽₄_elts);
    op_equal_concordance
        <𝔽₄, 4, 4, std::multiplies<𝔽₄>, multiplies_equal>
        (𝔽₄_elts, 𝔽₄_elts);
    op_equal_concordance
        <𝔽₄, 4, 3, std::divides<𝔽₄>, divides_equal>
        (𝔽₄_elts, 𝔽₄_star);

    inv_op_concordance
        <𝔽₄, 4, 4, std::plus<𝔽₄>, std::minus<𝔽₄>>
        (𝔽₄_elts, 𝔽₄_elts, 𝔽₄{0});
    inv_op_concordance
        <𝔽₄, 4, 3, std::multiplies<𝔽₄>, std::divides<𝔽₄>>
        (𝔽₄_elts, 𝔽₄_star, 𝔽₄{1});

    unary_op_concordance
        <𝔽₄, 4, std::minus<𝔽₄>, std::negate<𝔽₄>>
        (𝔽₄_elts, 𝔽₄{0});
}


TEST(𝕂Test, Division_By_Zero)
{
    for (const auto& elt : 𝔽₄_elts)
        EXPECT_REJECTION(elt/𝔽₄{0}, std::invalid_argument);
}

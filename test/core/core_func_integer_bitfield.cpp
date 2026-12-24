// Regression tests for bitfieldExtract, bitfieldInsert and findMSB against the GLSL 4.20.8
// specification (section 8.8), for signed and unsigned 32 and 64 bit types, including the
// field widths and offsets that used to rely on undefined behavior.

#include <glm/integer.hpp>
#include <glm/vector_relational.hpp>
#include <glm/ext/vector_int4.hpp>
#include <glm/ext/vector_uint4.hpp>
#include <glm/ext/scalar_int_sized.hpp>
#include <glm/ext/scalar_uint_sized.hpp>
#include <limits>
#include <type_traits>

namespace reference
{
	// Straightforward reference implementation working on the unsigned type, bit by bit.
	template<typename genIUType>
	static genIUType extract(genIUType Value, int Offset, int Bits)
	{
		typedef typename std::make_unsigned<genIUType>::type U;
		int const Width = static_cast<int>(sizeof(genIUType) * 8);

		U const In = static_cast<U>(Value);
		U Out = 0;
		for(int i = 0; i < Bits; ++i)
			if((In >> (Offset + i)) & 1)
				Out = static_cast<U>(Out | (U(1) << i));

		// Signed types: the most significant bits are set to the value of bit offset + bits - 1.
		if(std::numeric_limits<genIUType>::is_signed && Bits > 0 && Bits < Width && ((In >> (Offset + Bits - 1)) & 1))
			for(int i = Bits; i < Width; ++i)
				Out = static_cast<U>(Out | (U(1) << i));

		return static_cast<genIUType>(Out);
	}

	template<typename genIUType>
	static genIUType insert(genIUType Base, genIUType Insert, int Offset, int Bits)
	{
		typedef typename std::make_unsigned<genIUType>::type U;

		U Out = static_cast<U>(Base);
		for(int i = 0; i < Bits; ++i)
		{
			U const Bit = static_cast<U>(U(1) << (Offset + i));
			if((static_cast<U>(Insert) >> i) & 1)
				Out = static_cast<U>(Out | Bit);
			else
				Out = static_cast<U>(Out & ~Bit);
		}
		return static_cast<genIUType>(Out);
	}

	// Bit number of the most significant bit that differs from the sign bit (the most
	// significant 1 for non-negative values, the most significant 0 for negative values),
	// -1 when there is none.
	template<typename genIUType>
	static int findMSB(genIUType Value)
	{
		typedef typename std::make_unsigned<genIUType>::type U;
		int const Width = static_cast<int>(sizeof(genIUType) * 8);

		U const In = static_cast<U>(Value);
		bool const Negative = std::numeric_limits<genIUType>::is_signed && ((In >> (Width - 1)) & 1);
		for(int i = Width - 1; i >= 0; --i)
			if((((In >> i) & 1) != 0) != Negative)
				return i;
		return -1;
	}
}//namespace reference

namespace bitfieldExtract
{
	static int test_signed_sign_extension()
	{
		int Error = 0;

		Error += glm::bitfieldExtract(-1, 0, 8) == -1 ? 0 : 1;
		Error += glm::bitfieldExtract(0x80, 0, 8) == -128 ? 0 : 1;
		Error += glm::bitfieldExtract(0x7f, 0, 8) == 127 ? 0 : 1;
		Error += glm::bitfieldExtract(0xf0, 4, 4) == -1 ? 0 : 1;
		Error += glm::bitfieldExtract(0x70, 4, 4) == 7 ? 0 : 1;
		Error += glm::bitfieldExtract(0x80, 4, 4) == -8 ? 0 : 1;
		Error += glm::bitfieldExtract(std::numeric_limits<int>::min(), 31, 1) == -1 ? 0 : 1;
		Error += glm::bitfieldExtract(-1, 16, 0) == 0 ? 0 : 1;

		Error += glm::bitfieldExtract(glm::int64(-1), 0, 8) == -1 ? 0 : 1;
		Error += glm::bitfieldExtract(glm::int64(0x80), 0, 8) == -128 ? 0 : 1;
		Error += glm::bitfieldExtract(glm::int64(-1), 8, 40) == -1 ? 0 : 1;
		Error += glm::bitfieldExtract(glm::int64(1) << 39, 0, 40) == -(glm::int64(1) << 39) ? 0 : 1;
		Error += glm::bitfieldExtract(std::numeric_limits<glm::int64>::min(), 63, 1) == -1 ? 0 : 1;

		glm::ivec4 const Result = glm::bitfieldExtract(glm::ivec4(-1, 0x80, 0x7f, 0xf0), 0, 8);
		Error += glm::all(glm::equal(Result, glm::ivec4(-1, -128, 127, -16))) ? 0 : 1;

		return Error;
	}

	static int test_64bit_widths()
	{
		int Error = 0;

		glm::uint64 const AllOnes = std::numeric_limits<glm::uint64>::max();

		for(int Bits = 1; Bits <= 64; ++Bits)
		{
			glm::uint64 const Expected = Bits == 64 ? AllOnes : (glm::uint64(1) << Bits) - 1;
			Error += glm::bitfieldExtract(AllOnes, 0, Bits) == Expected ? 0 : 1;
			Error += glm::bitfieldExtract(glm::uint64(0), 0, Bits) == 0 ? 0 : 1;
		}

		Error += glm::bitfieldExtract(AllOnes, 0, 40) == 0xffffffffffull ? 0 : 1;
		Error += glm::bitfieldExtract(AllOnes, 0, 63) == 0x7fffffffffffffffull ? 0 : 1;
		Error += glm::bitfieldExtract(AllOnes, 24, 40) == 0xffffffffffull ? 0 : 1;
		Error += glm::bitfieldExtract(glm::uint64(0x123456789abcdef0ull), 8, 48) == 0x3456789abcdeull ? 0 : 1;
		Error += glm::bitfieldExtract(glm::int64(0x123456789abcdef0ll), 8, 48) == 0x3456789abcdell ? 0 : 1;
		Error += glm::bitfieldExtract(glm::int64(-1), 0, 63) == -1 ? 0 : 1;

		return Error;
	}

	// Every valid (Offset, Bits) pair, including Bits == 0 and Offset == width with Bits == 0.
	template<typename genIUType>
	static int test_all_fields(genIUType const Value)
	{
		int Error = 0;
		int const Width = static_cast<int>(sizeof(genIUType) * 8);

		for(int Offset = 0; Offset <= Width; ++Offset)
		for(int Bits = 0; Offset + Bits <= Width; ++Bits)
			Error += glm::bitfieldExtract(Value, Offset, Bits) == reference::extract(Value, Offset, Bits) ? 0 : 1;

		return Error;
	}

	static int test_all_fields()
	{
		int Error = 0;

		glm::uint32 const Data32[] = {0u, 1u, 0x7fffffffu, 0x80000000u, 0xffffffffu, 0x0f0f0f0fu, 0xdeadbeefu, 0x80000001u};
		for(std::size_t i = 0; i < sizeof(Data32) / sizeof(Data32[0]); ++i)
		{
			Error += test_all_fields<glm::uint32>(Data32[i]);
			Error += test_all_fields<glm::int32>(static_cast<glm::int32>(Data32[i]));
		}

		glm::uint64 const Data64[] = {0ull, 1ull, 0x7fffffffffffffffull, 0x8000000000000000ull, 0xffffffffffffffffull, 0x0f0f0f0f0f0f0f0full, 0xdeadbeefcafebabeull, 0x8000000000000001ull};
		for(std::size_t i = 0; i < sizeof(Data64) / sizeof(Data64[0]); ++i)
		{
			Error += test_all_fields<glm::uint64>(Data64[i]);
			Error += test_all_fields<glm::int64>(static_cast<glm::int64>(Data64[i]));
		}

		return Error;
	}

	static int test_vector()
	{
		int Error = 0;

		glm::uvec4 const U(0xffffffffu, 0x80000000u, 0x0f0f0f0fu, 0u);
		glm::ivec4 const I(-1, std::numeric_limits<int>::min(), 0x0f0f0f0f, 0);
		int const Offsets[] = {0, 1, 8, 31, 32};

		for(int Offset : Offsets)
		for(int Bits = 0; Offset + Bits <= 32; ++Bits)
		{
			glm::uvec4 const ResultU = glm::bitfieldExtract(U, Offset, Bits);
			glm::ivec4 const ResultI = glm::bitfieldExtract(I, Offset, Bits);
			for(int c = 0; c < 4; ++c)
			{
				Error += ResultU[c] == reference::extract(U[c], Offset, Bits) ? 0 : 1;
				Error += ResultI[c] == reference::extract(I[c], Offset, Bits) ? 0 : 1;
			}
		}

		return Error;
	}

	static int test()
	{
		int Error = 0;

		Error += test_signed_sign_extension();
		Error += test_64bit_widths();
		Error += test_all_fields();
		Error += test_vector();

		return Error;
	}
}//namespace bitfieldExtract

namespace bitfieldInsert
{
	template<typename genIUType>
	static int test_all_fields(genIUType const Base, genIUType const Insert)
	{
		int Error = 0;
		int const Width = static_cast<int>(sizeof(genIUType) * 8);

		for(int Offset = 0; Offset <= Width; ++Offset)
		for(int Bits = 0; Offset + Bits <= Width; ++Bits)
			Error += glm::bitfieldInsert(Base, Insert, Offset, Bits) == reference::insert(Base, Insert, Offset, Bits) ? 0 : 1;

		return Error;
	}

	static int test_all_fields()
	{
		int Error = 0;

		glm::uint32 const Data32[] = {0u, 1u, 0x7fffffffu, 0x80000000u, 0xffffffffu, 0xdeadbeefu, 0x80000001u};
		for(std::size_t i = 0; i < sizeof(Data32) / sizeof(Data32[0]); ++i)
		for(std::size_t j = 0; j < sizeof(Data32) / sizeof(Data32[0]); ++j)
		{
			Error += test_all_fields<glm::uint32>(Data32[i], Data32[j]);
			Error += test_all_fields<glm::int32>(static_cast<glm::int32>(Data32[i]), static_cast<glm::int32>(Data32[j]));
		}

		glm::uint64 const Data64[] = {0ull, 1ull, 0x7fffffffffffffffull, 0x8000000000000000ull, 0xffffffffffffffffull, 0xdeadbeefcafebabeull, 0x8000000000000001ull};
		for(std::size_t i = 0; i < sizeof(Data64) / sizeof(Data64[0]); ++i)
		for(std::size_t j = 0; j < sizeof(Data64) / sizeof(Data64[0]); ++j)
		{
			Error += test_all_fields<glm::uint64>(Data64[i], Data64[j]);
			Error += test_all_fields<glm::int64>(static_cast<glm::int64>(Data64[i]), static_cast<glm::int64>(Data64[j]));
		}

		return Error;
	}

	static int test_fixed()
	{
		int Error = 0;

		// Signed overflow of the mask for Bits == 31 (63) and shifts by the full width.
		Error += glm::bitfieldInsert(0, -1, 0, 31) == 0x7fffffff ? 0 : 1;
		Error += glm::bitfieldInsert(-1, 0, 0, 31) == std::numeric_limits<int>::min() ? 0 : 1;
		Error += glm::bitfieldInsert(0x1234, -1, 32, 0) == 0x1234 ? 0 : 1;
		Error += glm::bitfieldInsert(glm::int64(0), glm::int64(-1), 0, 63) == std::numeric_limits<glm::int64>::max() ? 0 : 1;
		Error += glm::bitfieldInsert(glm::int64(0x1234), glm::int64(-1), 64, 0) == 0x1234 ? 0 : 1;
		Error += glm::bitfieldInsert(glm::uint64(0), glm::uint64(~0ull), 8, 40) == 0xffffffffff00ull ? 0 : 1;

		// Negative operands of the signed types.
		Error += glm::bitfieldInsert(-1, 0, 4, 8) == static_cast<int>(0xfffff00f) ? 0 : 1;
		Error += glm::bitfieldInsert(0, -1, 4, 8) == 0xff0 ? 0 : 1;

		glm::uvec4 const ResultU = glm::bitfieldInsert(glm::uvec4(0u), glm::uvec4(0xffffffffu), 4, 8);
		Error += glm::all(glm::equal(ResultU, glm::uvec4(0xff0u))) ? 0 : 1;
		glm::ivec4 const ResultI = glm::bitfieldInsert(glm::ivec4(-1), glm::ivec4(0), 31, 1);
		Error += glm::all(glm::equal(ResultI, glm::ivec4(0x7fffffff))) ? 0 : 1;

		return Error;
	}

	static int test()
	{
		int Error = 0;

		Error += test_fixed();
		Error += test_all_fields();

		return Error;
	}
}//namespace bitfieldInsert

namespace findMSB
{
	template<typename genIUType>
	static int test_values(genIUType const Value)
	{
		return glm::findMSB(Value) == reference::findMSB(Value) ? 0 : 1;
	}

	static int test_negative()
	{
		int Error = 0;

		// "For negative integers, the result will be the bit number of the most significant bit set to 0.
		// For a value of zero or negative one, -1 will be returned."
		Error += glm::findMSB(-1) == -1 ? 0 : 1;
		Error += glm::findMSB(-2) == 0 ? 0 : 1;
		Error += glm::findMSB(-3) == 1 ? 0 : 1;
		Error += glm::findMSB(-256) == 7 ? 0 : 1;
		Error += glm::findMSB(std::numeric_limits<int>::min()) == 30 ? 0 : 1;
		Error += glm::findMSB(std::numeric_limits<int>::min() + 1) == 30 ? 0 : 1;
		Error += glm::findMSB(0) == -1 ? 0 : 1;
		Error += glm::findMSB(1) == 0 ? 0 : 1;
		Error += glm::findMSB(std::numeric_limits<int>::max()) == 30 ? 0 : 1;

		Error += glm::findMSB(glm::int64(-1)) == -1 ? 0 : 1;
		Error += glm::findMSB(glm::int64(-2)) == 0 ? 0 : 1;
		Error += glm::findMSB(glm::int64(-(glm::int64(1) << 40))) == 39 ? 0 : 1;
		Error += glm::findMSB(std::numeric_limits<glm::int64>::min()) == 62 ? 0 : 1;
		Error += glm::findMSB(std::numeric_limits<glm::int64>::max()) == 62 ? 0 : 1;

		glm::ivec4 const Result = glm::findMSB(glm::ivec4(-1, -2, 0, 5));
		Error += glm::all(glm::equal(Result, glm::ivec4(-1, 0, -1, 2))) ? 0 : 1;

		return Error;
	}

	static int test_reference()
	{
		int Error = 0;

		for(int Shift = 0; Shift < 32; ++Shift)
		{
			glm::uint32 const Bit = glm::uint32(1) << Shift;
			glm::uint32 const Values[] = {Bit, Bit - 1, Bit + 1, ~Bit, ~Bit + 1, ~(Bit - 1)};
			for(std::size_t i = 0; i < sizeof(Values) / sizeof(Values[0]); ++i)
			{
				Error += test_values<glm::uint32>(Values[i]);
				Error += test_values<glm::int32>(static_cast<glm::int32>(Values[i]));
				Error += glm::findMSB(glm::ivec4(static_cast<glm::int32>(Values[i]))).x == reference::findMSB(static_cast<glm::int32>(Values[i])) ? 0 : 1;
				Error += glm::findMSB(glm::uvec4(Values[i])).x == reference::findMSB(Values[i]) ? 0 : 1;
			}
		}

		for(int Shift = 0; Shift < 64; ++Shift)
		{
			glm::uint64 const Bit = glm::uint64(1) << Shift;
			glm::uint64 const Values[] = {Bit, Bit - 1, Bit + 1, ~Bit, ~Bit + 1, ~(Bit - 1)};
			for(std::size_t i = 0; i < sizeof(Values) / sizeof(Values[0]); ++i)
			{
				Error += test_values<glm::uint64>(Values[i]);
				Error += test_values<glm::int64>(static_cast<glm::int64>(Values[i]));
			}
		}

		return Error;
	}

	static int test()
	{
		int Error = 0;

		Error += test_negative();
		Error += test_reference();

		return Error;
	}
}//namespace findMSB

int main()
{
	int Error = 0;

	Error += bitfieldExtract::test();
	Error += bitfieldInsert::test();
	Error += findMSB::test();

	return Error;
}

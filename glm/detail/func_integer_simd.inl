#include "../simd/integer.h"

#if GLM_ARCH & GLM_ARCH_SSE2_BIT

namespace glm{
namespace detail
{
	template<qualifier Q>
	struct compute_bitfieldReverseStep<4, uint, Q, true, true>
	{
		GLM_FUNC_QUALIFIER static vec<4, uint, Q> call(vec<4, uint, Q> const& v, uint Mask, uint Shift)
		{
			__m128i const set0 = v.data;

			__m128i const set1 = _mm_set1_epi32(static_cast<int>(Mask));
			__m128i const and1 = _mm_and_si128(set0, set1);
			__m128i const sft1 = _mm_slli_epi32(and1, static_cast<int>(Shift));

			__m128i const set2 = _mm_andnot_si128(set0, _mm_set1_epi32(-1));
			__m128i const and2 = _mm_and_si128(set0, set2);
			__m128i const sft2 = _mm_srai_epi32(and2, static_cast<int>(Shift));

			__m128i const or0 = _mm_or_si128(sft1, sft2);

			return or0;
		}
	};

	template<qualifier Q>
	struct compute_bitfieldBitCountStep<4, uint, Q, true, true>
	{
		GLM_FUNC_QUALIFIER static vec<4, uint, Q> call(vec<4, uint, Q> const& v, uint Mask, uint Shift)
		{
			__m128i const set0 = v.data;

			__m128i const set1 = _mm_set1_epi32(static_cast<int>(Mask));
			__m128i const and0 = _mm_and_si128(set0, set1);
			__m128i const sft0 = _mm_slli_epi32(set0, static_cast<int>(Shift));
			__m128i const and1 = _mm_and_si128(sft0, set1);
			__m128i const add0 = _mm_add_epi32(and0, and1);

			return add0;
		}
	};
}//namespace detail

#	if GLM_ARCH & GLM_ARCH_AVX_BIT
	template<>
	GLM_FUNC_QUALIFIER int bitCount(uint x)
	{
		return _mm_popcnt_u32(x);
	}

#	if(GLM_MODEL == GLM_MODEL_64)
	template<>
	GLM_FUNC_QUALIFIER int bitCount(detail::uint64 x)
	{
		return static_cast<int>(_mm_popcnt_u64(x));
	}
#	endif//GLM_MODEL
#	endif//GLM_ARCH

}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SSE2_BIT

#if GLM_ARCH & GLM_ARCH_NEON_BIT

namespace glm{
namespace detail
{
#	if GLM_CONFIG_ALIGNED_GENTYPES == GLM_ENABLE
	template<typename T, qualifier Q>
	GLM_FUNC_QUALIFIER vec<4, int, Q> neon_bitCount4(vec<4, T, Q> const& v)
	{
		uint8x16_t const bytes = vreinterpretq_u8_u32(v.data);
		uint16x8_t const sum16 = vpaddlq_u8(vcntq_u8(bytes));
		vec<4, int, Q> Result;
		Result.data = vreinterpretq_s32_u32(vpaddlq_u16(sum16));
		return Result;
	}

	template<typename T, qualifier Q>
	GLM_FUNC_QUALIFIER vec<4, int, Q> neon_bitCount4_s32(vec<4, T, Q> const& v)
	{
		uint8x16_t const bytes = vreinterpretq_u8_s32(v.data);
		uint16x8_t const sum16 = vpaddlq_u8(vcntq_u8(bytes));
		vec<4, int, Q> Result;
		Result.data = vreinterpretq_s32_u32(vpaddlq_u16(sum16));
		return Result;
	}

#	if GLM_ARCH & GLM_ARCH_ARMV8_BIT
	template<qualifier Q>
	GLM_FUNC_QUALIFIER vec<4, uint, Q> neon_bitfieldReverse4_u32(vec<4, uint, Q> const& v)
	{
		uint8x16_t const bytes = vreinterpretq_u8_u32(v.data);
		vec<4, uint, Q> Result;
		Result.data = vreinterpretq_u32_u8(vrev32q_u8(vrbitq_u8(bytes)));
		return Result;
	}
#	endif

	template<>
	struct compute_findMSB_vec<4, uint, aligned_highp, 32>
	{
		GLM_FUNC_QUALIFIER static vec<4, int, aligned_highp> call(vec<4, uint, aligned_highp> const& v)
		{
			vec<4, int, aligned_highp> Result;
			Result.data = vsubq_s32(vdupq_n_s32(31), vreinterpretq_s32_u32(vclzq_u32(v.data)));
			return Result;
		}
	};

	template<>
	struct compute_findMSB_vec<4, uint, aligned_mediump, 32>
	{
		GLM_FUNC_QUALIFIER static vec<4, int, aligned_mediump> call(vec<4, uint, aligned_mediump> const& v)
		{
			vec<4, int, aligned_mediump> Result;
			Result.data = vsubq_s32(vdupq_n_s32(31), vreinterpretq_s32_u32(vclzq_u32(v.data)));
			return Result;
		}
	};

	template<>
	struct compute_findMSB_vec<4, uint, aligned_lowp, 32>
	{
		GLM_FUNC_QUALIFIER static vec<4, int, aligned_lowp> call(vec<4, uint, aligned_lowp> const& v)
		{
			vec<4, int, aligned_lowp> Result;
			Result.data = vsubq_s32(vdupq_n_s32(31), vreinterpretq_s32_u32(vclzq_u32(v.data)));
			return Result;
		}
	};

	template<>
	struct compute_findMSB_vec<4, int, aligned_highp, 32>
	{
		GLM_FUNC_QUALIFIER static vec<4, int, aligned_highp> call(vec<4, int, aligned_highp> const& v)
		{
			vec<4, int, aligned_highp> Result;
			Result.data = vsubq_s32(vdupq_n_s32(31), vreinterpretq_s32_u32(vclzq_u32(vreinterpretq_u32_s32(v.data))));
			return Result;
		}
	};

	template<>
	struct compute_findMSB_vec<4, int, aligned_mediump, 32>
	{
		GLM_FUNC_QUALIFIER static vec<4, int, aligned_mediump> call(vec<4, int, aligned_mediump> const& v)
		{
			vec<4, int, aligned_mediump> Result;
			Result.data = vsubq_s32(vdupq_n_s32(31), vreinterpretq_s32_u32(vclzq_u32(vreinterpretq_u32_s32(v.data))));
			return Result;
		}
	};

	template<>
	struct compute_findMSB_vec<4, int, aligned_lowp, 32>
	{
		GLM_FUNC_QUALIFIER static vec<4, int, aligned_lowp> call(vec<4, int, aligned_lowp> const& v)
		{
			vec<4, int, aligned_lowp> Result;
			Result.data = vsubq_s32(vdupq_n_s32(31), vreinterpretq_s32_u32(vclzq_u32(vreinterpretq_u32_s32(v.data))));
			return Result;
		}
	};
#	endif
}//namespace detail

#	if GLM_CONFIG_ALIGNED_GENTYPES == GLM_ENABLE
	template<>
	GLM_FUNC_QUALIFIER vec<4, int, aligned_highp> bitCount<4, uint, aligned_highp>(vec<4, uint, aligned_highp> const& v)
	{
		return detail::neon_bitCount4(v);
	}

	template<>
	GLM_FUNC_QUALIFIER vec<4, int, aligned_mediump> bitCount<4, uint, aligned_mediump>(vec<4, uint, aligned_mediump> const& v)
	{
		return detail::neon_bitCount4(v);
	}

	template<>
	GLM_FUNC_QUALIFIER vec<4, int, aligned_lowp> bitCount<4, uint, aligned_lowp>(vec<4, uint, aligned_lowp> const& v)
	{
		return detail::neon_bitCount4(v);
	}

	template<>
	GLM_FUNC_QUALIFIER vec<4, int, aligned_highp> bitCount<4, int, aligned_highp>(vec<4, int, aligned_highp> const& v)
	{
		return detail::neon_bitCount4_s32(v);
	}

	template<>
	GLM_FUNC_QUALIFIER vec<4, int, aligned_mediump> bitCount<4, int, aligned_mediump>(vec<4, int, aligned_mediump> const& v)
	{
		return detail::neon_bitCount4_s32(v);
	}

	template<>
	GLM_FUNC_QUALIFIER vec<4, int, aligned_lowp> bitCount<4, int, aligned_lowp>(vec<4, int, aligned_lowp> const& v)
	{
		return detail::neon_bitCount4_s32(v);
	}

#	if GLM_ARCH & GLM_ARCH_ARMV8_BIT
	template<>
	GLM_FUNC_QUALIFIER vec<4, uint, aligned_highp> bitfieldReverse<4, uint, aligned_highp>(vec<4, uint, aligned_highp> const& v)
	{
		return detail::neon_bitfieldReverse4_u32(v);
	}

	template<>
	GLM_FUNC_QUALIFIER vec<4, uint, aligned_mediump> bitfieldReverse<4, uint, aligned_mediump>(vec<4, uint, aligned_mediump> const& v)
	{
		return detail::neon_bitfieldReverse4_u32(v);
	}

	template<>
	GLM_FUNC_QUALIFIER vec<4, uint, aligned_lowp> bitfieldReverse<4, uint, aligned_lowp>(vec<4, uint, aligned_lowp> const& v)
	{
		return detail::neon_bitfieldReverse4_u32(v);
	}
#	endif
#	endif
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_NEON_BIT

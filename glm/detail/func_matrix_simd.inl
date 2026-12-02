#if GLM_ARCH & GLM_ARCH_SSE2_BIT

#include "type_mat4x4.hpp"
#include "../geometric.hpp"
#include "../simd/matrix.h"
#include <cstring>

namespace glm{
namespace detail
{
#	if GLM_CONFIG_ALIGNED_GENTYPES == GLM_ENABLE
	template<qualifier Q>
	struct compute_matrixCompMult<4, 4, float, Q, true>
	{
		static_assert(detail::is_aligned<Q>::value, "Specialization requires aligned");

		GLM_FUNC_QUALIFIER static mat<4, 4, float, Q> call(mat<4, 4, float, Q> const& x, mat<4, 4, float, Q> const& y)
		{
			mat<4, 4, float, Q> Result;
			glm_mat4_matrixCompMult(
			        &x[0].data,
			        &y[0].data,
			        &Result[0].data);
			return Result;
		}
	};
#	endif

	template<qualifier Q>
	struct compute_transpose<4, 4, float, Q, true>
	{
		GLM_FUNC_QUALIFIER static mat<4, 4, float, Q> call(mat<4, 4, float, Q> const& m)
		{
			mat<4, 4, float, Q> Result;
			glm_mat4_transpose(&m[0].data, &Result[0].data);
			return Result;
		}
	};

	template<qualifier Q>
	struct compute_transpose<3, 3, float, Q, true>
	{
		GLM_FUNC_QUALIFIER static mat<3, 3, float, Q> call(mat<3, 3, float, Q> const& m)
		{
			mat<3, 3, float, Q> Result;
			glm_mat3_transpose(&m[0].data, &Result[0].data);
			return Result;
		}
	};

	template<qualifier Q>
	struct compute_determinant<4, 4, float, Q, true>
	{
		GLM_FUNC_QUALIFIER static float call(mat<4, 4, float, Q> const& m)
		{
			return _mm_cvtss_f32(glm_mat4_determinant(&m[0].data));
		}
	};

	template<qualifier Q>
	struct compute_inverse<4, 4, float, Q, true>
	{
		GLM_FUNC_QUALIFIER static mat<4, 4, float, Q> call(mat<4, 4, float, Q> const& m)
		{
			mat<4, 4, float, Q> Result;
			glm_mat4_inverse(&m[0].data, &Result[0].data);
			return Result;
		}
	};
}//namespace detail

#	if GLM_CONFIG_ALIGNED_GENTYPES == GLM_ENABLE
	template<>
	GLM_FUNC_QUALIFIER mat<4, 4, float, aligned_lowp> outerProduct<4, 4, float, aligned_lowp>(vec<4, float, aligned_lowp> const& c, vec<4, float, aligned_lowp> const& r)
	{
		__m128 NativeResult[4];
		glm_mat4_outerProduct(c.data, r.data, NativeResult);
		mat<4, 4, float, aligned_lowp> Result;
		std::memcpy(&Result[0], &NativeResult[0], sizeof(Result));
		return Result;
	}

	template<>
	GLM_FUNC_QUALIFIER mat<4, 4, float, aligned_mediump> outerProduct<4, 4, float, aligned_mediump>(vec<4, float, aligned_mediump> const& c, vec<4, float, aligned_mediump> const& r)
	{
		__m128 NativeResult[4];
		glm_mat4_outerProduct(c.data, r.data, NativeResult);
		mat<4, 4, float, aligned_mediump> Result;
		std::memcpy(&Result[0], &NativeResult[0], sizeof(Result));
		return Result;
	}

	template<>
	GLM_FUNC_QUALIFIER mat<4, 4, float, aligned_highp> outerProduct<4, 4, float, aligned_highp>(vec<4, float, aligned_highp> const& c, vec<4, float, aligned_highp> const& r)
	{
		__m128 NativeResult[4];
		glm_mat4_outerProduct(c.data, r.data, NativeResult);
		mat<4, 4, float, aligned_highp> Result;
		std::memcpy(&Result[0], &NativeResult[0], sizeof(Result));
		return Result;
	}
#	endif
}//namespace glm

#elif GLM_ARCH & GLM_ARCH_NEON_BIT

namespace glm {
#if GLM_LANG & GLM_LANG_CXX11_FLAG
	template <qualifier Q>
	GLM_FUNC_QUALIFIER
	typename std::enable_if<detail::is_aligned<Q>::value, mat<4, 4, float, Q>>::type
	operator*(mat<4, 4, float, Q> const & m1, mat<4, 4, float, Q> const & m2)
	{
		auto MulRow = [&](int l) {
			float32x4_t const SrcA = m2[l].data;

			float32x4_t r = neon::mul_lane(m1[0].data, SrcA, 0);
			r = neon::madd_lane(r, m1[1].data, SrcA, 1);
			r = neon::madd_lane(r, m1[2].data, SrcA, 2);
			r = neon::madd_lane(r, m1[3].data, SrcA, 3);

			return r;
		};

		mat<4, 4, float, Q> Result;
		Result[0].data = MulRow(0);
		Result[1].data = MulRow(1);
		Result[2].data = MulRow(2);
		Result[3].data = MulRow(3);

		return Result;
	}

#if GLM_ARCH & GLM_ARCH_ARMV8_BIT
	template <qualifier Q>
	GLM_FUNC_QUALIFIER
	typename std::enable_if<detail::is_aligned<Q>::value, vec<4, float, Q>>::type
	operator*(vec<4, float, Q> const & v, mat<4, 4, float, Q> const & m)
	{
		float32x4_t const p0 = vmulq_f32(m[0].data, v.data);
		float32x4_t const p1 = vmulq_f32(m[1].data, v.data);
		float32x4_t const p2 = vmulq_f32(m[2].data, v.data);
		float32x4_t const p3 = vmulq_f32(m[3].data, v.data);

		vec<4, float, Q> Result;
		Result.data = vpaddq_f32(vpaddq_f32(p0, p1), vpaddq_f32(p2, p3));
		return Result;
	}
#endif
#endif // CXX11

namespace detail
{
#if GLM_ARCH & GLM_ARCH_ARMV8_BIT
	template<qualifier Q>
	struct compute_transpose<4, 4, float, Q, true>
	{
		GLM_FUNC_QUALIFIER static mat<4, 4, float, Q> call(mat<4, 4, float, Q> const& m)
		{
			float32x4_t const t0 = vtrn1q_f32(m[0].data, m[1].data);
			float32x4_t const t1 = vtrn2q_f32(m[0].data, m[1].data);
			float32x4_t const t2 = vtrn1q_f32(m[2].data, m[3].data);
			float32x4_t const t3 = vtrn2q_f32(m[2].data, m[3].data);

			mat<4, 4, float, Q> Result;
			Result[0].data = vcombine_f32(vget_low_f32(t0), vget_low_f32(t2));
			Result[1].data = vcombine_f32(vget_low_f32(t1), vget_low_f32(t3));
			Result[2].data = vcombine_f32(vget_high_f32(t0), vget_high_f32(t2));
			Result[3].data = vcombine_f32(vget_high_f32(t1), vget_high_f32(t3));
			return Result;
		}
	};

	template<qualifier Q>
	struct compute_inverse<4, 4, float, Q, true>
	{
		GLM_FUNC_QUALIFIER static mat<4, 4, float, Q> call(mat<4, 4, float, Q> const& m)
		{
			// Transpose columns into rows R0..R3 so adjugate rows yield columns of M^-1 directly.
			float32x4_t const t0 = vtrn1q_f32(m[0].data, m[1].data);
			float32x4_t const t1 = vtrn2q_f32(m[0].data, m[1].data);
			float32x4_t const t2 = vtrn1q_f32(m[2].data, m[3].data);
			float32x4_t const t3 = vtrn2q_f32(m[2].data, m[3].data);

			float32x4_t const R0 = vcombine_f32(vget_low_f32(t0), vget_low_f32(t2));
			float32x4_t const R1 = vcombine_f32(vget_low_f32(t1), vget_low_f32(t3));
			float32x4_t const R2 = vcombine_f32(vget_high_f32(t0), vget_high_f32(t2));
			float32x4_t const R3 = vcombine_f32(vget_high_f32(t1), vget_high_f32(t3));

			// Pair-swapped rows S_i = [m1i, m0i, m3i, m2i]
			float32x4_t const S0 = vrev64q_f32(R0);
			float32x4_t const S1 = vrev64q_f32(R1);
			float32x4_t const S2 = vrev64q_f32(R2);
			float32x4_t const S3 = vrev64q_f32(R3);

			// 6 signed 2x2 minor vectors: d_k = [+s_k, -s_k, +c_k, -c_k], C_k = [+c_k, -c_k, +s_k, -s_k]
			float32x4_t const d0 = vfmsq_f32(vmulq_f32(R0, S1), R1, S0);
			float32x4_t const d1 = vfmsq_f32(vmulq_f32(R0, S2), R2, S0);
			float32x4_t const d2 = vfmsq_f32(vmulq_f32(R0, S3), R3, S0);
			float32x4_t const d3 = vfmsq_f32(vmulq_f32(R1, S2), R2, S1);
			float32x4_t const d4 = vfmsq_f32(vmulq_f32(R1, S3), R3, S1);
			float32x4_t const d5 = vfmsq_f32(vmulq_f32(R2, S3), R3, S2);

			float32x4_t const C0 = vextq_f32(d0, d0, 2);
			float32x4_t const C1 = vextq_f32(d1, d1, 2);
			float32x4_t const C2 = vextq_f32(d2, d2, 2);
			float32x4_t const C3 = vextq_f32(d3, d3, 2);
			float32x4_t const C4 = vextq_f32(d4, d4, 2);
			float32x4_t const C5 = vextq_f32(d5, d5, 2);

			// Adjugate columns (all 4 completely independent)
			float32x4_t const inv0 = vfmaq_f32(vfmsq_f32(vmulq_f32(S1, C5), S2, C4), S3, C3);
			float32x4_t const inv1 = vfmsq_f32(vfmsq_f32(vmulq_f32(S2, C2), S0, C5), S3, C1);
			float32x4_t const inv2 = vfmaq_f32(vfmsq_f32(vmulq_f32(S0, C4), S1, C2), S3, C0);
			float32x4_t const inv3 = vfmsq_f32(vfmsq_f32(vmulq_f32(S1, C1), S0, C3), S2, C0);

			float const det = vaddvq_f32(vmulq_f32(R0, inv0));
			float const rdet = 1.0f / det;

			mat<4, 4, float, Q> r;
			r[0].data = vmulq_n_f32(inv0, rdet);
			r[1].data = vmulq_n_f32(inv1, rdet);
			r[2].data = vmulq_n_f32(inv2, rdet);
			r[3].data = vmulq_n_f32(inv3, rdet);
			return r;
		}
	};
#else
	template<qualifier Q>
	struct compute_inverse<4, 4, float, Q, true>
	{
		GLM_FUNC_QUALIFIER static mat<4, 4, float, Q> call(mat<4, 4, float, Q> const& m)
		{
			float32x4_t const& m0 = m[0].data;
			float32x4_t const& m1 = m[1].data;
			float32x4_t const& m2 = m[2].data;
			float32x4_t const& m3 = m[3].data;

			float32x4_t Fac0;
			{
				float32x4_t w0 = vcombine_f32(neon::dup_lane(m2, 2), neon::dup_lane(m1, 2));
				float32x4_t w1 = neon::copy_lane(neon::dupq_lane(m3, 3), 3, m2, 3);
				float32x4_t w2 = neon::copy_lane(neon::dupq_lane(m3, 2), 3, m2, 2);
				float32x4_t w3 = vcombine_f32(neon::dup_lane(m2, 3), neon::dup_lane(m1, 3));
				Fac0 = vsubq_f32(vmulq_f32(w0, w1), vmulq_f32(w2, w3));
			}

			float32x4_t Fac1;
			{
				float32x4_t w0 = vcombine_f32(neon::dup_lane(m2, 1), neon::dup_lane(m1, 1));
				float32x4_t w1 = neon::copy_lane(neon::dupq_lane(m3, 3), 3, m2, 3);
				float32x4_t w2 = neon::copy_lane(neon::dupq_lane(m3, 1), 3, m2, 1);
				float32x4_t w3 = vcombine_f32(neon::dup_lane(m2, 3), neon::dup_lane(m1, 3));
				Fac1 = vsubq_f32(vmulq_f32(w0, w1), vmulq_f32(w2, w3));
			}

			float32x4_t Fac2;
			{
				float32x4_t w0 = vcombine_f32(neon::dup_lane(m2, 1), neon::dup_lane(m1, 1));
				float32x4_t w1 = neon::copy_lane(neon::dupq_lane(m3, 2), 3, m2, 2);
				float32x4_t w2 = neon::copy_lane(neon::dupq_lane(m3, 1), 3, m2, 1);
				float32x4_t w3 = vcombine_f32(neon::dup_lane(m2, 2), neon::dup_lane(m1, 2));
				Fac2 = vsubq_f32(vmulq_f32(w0, w1), vmulq_f32(w2, w3));
			}

			float32x4_t Fac3;
			{
				float32x4_t w0 = vcombine_f32(neon::dup_lane(m2, 0), neon::dup_lane(m1, 0));
				float32x4_t w1 = neon::copy_lane(neon::dupq_lane(m3, 3), 3, m2, 3);
				float32x4_t w2 = neon::copy_lane(neon::dupq_lane(m3, 0), 3, m2, 0);
				float32x4_t w3 = vcombine_f32(neon::dup_lane(m2, 3), neon::dup_lane(m1, 3));
				Fac3 = vsubq_f32(vmulq_f32(w0, w1), vmulq_f32(w2, w3));
			}

			float32x4_t Fac4;
			{
				float32x4_t w0 = vcombine_f32(neon::dup_lane(m2, 0), neon::dup_lane(m1, 0));
				float32x4_t w1 = neon::copy_lane(neon::dupq_lane(m3, 2), 3, m2, 2);
				float32x4_t w2 = neon::copy_lane(neon::dupq_lane(m3, 0), 3, m2, 0);
				float32x4_t w3 = vcombine_f32(neon::dup_lane(m2, 2), neon::dup_lane(m1, 2));
				Fac4 = vsubq_f32(vmulq_f32(w0, w1), vmulq_f32(w2, w3));
			}

			float32x4_t Fac5;
			{
				float32x4_t w0 = vcombine_f32(neon::dup_lane(m2, 0), neon::dup_lane(m1, 0));
				float32x4_t w1 = neon::copy_lane(neon::dupq_lane(m3, 1), 3, m2, 1);
				float32x4_t w2 = neon::copy_lane(neon::dupq_lane(m3, 0), 3, m2, 0);
				float32x4_t w3 = vcombine_f32(neon::dup_lane(m2, 1), neon::dup_lane(m1, 1));
				Fac5 = vsubq_f32(vmulq_f32(w0, w1), vmulq_f32(w2, w3));
			}

			float32x4_t Vec0 = neon::copy_lane(neon::dupq_lane(m0, 0), 0, m1, 0);
			float32x4_t Vec1 = neon::copy_lane(neon::dupq_lane(m0, 1), 0, m1, 1);
			float32x4_t Vec2 = neon::copy_lane(neon::dupq_lane(m0, 2), 0, m1, 2);
			float32x4_t Vec3 = neon::copy_lane(neon::dupq_lane(m0, 3), 0, m1, 3);

			float32x4_t Inv0 = vaddq_f32(vsubq_f32(vmulq_f32(Vec1, Fac0), vmulq_f32(Vec2, Fac1)), vmulq_f32(Vec3, Fac2));
			float32x4_t Inv1 = vaddq_f32(vsubq_f32(vmulq_f32(Vec0, Fac0), vmulq_f32(Vec2, Fac3)), vmulq_f32(Vec3, Fac4));
			float32x4_t Inv2 = vaddq_f32(vsubq_f32(vmulq_f32(Vec0, Fac1), vmulq_f32(Vec1, Fac3)), vmulq_f32(Vec3, Fac5));
			float32x4_t Inv3 = vaddq_f32(vsubq_f32(vmulq_f32(Vec0, Fac2), vmulq_f32(Vec1, Fac4)), vmulq_f32(Vec2, Fac5));

			static const float kSignA[4] = { -1.0f, +1.0f, -1.0f, +1.0f };
			static const float kSignB[4] = { +1.0f, -1.0f, +1.0f, -1.0f };
			float32x4_t const SignA = vld1q_f32(kSignA);
			float32x4_t const SignB = vld1q_f32(kSignB);

			float32x4_t r0 = vmulq_f32(SignA, Inv0);
			float32x4_t r1 = vmulq_f32(SignB, Inv1);
			float32x4_t r2 = vmulq_f32(SignA, Inv2);
			float32x4_t r3 = vmulq_f32(SignB, Inv3);

			float32x4_t det = neon::mul_lane(r0, m0, 0);
			det = neon::madd_lane(det, r1, m0, 1);
			det = neon::madd_lane(det, r2, m0, 2);
			det = neon::madd_lane(det, r3, m0, 3);

			float32x4_t rdet = vdupq_n_f32(1.0f / vgetq_lane_f32(det, 0));

			mat<4, 4, float, Q> r;
			r[0].data = vmulq_f32(r0, rdet);
			r[1].data = vmulq_f32(r1, rdet);
			r[2].data = vmulq_f32(r2, rdet);
			r[3].data = vmulq_f32(r3, rdet);
			return r;
		}
	};
#endif
}//namespace detail
}//namespace glm
#endif

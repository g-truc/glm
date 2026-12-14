#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtx/fast_exponential.hpp>
#include <cmath>
#include <limits>

static int test_fastPow_int()
{
	int Error = 0;

	// Positive and zero exponents
	Error += glm::fastPow(2.0f, 0) == 1.0f ? 0 : 1;
	Error += glm::fastPow(0.0f, 0) == 1.0f ? 0 : 1;
	Error += glm::fastPow(2.0f, 1) == 2.0f ? 0 : 1;
	Error += glm::fastPow(2.0f, 10) == 1024.0f ? 0 : 1;
	Error += glm::fastPow(-3.0, 3) == -27.0 ? 0 : 1;

	// Negative exponents (previously returned 1 for every y < 0)
	Error += glm::fastPow(2.0f, -1) == 0.5f ? 0 : 1;
	Error += glm::fastPow(2.0f, -3) == 0.125f ? 0 : 1;
	Error += glm::fastPow(-2.0f, -3) == -0.125f ? 0 : 1;
	Error += glm::fastPow(4.0, -2) == 0.0625 ? 0 : 1;
	Error += std::isinf(glm::fastPow(0.0f, -1)) && glm::fastPow(0.0f, -1) > 0.0f ? 0 : 1;

	// INT_MIN edge case (must not trigger signed-overflow UB or hang)
	int const min_int = std::numeric_limits<int>::min();
	Error += glm::fastPow(1.0f, min_int) == 1.0f ? 0 : 1;
	Error += glm::fastPow(-1.0f, min_int) == 1.0f ? 0 : 1;
	Error += glm::fastPow(2.0f, min_int) == 0.0f ? 0 : 1;

	// Vector overload
	glm::vec3 const v = glm::fastPow(glm::vec3(2.0f, 4.0f, 2.0f), glm::ivec3(-1, -2, 3));
	Error += v.x == 0.5f ? 0 : 1;
	Error += v.y == 0.0625f ? 0 : 1;
	Error += v.z == 8.0f ? 0 : 1;

	return Error;
}

int main()
{
	int Error = 0;

	Error += test_fastPow_int();

	return Error;
}

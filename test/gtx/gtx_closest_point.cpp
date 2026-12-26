#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/closest_point.hpp>

int main()
{
	int Error(0);

	glm::vec2 const A(1, 2);
	glm::vec3 const B(1, 2, 3);
	Error += glm::closestPointOnLine(glm::vec2(5, 6), A, A) == A ? 0 : 1;
	Error += glm::closestPointOnLine(glm::vec3(5, 6, 7), B, B) == B ? 0 : 1;
	Error += glm::closestPointOnLine(glm::vec2(5, 6), A, glm::vec2(9, 2)) == glm::vec2(5, 2) ? 0 : 1;
	Error += glm::closestPointOnLine(glm::vec3(5, 6, 7), B, glm::vec3(9, 2, 3)) == glm::vec3(5, 2, 3) ? 0 : 1;

	return Error;
}

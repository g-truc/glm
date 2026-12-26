#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_decompose.hpp>

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_relational.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/scalar_constants.hpp>

static int test_identity() {
	int Error = 0;

	glm::mat4 Matrix(1);

	glm::vec3 Scale;
	glm::quat Orientation;
	glm::vec3 Translation;
	glm::vec3 Skew(1);
	glm::vec4 Perspective(1);

	glm::decompose(Matrix, Scale, Orientation, Translation, Skew, Perspective);

	glm::mat4 Out = glm::recompose(Scale, Orientation, Translation, Skew, Perspective);

	Error += glm::all(glm::equal(Matrix, Out, glm::epsilon<float>())) ? 0 : 1;

	return Error;
}

static int test_scale_translate() {
	int Error = 0;

	glm::vec3 const T(2.0f);
	glm::vec3 const S(2.0f);

	glm::mat4 Matrix = glm::translate(glm::scale(glm::mat4(1), S), T);

	glm::vec3 Scale(2);
	glm::quat Orientation;
	glm::vec3 Translation(2);
	glm::vec3 Skew(1);
	glm::vec4 Perspective(1);

	glm::decompose(Matrix, Scale, Orientation, Translation, Skew, Perspective);

	glm::mat4 Out = glm::recompose(Scale, Orientation, Translation, Skew, Perspective);

	Error += glm::all(glm::equal(Matrix, Out, glm::epsilon<float>())) ? 0 : 1;

	return Error;
}

template<typename T, glm::qualifier Q>
static int test_homogeneous_scale(glm::mat<4, 4, T, Q> const& Matrix)
{
	glm::vec<3, T, Q> Scale, Translation, Skew;
	glm::qua<T, Q> Orientation;
	glm::vec<4, T, Q> Perspective;

	if(!glm::decompose(Matrix, Scale, Orientation, Translation, Skew, Perspective))
		return 1;

	glm::mat<4, 4, T, Q> const Out = glm::recompose(Scale, Orientation, Translation, Skew, Perspective);
	return glm::all(glm::equal(Matrix, Out, glm::epsilon<T>() * T(10))) ? 0 : 1;
}

int main()
{
	int Error = 0;

	Error += test_identity();
	Error += test_scale_translate();

	glm::mat4 const Projection = glm::perspective(glm::radians(45.0f), 1.0f, 0.1f, 100.0f);
	glm::mat4 const Translation = glm::translate(glm::mat4(1), glm::vec3(0.0f, 0.0f, -5.0f));
	Error += test_homogeneous_scale(Projection * Translation);
	Error += test_homogeneous_scale(glm::dmat4(Translation) * -2.0);

	return Error;
}

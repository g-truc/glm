#include <glm/gtc/color_space.hpp>

int main()
{
	glm::vec4 const Color(0.25f, 0.5f, 0.75f, 0.375f);
	glm::vec4 const Encoded = glm::convertLinearToSRGB(Color);
	glm::vec4 const Decoded = glm::convertSRGBToLinear(Color);

	int Error = 0;
	Error += Encoded.r > Color.r && Encoded.a == Color.a ? 0 : 1;
	Error += Decoded.r < Color.r && Decoded.a == Color.a ? 0 : 1;
	Error += glm::convertLinearToSRGB(Color, 1.8f).a == Color.a ? 0 : 1;
	Error += glm::convertSRGBToLinear(Color, 1.8f).a == Color.a ? 0 : 1;
	return Error;
}

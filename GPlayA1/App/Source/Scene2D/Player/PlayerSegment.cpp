#include "PlayerSegment.h"

PlayerSegment::PlayerSegment(glm::vec2 pos, float size, float length)
{
	vec2Position = pos;
	this->size = size;

	projection = glm::ortho(0.0f,
		CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowWidth", 800.0f),
		0.0f,
		CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowHeight", 600.0f),
		-1.0f, 1.0f);

	// Generate the VAO
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	basePlayerSprite = CImageLoader::GetInstance()->LoadTextureGetID("Image/whitecircle.png", true);

	this->length = length;

	endPos = vec2Position - 1.f;


	p2DMesh = CMeshBuilder::GenerateQuad(glm::vec4(1, 1, 1, 1), 1, 1);

}

bool PlayerSegment::Init(void) {
	return true;
}

bool PlayerSegment::Reset(void) {
	return true;
}

bool PlayerSegment::Update(const double dElapsedTime) {
	return true;
}

void PlayerSegment::PreRender(void)
{
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// Activate the shader
	CShaderManager::GetInstance()->Use(sShaderName);
}

void PlayerSegment::Render(void)
{
	//	std::cout << "PlayerSegment::Render: " << vec2Position.x << ", " << vec2Position.y << std::endl;
	iTextureID = basePlayerSprite;
	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(vec2Position + dir, 0.0f));
	model = glm::rotate(model, atan2(dir.y, dir.x), glm::vec3(0.0f, 0.0f, 1.0f));
	model = glm::scale(model, glm::vec3(size, size, 1.0f));

	CEntity2D::PreRender();
	CEntity2D::Render();
	CEntity2D::PostRender();


}

void PlayerSegment::PostRender(void)
{
	glDisable(GL_BLEND);
}

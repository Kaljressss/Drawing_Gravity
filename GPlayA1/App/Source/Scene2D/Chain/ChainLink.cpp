#include "ChainLink.h"

ChainLink::ChainLink(glm::vec2 pos, float size, float length)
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

	linkSprite = CImageLoader::GetInstance()->LoadTextureGetID("Image/chain.png", true);

	this->length = length;

	endPos = vec2Position - 1.f;


	p2DMesh = CMeshBuilder::GenerateQuad(glm::vec4(1, 1, 1, 1), 1, 1);

}

bool ChainLink::Init(void) {
	return true;
}

bool ChainLink::Reset(void) {
	return true;
}

bool ChainLink::Update(const double dElapsedTime) {
	return true;
}

void ChainLink::PreRender(void)
{
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// Activate the shader
	CShaderManager::GetInstance()->Use(sShaderName);
}

void ChainLink::Render(void)
{
	//	std::cout << "PlayerSegment::Render: " << vec2Position.x << ", " << vec2Position.y << std::endl;
	iTextureID = linkSprite;
	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(vec2Position + dir, 0.0f));
	model = glm::rotate(model, atan2(dir.y, dir.x), glm::vec3(0.0f, 0.0f, 1.0f));
	model = glm::scale(model, glm::vec3(length, size, 1.0f));

	CEntity2D::PreRender();
	CEntity2D::Render();
	CEntity2D::PostRender();


}

void ChainLink::PostRender(void)
{
	glDisable(GL_BLEND);
}
#include "PlayerBone.h"

PlayerBone::PlayerBone(float length, glm::vec2 basePos)
{
	this->length = length;
	this->vec2Position = basePos;
	boneSprite = CImageLoader::GetInstance()->LoadTextureGetID("Image/whitesquare.png", true);
	// Generate the VAO

	projection = glm::ortho(0.0f,
		CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowWidth", 800.0f),
		0.0f,
		CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowHeight", 600.0f),
		-1.0f, 1.0f);

	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	p2DMesh = CMeshBuilder::GenerateQuad(glm::vec4(1, 1, 1, 1), 1, 1);
	//vec4ColourTint = glm::vec4{ 1.f, 1.f, 1.f, 1.f };
}

void PlayerBone::PreRender() {
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// Activate the shader
	CShaderManager::GetInstance()->Use(sShaderName);
}

void PlayerBone::Render() {
	iTextureID = boneSprite;
	model = glm::mat4(1.0f);
	glm::vec2 centerOffset = dir * (length * 0.5f);
	model = glm::translate(model, glm::vec3(vec2Position + centerOffset , 0.0f));
	model = glm::rotate(model, atan2(dir.y, dir.x), glm::vec3(0.0f, 0.0f, 1.0f));
	model = glm::scale(model, glm::vec3(length, 4.f, 1.0f));

	CEntity2D::PreRender();
	CEntity2D::Render();
	CEntity2D::PostRender();

}

void PlayerBone::PostRender() {
	glDisable(GL_BLEND);
}
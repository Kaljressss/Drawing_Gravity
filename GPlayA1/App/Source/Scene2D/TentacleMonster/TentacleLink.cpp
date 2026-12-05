#include "TentacleLink.h"

void TentacleLink::SetTentacle(glm::vec2 pos, glm::vec2 pointPos)
{
	vec2Position = pos;
	glm::vec2 dir = glm::normalize(pointPos - pos);
	rotation = atan2(dir.y, dir.x);
	pointPosition = dir * length + pos;
}

void TentacleLink::FlipTentacle()
{
	SetTentacle(pointPosition, vec2Position);
}

bool TentacleLink::Init(void)
{
	projection = glm::ortho(0.0f,
		CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowWidth", 800.0f),
		0.0f,
		CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowHeight", 600.0f),
		-1.0f, 1.0f);

	// Generate the VAO
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	baseTentacleSprite = CImageLoader::GetInstance()->LoadTextureGetID("Image/blacksquare.png", true);
	endTentacleSprite = CImageLoader::GetInstance()->LoadTextureGetID("Image/bluecircle.png", true);
	attachedEndSprite = CImageLoader::GetInstance()->LoadTextureGetID("Image/redcircle.png", true);



	p2DMesh = CMeshBuilder::GenerateQuad(glm::vec4(1, 1, 1, 1), 1, 1);

	return true;
}

TentacleLink::TentacleLink(glm::vec2 position, float length, float rotation)
{
	vec2Position = position;
	this->length = length;
	this->rotation = rotation;
}

bool TentacleLink::Update(const double dElapsedTime)
{

	if (isAttached) {
		redTimer = 0.5f;
	}
	else {
		redTimer -= (float)dElapsedTime;
	}
	return true;
}

void TentacleLink::PreRender(void)
{
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// Activate the shader
	CShaderManager::GetInstance()->Use(sShaderName);
}

void TentacleLink::Render(void)
{
//	std::cout << "TentacleLink::Render: " << vec2Position.x << ", " << vec2Position.y << std::endl;
	iTextureID = baseTentacleSprite;
	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(vec2Position, 0.0f));
	model = glm::rotate(model, (rotation), glm::vec3(0.0f, 0.0f, 1.0f));
	model = glm::scale(model, glm::vec3(length * 1.1f, width, 1.0f));

	CEntity2D::PreRender();
	CEntity2D::Render();
	CEntity2D::PostRender();

	// note: currently we set the projection matrix each frame, but since the projection 
	// matrix rarely changes it's often best practice to set it outside the main loop only once.
	//CShaderManager::GetInstance()->pActiveShader->setMat4("Model", model);
	//CShaderManager::GetInstance()->pActiveShader->setMat4("Projection", projection);
	//unsigned int colourLoc = glGetUniformLocation(CShaderManager::GetInstance()->pActiveShader->ID, "ColourTint");
	//glUniform4fv(colourLoc, 1, glm::value_ptr(vec4ColourTint));

	//// bind textures on corresponding texture units
	//glActiveTexture(GL_TEXTURE0);
	//// Get the texture to be rendered
	//glBindTexture(GL_TEXTURE_2D, iTextureID);
	////CS: Render the animated sprite
	//glBindVertexArray(VAO);
	//pAnimatedSprites->Render();
	//glBindVertexArray(0);
	//glBindTexture(GL_TEXTURE_2D, 0);
}

void TentacleLink::RenderEnd(void)
{
	//TentacleLink::PreRender();
	if (redTimer > 0.f) {
		iTextureID = attachedEndSprite;
	}
	else
		iTextureID = endTentacleSprite;
	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(vec2Position, 0.0f));
	model = glm::rotate(model, (rotation), glm::vec3(0.0f, 0.0f, 1.0f));
	model = glm::scale(model, glm::vec3(length * endRenderSize, length * endRenderSize, 1.0f));

	CEntity2D::PreRender();
	CEntity2D::Render();
	CEntity2D::PostRender();
	//TentacleLink::PostRender();
}

void TentacleLink::PostRender(void)
{
	glDisable(GL_BLEND);
}
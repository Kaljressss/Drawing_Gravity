#pragma once

#include "../App/Source/Scene2D/Procedural Animations/IKLink.h"

#include "../Source/System/ImageLoader.h"

#include "../Source/RenderControl/ShaderManager.h"
#include "../Source/Primitives/MeshBuilder.h"


class PlayerBone : public IKLink {
public:
	PlayerBone(float length, glm::vec2 basePos);

	void PreRender();
	void Render();
	void PostRender();

private:
	unsigned int boneSprite;
};
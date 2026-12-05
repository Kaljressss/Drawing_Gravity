#include "IKChain.h"

std::vector<IKChain::PotentialLinks> IKChain::GetPotentialLinks(glm::vec2 endPos)
{
	std::vector<IKChain::PotentialLinks> potentialLinks;

	float length0 = links[0]->GetLength();
	float length1 = links[1]->GetLength();

	glm::vec2 diff = endPos - vec2Position;
	float dist = glm::length(diff);


	dist = glm::clamp(dist, fabs(links[0]->GetLength() - links[1]->GetLength()), links[0]->GetLength() + links[1]->GetLength());

	float cosDivergentAngle = (dist * dist + length0 * length0 - length1 * length1) / (2 * length0 * dist);
	float divAngle = acos(glm::clamp(cosDivergentAngle, -1.f, 1.f));

	float baseAngle = atan2(diff.y, diff.x);

	{
		glm::vec2 jointPos = vec2Position + length0 * glm::vec2(cos(baseAngle + divAngle), sin((baseAngle + divAngle)));
		IKLink newLink;
		newLink.SetLength(length0);
		newLink.SetLink(vec2Position, jointPos);
		IKLink newJoint;
		newJoint.SetLength(length1);
		newJoint.SetLink(newLink.GetEnd(), endPos);
		PotentialLinks links;
		links.links.push_back(newLink);
		links.links.push_back(newJoint);
		potentialLinks.push_back(links);
	}

	{
		glm::vec2 jointPos = vec2Position + length0 * glm::vec2(cos(baseAngle - divAngle), sin(baseAngle - divAngle));
		IKLink newLink;
		newLink.SetLength(length0);
		newLink.SetLink(vec2Position, jointPos);
		IKLink newJoint;
		newJoint.SetLength(length1);
		newJoint.SetLink(jointPos, endPos);
		PotentialLinks links;
		links.links.push_back(newLink);
		links.links.push_back(newJoint);
		potentialLinks.push_back(links);
	}
	//
	//float cosJointAngle = (dist * dist + length0 * length0 - length1 * length1) / (2 * length0 * length1);
	//float jointAngle = acos(glm::clamp(cosJointAngle, -1.f, 1.f));




	return potentialLinks;
}

void IKChain::SetChain(glm::vec2 joint, glm::vec2 endPos)
{
	links[0]->SetLink(vec2Position, joint);
	links[1]->SetLink(joint, endPos);
}

void IKChain::SetChain(PotentialLinks links)
{
	if (links.links.size() != this->links.size())
		return;

	for (size_t i = 0; i < this->links.size(); ++i) {
		this->links[i]->SetLink(links.links[i].vec2Position, links.links[i].GetEnd());
	}
}

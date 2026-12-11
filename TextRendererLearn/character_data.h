#pragma once

#include <glm.hpp>
#include <map>

struct Character {
	unsigned int textureID;
	glm::ivec2 Size;
	glm::ivec2 Bearing;
	unsigned int Advance;
};

struct FT_strings {

	std::map<char, Character> characters;
};
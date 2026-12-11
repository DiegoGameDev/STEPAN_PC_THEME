#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "layout_engine.h"
#include "ui_manager.h"

#include <ft2build.h>
#include FT_FREETYPE_H

#include <iostream>

LayoutEngine::LayoutEngine(UIManager* manager) {
	management = manager;

	FT_Library ft;

	if (FT_Init_FreeType(&ft)) {
		std::cout << "ERROR::FREETYPE: Count not init FreeType Library" << std::endl;
		return;
	}

	FT_Face face;

	if (FT_New_Face(ft, "fonts/Ubuntu-Regular.ttf", 0, &face)) {
		std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;
		return;
	}

	FT_Set_Pixel_Sizes(face, 0, 48);

	FT_Select_Charmap(face, FT_ENCODING_UNICODE);

	//pixel storage
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1); //disable byte-alignment restriction

	for (unsigned char c = 0; c < 128; c++) {
		//load character glyph
		if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
			std::cout << "ERROR::FREETYPE: Failed to load glyph" << std::endl;
		}

		//generate texture
		unsigned int texture = 0;
		glGenTextures(1, &texture);
		glBindTexture(GL_TEXTURE_2D, texture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, face->glyph->bitmap.width, face->glyph->bitmap.rows, 0, GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		//store character for later use
		Character character = {
			texture,
			glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
			glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
			face->glyph->advance.x
		};

		FONT_BY_ID["stos"].characters.insert(std::pair<char, Character>(c, character));

	}
	FT_Done_Face(face);
	FT_Done_FreeType(ft);
}

void LayoutEngine::convert_to_world_settings(UIelement* element) {

}

void LayoutEngine::setup() {
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void LayoutEngine::draw_elements() {
	for (auto pair : management->elements_by_id) {
		for (UIelement* element : pair.second) {



		}
	}
}

void LayoutEngine::update_transform(UIelement* element) {
	element->update_world_values();

	for (int e = 0; e < element->children.size(); e++) {
		update_transform(element->children[e]);
	}
}

bool LayoutEngine::has_child(UIelement& element) {
	if (element.children.size() > 0)
		return true;

	return false;
}
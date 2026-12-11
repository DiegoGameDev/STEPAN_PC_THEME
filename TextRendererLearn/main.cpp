#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <stdio.h>
#include <iostream>

#include <ft2build.h>
#include FT_FREETYPE_H

#include <glm.hpp>
#include <gtc/matrix_transform.hpp>
#include <gtc/type_ptr.hpp>

#include <map>

#include <string>

#include "ui_element.h"
#include "ui_manager.h"

struct OBSOLETE_Character {
	unsigned int TextureID;
	glm::ivec2 Size;
	glm::ivec2 Bearing;
	unsigned int Advance;
};

std::map<char, OBSOLETE_Character> characters;

void RenderTextObsolet(unsigned int program, std::string text, float x, float y, float scale, glm::vec3 color);
void update(GLFWwindow* window);

unsigned int VAO, VBO;

float headerX = 0;

#define TABWIDTH 48.0f

void frame_buffer_resize(GLFWwindow* window, int w, int h) {
	glViewport(0, 0, w, h);
}


int main(void) {

	if (!glfwInit()) {
		return -1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWmonitor* monitor = glfwGetPrimaryMonitor();
	const GLFWvidmode* mode = glfwGetVideoMode(monitor);

	glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

	GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "text rendering", nullptr, nullptr);
	glfwSetWindowPos(window, 0, 0);
	
	if (!window) {
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);

	glfwSetFramebufferSizeCallback(window, frame_buffer_resize);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
	}

	FT_Library ft;

	if (FT_Init_FreeType(&ft)) {
		std::cout << "ERROR::FREETYPE: Count not init FreeType Library" << std::endl;
		return -1;
	}

	FT_Face face;

	if (FT_New_Face(ft, "fonts/Ubuntu-Regular.ttf", 0, &face)) {
		std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;
		return -1;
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
		OBSOLETE_Character character = {
			texture,
			glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
			glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
			face->glyph->advance.x
		};
		characters.insert(std::pair<char, OBSOLETE_Character>(c, character));

	}
		FT_Done_Face(face);
		FT_Done_FreeType(ft);

	const char* vertShader = "#version 400 core\n"
		"layout (location = 0) in vec4 vertex;\n"
		"out vec2 TexCoords;\n"
		"uniform mat4 projection;\n"
		"void main() {\n"
		"gl_Position = projection * vec4(vertex.xy, 0.0, 1.0);\n"
		"TexCoords = vertex.zw;\n"
		"}\n";

	const char* fragShader = "#version 400 core\n"
		"in vec2 TexCoords;\n"
		"out vec4 color;\n"
		"uniform sampler2D text;\n"
		"uniform vec3 textColor;\n"
		"void main() {\n"
		"vec4 sampled = vec4(1.0, 1.0, 1.0, texture(text, TexCoords).r);\n"
		"color = vec4(textColor, 1.0) * sampled;}\n";

	unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
	unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(vertex, 1, &vertShader, NULL);
	glShaderSource(fragment, 1, &fragShader, NULL);

	glCompileShader(vertex);
	glCompileShader(fragment);

	unsigned int program = glCreateProgram();
	glAttachShader(program, vertex);
	glAttachShader(program, fragment);
	glLinkProgram(program);

	glDeleteShader(vertex);
	glDeleteShader(fragment);


	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	int width, height;

	glfwGetWindowSize(window, &width, &height);

	int frames = 0;
	int fps = 0;

	double last = glfwGetTime();

	//UI ELEMENTS AND MANAGER
	UIManager manager;

	//RENDER
	while (!glfwWindowShouldClose(window)) {
		update(window);

		glClearColor(1, 1, 1, 1);
		glClear(GL_COLOR_BUFFER_BIT);

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glm::mat4 projection = glm::ortho(0.0f, (float)width, 0.0f, (float)height);
		glUseProgram(program);
		glUniformMatrix4fv(glGetUniformLocation(program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

		manager.update_dirty_elements();

		//header
		RenderTextObsolet(program, "StepanOS", (float)width / 2.0f - 20.0f + headerX, (float) height - (48.0f * 0.5f), 1.0f / 2, glm::vec3(0.0f, 0.1f, 1.0f));

		std::string headerDebugS = std::to_string(fps);
		const char* headerDebug = headerDebugS.c_str();

		RenderTextObsolet(program, headerDebug, 900, 30, 1.0f, glm::vec3(1.0f, 0.1f, 0.0f));

		glfwSetWindowTitle(window, headerDebug);

		double currentTime = glfwGetTime();

		frames++;
		if (currentTime - last >= 1.0) {
			fps = frames;
			frames = 0;
			last = glfwGetTime();
		}

		glfwPollEvents();
		glfwSwapBuffers(window);
	}

	return 0;
}

void update(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
		headerX += 0.2f;
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
		headerX -= 0.2f;
	}
}

void RenderTextObsolet(unsigned int program, std::string text, float x, float y, float scale, glm::vec3 color) {
	glUseProgram(program);
	glUniform3f(glGetUniformLocation(program, "textColor"), color.x, color.y, color.z);
	glActiveTexture(GL_TEXTURE0);
	glBindVertexArray(VAO);

	std::string::const_iterator c;
	int index = 0;
	for (c = text.begin(); c != text.end(); c++) {

		if (text[index] == '\n') {
			y -= 48.0f * scale;
			x = 0;
			index++;
			continue;
		}

		if (text[index] == '\t') {
			x = (std::floor(x / TABWIDTH) + 1) * TABWIDTH;
			index++;
			continue;
		}

		OBSOLETE_Character ch = characters[*c];

		if (text[index] == ' ') {
			x += (ch.Advance >> 6) * scale;
			index++;
			continue;
		}

		float xpos = x + ch.Bearing.x * scale;
		float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;

		float w = ch.Size.x * scale;
		float h = ch.Size.y * scale;

		//update vbo for each char
		float vertices[6][4] = {
			{ xpos,     ypos + h,   0.0f, 0.0f },
			{ xpos,     ypos,       0.0f, 1.0f },
			{ xpos + w, ypos,       1.0f, 1.0f },

			{ xpos,     ypos + h,   0.0f, 0.0f },
			{ xpos + w, ypos,       1.0f, 1.0f },
			{ xpos + w, ypos + h,   1.0f, 0.0f }
		};

		glBindTexture(GL_TEXTURE_2D, ch.TextureID);

		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
		glBindBuffer(GL_ARRAY_BUFFER, 0);

		glDrawArrays(GL_TRIANGLES, 0, 6);

		x += (ch.Advance >> 6) * scale;
		index++;
	}

	glBindVertexArray(0);
	glBindTexture(GL_TEXTURE_2D, 0);
}
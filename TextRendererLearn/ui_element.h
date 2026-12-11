#pragma once 

#include <string>
#include <vector>
#include <glm.hpp>

#include "ui_manager.h"
class UIManager;

struct Text {
	std::string content;
	glm::vec3 color = glm::vec3(0.0f, 0.0f, 1.0f);
	


	float scale = 0.8f;
	float width;
};

class UIelement {
public:
	UIelement(UIManager *manager, UIelement* element);
	UIelement* parent = nullptr;

	int stmt_id = 2;
	std::string behaviour = "default";
	Text text;

	glm::vec2 pos;
	glm::vec2 local_pos;

	glm::vec2 size;

	glm::vec4 margin;
	glm::vec4 local_margin;

	std::vector<UIelement*> children;
	bool dirty = false;
	bool is_child = false;

	void set_pos(glm::vec2 position);
	void set_margin(glm::vec4 marginx4);

	void set_text(const std::string& text);
	void align_structs();
	void save();

	void mark_as_dirty();

	void update_world_values();

private:
	UIManager* manager;
};
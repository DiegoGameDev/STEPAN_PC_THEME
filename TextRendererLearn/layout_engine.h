#pragma once

#include "ui_element.h"
#include "ui_manager.h"
#include "character_data.h"

#include <map>
#include <string>

class UIelement;
class UIManager;

class LayoutEngine {
public:
	LayoutEngine(UIManager* manager);

	std::map<std::string, FT_strings> FONT_BY_ID;

	void convert_to_world_settings(UIelement* element);
	
	void setup();
	void draw_elements();

	void update_transform(UIelement* element);
	bool has_child(UIelement& element);
private:
	UIManager* management;

	unsigned int VAO, VBO;

	float vertices[6][4];
};

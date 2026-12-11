#pragma once

#include "ui_element.h"
#include "layout_engine.h"

#include <map>
#include <vector>

class UIelement;
class LayoutEngine;

struct block_context {
	std::vector<UIelement*> elements;
	int total_height;
};

class UIManager {
public:
	UIManager();

	int width = 1920;
	int height = 1080 - 48;

	block_context header;
	block_context body;
	block_context footer;

	float headerHeight = 0;
	float bodyHeight = 0;
	float footerHeight = 0;

	std::map<std::string, std::vector<UIelement*>> elements_by_id;

	void add_element(UIelement *element);
	void set_text(const std::string& id, const std::string& value);
	void set_text(UIelement* element, const std::string& value);

	void update_dirty_elements();

	void get_block_context(int stmt, int* height);

private:
	LayoutEngine* layout_engine;
};
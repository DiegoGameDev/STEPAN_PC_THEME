#include "ui_element.h"

UIelement::UIelement(UIManager* manage, UIelement* element) {
	manager = manage;

	parent = element;

	if (parent != nullptr) {
		parent->children.push_back(this);
		is_child = true;
	}
}

void UIelement::set_text(const std::string& text) {
	UIelement::text.content = text;
}

void UIelement::update_world_values() {
	glm::vec2 parentPos = parent == nullptr ? glm::vec2(0, 0) : parent->pos;
	glm::vec4 parentMargin = parent == nullptr ? glm::vec4(0, 0, 0, 0) : parent->margin;

	pos = local_pos + parentPos;
	margin = local_margin + parentMargin;
}

void UIelement::set_pos(glm::vec2 position) {
	local_pos = position;

	mark_as_dirty();
}

void UIelement::set_margin(glm::vec4 marginx4) {
	local_margin = marginx4;

	mark_as_dirty();
}

void UIelement::mark_as_dirty() {
	if (dirty)
		return;

	dirty = true;

	for (int e = 0; e < children.size(); e++) {
		children[e]->mark_as_dirty();
	}
}

void UIelement::save() {
	manager->add_element(this);
}
#include "ui_manager.h"

UIManager::UIManager() {
	layout_engine = new LayoutEngine(this);
}

void UIManager::add_element(UIelement* element) {
	elements_by_id[element->behaviour].push_back(element);

	
}

void UIManager::get_block_context(int stmt, int* height) {
	switch (stmt) {
	case 1:
		for (int i = 0; i < header.elements.size(); i++) {
			if (header.elements[i]->stmt_id != stmt) {
				
				continue;
			}
			else {
				return;
			}
		}
		break;
	case 2:
		*height = header.total_height;
		for (int i = 0; i < body.elements.size(); i++) {
			if (body.elements[i]->stmt_id != stmt) {
				
				continue;
			}
			else {
				return;
			}
		}
		break;
	case 3:
		*height = header.total_height + body.total_height;
		for (int i = 0; i < footer.elements.size(); i++) {
			if (footer.elements[i]->stmt_id != stmt) {
				
				continue;
			}
			else {
				return;
			}
		}
		break;
	}
}

void UIManager::set_text(const std::string& id, const std::string& value) {
	auto elements = elements_by_id.find(id);

	if (elements == elements_by_id.end())
		return;

	for (UIelement* element : elements->second) {
		element->set_text(value);

		layout_engine->convert_to_world_settings(element);
	}
}

void UIManager::set_text(UIelement* element, const std::string& value) {
	element->set_text(value);

	layout_engine->convert_to_world_settings(element);
}

void UIManager::update_dirty_elements() {
	for (auto pair : elements_by_id) {
		for (UIelement* element : pair.second) {
			if (element->dirty) { // in here the program understand that first element no have a parent 
				layout_engine->update_transform(element);
			}
		}
	}
}
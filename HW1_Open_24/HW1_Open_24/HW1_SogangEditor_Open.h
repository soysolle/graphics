#define _CRT_SECURE_NO_WARNINGS
#pragma once



#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glew.h>
#include <GL/freeglut.h>
#include <vector>

enum WindowEditMode {
	WINDOW_EDIT_MODE_IMAGE = 0, WINDOW_EDIT_MODE_OBJECTS
};
enum Mode { IMAGE_MODE, DRAW_MODE };
struct Image {
	int n_x, n_y; 
	unsigned char* pixmap;
	void read_image_from_PPM_file(const char* file);
	void flip_image();
	Image() {
		n_x = n_y = 0;
		pixmap = nullptr;
	}
	~Image() {
		delete[] pixmap;
	}
};
 
struct Window {
	int win_width, win_height, win_min;
	Window() {
		
		win_width = win_height = win_min = 0;
	}
	void register_callbacks();
};

struct My2DPoint {
	
	float x, y;
	My2DPoint(int x_pos, int y_pos) {
		x = x_pos; y = y_pos;
	}
	My2DPoint(float x_pos, float y_pos) {
		x = x_pos; y = y_pos;
	}
};

struct Object {
	std::vector<My2DPoint> pt;
	My2DPoint center = { -1, -1 };
	float r, g, b;
	bool vertex_add_finished;
	Object(float red, float green, float blue, bool vertex_add_finished_flag) {
		r = red; g = green; b = blue; vertex_add_finished = vertex_add_finished_flag;
		pt = {};
	}
};

struct Status {
	WindowEditMode window_edit_mode;
	GLenum polygon_draw_mode;
	bool leftbutton_pressed, rightbutton_pressed, image_selected, vertex_addmode_on;
	bool isDragging;
	int dragStartX, dragStartY;
	int cur_ras_x, cur_ras_y;
	int initialClickX; 
	int initialClickY; 
	int imagePosX, imagePosY;
	float trans_x, trans_y;
	float cur_bg_r, cur_bg_g, cur_bg_b;
	float cur_obj_r, cur_obj_g, cur_obj_b;
	Status(): image_selected(false), initialClickX(0), initialClickY(0), isDragging(false), dragStartX(0), dragStartY(0), imagePosX(0), imagePosY(0)  {
		window_edit_mode = WINDOW_EDIT_MODE_IMAGE;
		polygon_draw_mode = GL_LINE;
		leftbutton_pressed = rightbutton_pressed = image_selected = vertex_addmode_on = false;
		cur_ras_x = cur_ras_y = 0; 
		trans_x = trans_y = 0.0f;
		cur_bg_r = cur_bg_g = cur_bg_b = 0.0f;
		cur_obj_r = cur_obj_g = cur_obj_b = 1.0f;

	}
};

class SogangEditor {
public:
	Window window;
	std::vector<Object> object{};
	Image image;
	Status status;

	SogangEditor();
	~SogangEditor();

};

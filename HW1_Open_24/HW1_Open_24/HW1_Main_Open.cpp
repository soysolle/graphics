#define _CRT_SECURE_NO_WARNINGS

#include "HW1_SogangEditor_Open.h"

void initialize_glew(void) {
	GLenum error;

	glewExperimental = TRUE;
	error = glewInit();
	if (error != GLEW_OK) {
		fprintf(stderr, "Error: %s\n", glewGetErrorString(error));
		exit(-1);
	}
	fprintf(stdout, "*********************************************************\n");
	fprintf(stdout, " - GLEW version supported: %s\n", glewGetString(GLEW_VERSION));
	fprintf(stdout, " - OpenGL renderer: %s\n", glGetString(GL_RENDERER));
	fprintf(stdout, " - OpenGL version supported: %s\n", glGetString(GL_VERSION));
	fprintf(stdout, "*********************************************************\n\n");
}

void greetings(char* program_name, char messages[][256], int n_message_lines) {
	fprintf(stdout, "**************************************************************\n\n");
	fprintf(stdout, "  PROGRAM NAME: %s\n\n", program_name);
	fprintf(stdout, "    This program was coded for CSE4170 students\n");
	fprintf(stdout, "      of Dept. of Comp. Sci. & Eng., Sogang University.\n\n");

	for (int i = 0; i < n_message_lines; i++)
		fprintf(stdout, "%s\n", messages[i]);
	fprintf(stdout, "\n**************************************************************\n\n");

	initialize_glew();
}

SogangEditor sogang_editor;

#define N_MESSAGE_LINES 2
int main(int argc, char **argv) {
	char program_name[128] = "Sogang CSE4170 HW1 20211611 SAULE NARYNBAY";
	char messages[N_MESSAGE_LINES][256] = {
		"    PRESS 'Q' TO QUIT!",
		"    PRESS 'I' TO SWITCH TO THE IMAGE MODE!"
		"    PRESS 'D' TO SWITCH TO THE DRAW MODE!"
	};

	glutInit(&argc, argv);
	glutInitContextVersion(4, 0);
	glutInitContextProfile(GLUT_COMPATIBILITY_PROFILE);

	glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE);
	glutInitWindowSize(1024, 1024);
	glutCreateWindow(program_name);
	glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);
	glClearColor(0.9922f, 0.8353f, 0.6941f, 1.0);
	
	sogang_editor.window.register_callbacks();
	sogang_editor.image.read_image_from_PPM_file("./data/MickParade_P6.ppm");
	sogang_editor.image.flip_image();

	greetings(program_name, messages, N_MESSAGE_LINES);

	glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);
	glutMainLoop ();
	return 0;
}



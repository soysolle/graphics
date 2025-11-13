#define _CRT_SECURE_NO_WARNINGS

#include "HW1_SogangEditor_Open.h"

extern SogangEditor sogang_editor;
static int prev_x = 0, prev_y = 0;

static void display() {
    glClear(GL_COLOR_BUFFER_BIT); // Clear the window

    if (sogang_editor.status.window_edit_mode == WINDOW_EDIT_MODE_IMAGE) {
        glClearColor(0.9922f, 0.8353f, 0.6941f, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        // Calculate center position
        int centerX = (sogang_editor.window.win_width - sogang_editor.image.n_x) / 2;
        int centerY = (sogang_editor.window.win_height - sogang_editor.image.n_y) / 2;

        // Flip the y-axis by adjusting the projection matrix
        glMatrixMode(GL_PROJECTION);
        glPushMatrix(); // Save the current projection matrix
        glLoadIdentity();
        gluOrtho2D(0, sogang_editor.window.win_width, 0, sogang_editor.window.win_height); // Keep y-axis not flipped

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix(); // Save the current modelview matrix
        glLoadIdentity();

        // Using glWindowPos2i to set the position accurately for centered image
        glWindowPos2i(centerX, sogang_editor.window.win_height - centerY - sogang_editor.image.n_y);

        // Draw the image
        glDrawPixels(sogang_editor.image.n_x, sogang_editor.image.n_y, GL_RGB, GL_UNSIGNED_BYTE, sogang_editor.image.pixmap);

        // Restore the matrices
        glPopMatrix(); // Restore modelview matrix
        glMatrixMode(GL_PROJECTION);
        glPopMatrix(); // Restore projection matrix
        glMatrixMode(GL_MODELVIEW);
    }
    else { // Draw mode
        glClearColor(sogang_editor.status.cur_bg_r, sogang_editor.status.cur_bg_g, sogang_editor.status.cur_bg_b, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);

        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glColor3f(sogang_editor.status.cur_obj_r, sogang_editor.status.cur_obj_g, sogang_editor.status.cur_obj_b);
        glBegin(GL_QUADS);
        glVertex2i(sogang_editor.window.win_min * 0.02f,
            sogang_editor.window.win_height - sogang_editor.window.win_min * 0.02f);
        glVertex2i(sogang_editor.window.win_min * 0.02f + sogang_editor.window.win_min * 0.05f,
            sogang_editor.window.win_height - sogang_editor.window.win_min * 0.02f);
        glVertex2i(sogang_editor.window.win_min * 0.02f + sogang_editor.window.win_min * 0.05f,
            sogang_editor.window.win_height - (sogang_editor.window.win_min * 0.02 + sogang_editor.window.win_min * 0.05f));
        glVertex2i(sogang_editor.window.win_min * 0.02f,
            sogang_editor.window.win_height - (sogang_editor.window.win_min * 0.02f + sogang_editor.window.win_min * 0.05f));
        glEnd();

        glPointSize(3.0f);
        glColor3f(1.0f, 1.0f, 0.0f);
        glPolygonMode(GL_FRONT_AND_BACK, sogang_editor.status.polygon_draw_mode);

        glPushMatrix(); // DO NOT MODIFY THIS LINE.
        glTranslatef(sogang_editor.status.trans_x, sogang_editor.status.trans_y, 0.0); // DO NOT MODIFY THIS LINE.

       
        
        for (auto iter_o = sogang_editor.object.begin(); iter_o != sogang_editor.object.end(); iter_o++) {
            glColor3f(iter_o->r, iter_o->g, iter_o->b);
            if (iter_o->vertex_add_finished)
                glBegin(GL_POLYGON);
            else
                glBegin(GL_POINTS);
            for (auto iter_p = iter_o->pt.begin(); iter_p != iter_o->pt.end(); iter_p++)
                glVertex2f(iter_p->x, iter_p->y);
            glEnd();

            glBegin(GL_POINTS);
            glVertex2f(iter_o->center.x, iter_o->center.y);
            glEnd();
        }

        glPopMatrix(); // DO NOT MODIFY THIS LINE.
    }
    glutSwapBuffers();
}



static void keyboard(unsigned char key, int x, int y) {
	switch (key) {
	case 'i':
		
		sogang_editor.status.window_edit_mode = WINDOW_EDIT_MODE_IMAGE;
		
		glClearColor(0.9922f, 0.8353f, 0.6941f, 1.0);
		break;
	case 'd':
		
		sogang_editor.status.window_edit_mode = WINDOW_EDIT_MODE_OBJECTS;
		
		glClearColor(0.0f, 0.3922f, 0.0f, 1.0);
		break;
	case 'q':
		glutLeaveMainLoop();
		break;
	}
	glutPostRedisplay();
}

static void special(int key, int x, int y) {
 
}
void invertImageColors(unsigned char* pixmap, int width, int height) {
    int totalPixels = width * height;
    for (int i = 0; i < totalPixels * 3; i++) {
        pixmap[i] = 255 - pixmap[i]; // Invert color component
    }
}


void mousePress(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        
        y = sogang_editor.window.win_height - y;

        
        int imageLeft = (sogang_editor.window.win_width - sogang_editor.image.n_x) / 2;
        int imageRight = imageLeft + sogang_editor.image.n_x;
        int imageTop = (sogang_editor.window.win_height - sogang_editor.image.n_y) / 2;
        int imageBottom = imageTop + sogang_editor.image.n_y;

        if (x >= imageLeft && x <= imageRight && y >= imageTop && y <= imageBottom) {
            // Toggle the selection status
            sogang_editor.status.image_selected = !sogang_editor.status.image_selected;

         
            invertImageColors(sogang_editor.image.pixmap, sogang_editor.image.n_x, sogang_editor.image.n_y);

            glutPostRedisplay();
        }
    }
}




void mousemove(int x, int y) {

    y = sogang_editor.window.win_height - y;

    bool isWithinImage = x >= sogang_editor.status.cur_ras_x &&
                         x <= sogang_editor.status.cur_ras_x + sogang_editor.image.n_x &&
                         y >= sogang_editor.status.cur_ras_y &&
                         y <= sogang_editor.status.cur_ras_y + sogang_editor.image.n_y;


    if (isWithinImage) {
        printf("Mouse is within the image boundaries at (%d, %d)\n", x, y);
    } else {
        printf("Mouse is outside the image boundaries\n");
    }

    glutPostRedisplay();
}


static void reshape(int width, int height) {
	// DO NOT EDIT THIS FUNCTION!
	sogang_editor.window.win_width = width;
	sogang_editor.window.win_height = height;
	sogang_editor.window.win_min = (width < height) ? width : height;

	glViewport(0, 0, sogang_editor.window.win_width, sogang_editor.window.win_height);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0.0, (double)sogang_editor.window.win_width, 0.0, (double)sogang_editor.window.win_height);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glutPostRedisplay();
	// DO NOT EDIT THIS FUNCTION!
}

static void close() {
	fprintf(stdout, "\n^^^ The control is at the close callback function now.\n\n");
}

void Window::register_callbacks() {
	glutDisplayFunc(display);
	glutKeyboardFunc(keyboard);
	glutSpecialFunc(special);
	glutMouseFunc(mousePress);
	glutMotionFunc(mousemove);
	
	glutReshapeFunc(reshape);
	glutCloseFunc(close);
}
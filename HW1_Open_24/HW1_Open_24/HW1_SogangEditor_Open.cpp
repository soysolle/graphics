#include "HW1_SogangEditor_Open.h"

SogangEditor::SogangEditor() {
}
SogangEditor::~SogangEditor() {
}
void Image::flip_image() {
	int rowSize = n_x * 3; 
	auto* tempRow = new unsigned char[rowSize];

	for (int y = 0; y < n_y / 2; y++) {
		unsigned char* rowTop = pixmap + y * rowSize;
		unsigned char* rowBottom = pixmap + (n_y - y - 1) * rowSize;

		
		std::memcpy(tempRow, rowTop, rowSize);
		std::memcpy(rowTop, rowBottom, rowSize);
		std::memcpy(rowBottom, tempRow, rowSize);
	}

	delete[] tempRow;
}


void Image::read_image_from_PPM_file(const char* file) {
	// Error-prone ppm P6 reader
	FILE* fp;
	char buf[512];
	int scale, actual;

	if ((fp = fopen(file, "rb")) == NULL) {
		printf("Editor: can not open the file %s...\n", file);
		exit(-1);
	}

	// Read the magic PPM identifier.
	fgets(buf, 511, fp);
	while (buf[0] == '#') {
		fgets(buf, 511, fp);
	}
	if (!((buf[0] == 'P') && (buf[1] == '6'))) {
		printf("Editor: %s is not the P6 type...\n", file);
		exit(-1);
	}

	// Read the width and height.
	fgets(buf, 511, fp);
	while (buf[0] == '#') {
		fgets(buf, 511, fp);
	}
	sscanf(buf, "%d %d", &n_x, &n_y);

	
	fgets(buf, 511, fp);
	while (buf[0] == '#') {
		fgets(buf, 511, fp);
	}
	sscanf(buf, "%d", &scale);

	printf("Editor: Reading P6 type of size %dx%d with scale %d...\n", n_x, n_y, scale);

	pixmap = new unsigned char[n_x * n_y * 3];

	if ((actual = fread(pixmap, 3, n_x * n_y, fp)) != n_x * n_y) {
		printf("Editor: cannot read the pixmap properly(%d)...\n", actual);
		exit(-1);
	}
	// if (scale != 255) do_something();
	fclose(fp);
}


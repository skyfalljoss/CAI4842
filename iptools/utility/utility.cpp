#include "utility.h"

#define MAXRGB 255
#define MINRGB 0
#define PI 3.14159265358979323846
std::string utility::intToString(int number) {
  std::stringstream ss; // create a stringstream
  ss << number;         // add number to the stream
  return ss.str();      // return a string with the contents of the stream
}

int utility::checkValue(int value) {
  if (value > MAXRGB)
    return MAXRGB;
  if (value < MINRGB)
    return MINRGB;
  return value;
}

/*-----------------------------------------------------------------------**/
void utility::addGrey(image &src, image &tgt, int value) {
  tgt.resize(src.getNumberOfRows(), src.getNumberOfColumns());
  for (int i = 0; i < src.getNumberOfRows(); i++)
    for (int j = 0; j < src.getNumberOfColumns(); j++) {
      tgt.setPixel(i, j, checkValue(src.getPixel(i, j) + value));
    }
}

/*-----------------------------------------------------------------------**/
void utility::binarize(image &src, image &tgt, int threshold) {
  tgt.resize(src.getNumberOfRows(), src.getNumberOfColumns());
  for (int i = 0; i < src.getNumberOfRows(); i++) {
    for (int j = 0; j < src.getNumberOfColumns(); j++) {
      if (src.getPixel(i, j) < threshold)
        tgt.setPixel(i, j, MINRGB);
      else
        tgt.setPixel(i, j, MAXRGB);
    }
  }
}


/*-----------------------------------------------------------------------**/
void utility::scale(image &src, image &tgt, float ratio) {
  int rows = (int)((float)src.getNumberOfRows() * ratio);
  int cols = (int)((float)src.getNumberOfColumns() * ratio);
  tgt.resize(rows, cols);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      /* Map the pixel of new image back to original image */
      int i2 = (int)floor((float)i / ratio);
      int j2 = (int)floor((float)j / ratio);
      if (ratio == 2) {
        /* Directly copy the value */
        tgt.setPixel(i, j, checkValue(src.getPixel(i2, j2)));
      }

      if (ratio == 0.5) {
        /* Average the values of four pixels */
        int value = src.getPixel(i2, j2) + src.getPixel(i2, j2 + 1) +
                    src.getPixel(i2 + 1, j2) + src.getPixel(i2 + 1, j2 + 1);
        tgt.setPixel(i, j, checkValue(value / 4));
      }
    }
  }
}


/*-----------------------------------------------------------------------**/
void utility::conditionalDecrease(image &src, image &tgt, int threshold,
                                  int value) {
  // 1. copy the source and initialize the output image
  tgt.copyImage(src);

  // 2. get image dimensions
  int rows = src.getNumberOfRows();
  int cols = src.getNumberOfColumns();

  // 3. loop through the image (2 dimensions)
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      // get current pixel intensity
      int currentPixel = src.getPixel(i, j);

      // 4. check if the intensity < threshold?
      if (currentPixel < threshold) {
        // 5 calculate the new intensity
        int newPixel = currentPixel - value;

        // 6. check if the new intensity is valid
        if (newPixel < 0) {
          newPixel = 0;
        }

        // update the pixel in the target image
        tgt.setPixel(i, j, newPixel);
      }
      // else: pixel intensity >= threshold, do nothing just remain the same
    }
  }
}

/*-----------------------------------------------------------------------**/
/* HW1 Helper: Check if ROI is inside image */
bool utility::isInsideImage(int x, int y, int s, int rows, int cols) {
	return (x >= 0 && y >= 0 && (x + s) <= rows && (y + s) <= cols);
}

/*-----------------------------------------------------------------------**/
/* HW1 Helper: Check intersection between two squares */
bool utility::isROIOverlap(int x1, int y1, int s1, int x2, int y2, int s2) {
	// If one rectangle is to the left of the other
	if (x1 + s1 <= x2 || x2 + s2 <= x1) return false;
	// If one rectangle is above the other
	if (y1 + s1 <= y2 || y2 + s2 <= y1) return false;
	return true; // They overlap
}

/*-----------------------------------------------------------------------**/
/* HW1: Standard functions restricted to ROI */

void utility::addGreyROI(image &src, image &tgt, int x, int y, int s, int value) {
	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			tgt.setPixel(i, j, checkValue(src.getPixel(i, j) + value));
		}
	}
}

void utility::binarizeROI(image &src, image &tgt, int x, int y, int s, int threshold) {
	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			if (src.getPixel(i, j) < threshold)
				tgt.setPixel(i, j, MINRGB);
			else
				tgt.setPixel(i, j, MAXRGB);
		}
	}
}

/*-----------------------------------------------------------------------**/
/* HW1: Augmentation (Process + Rotate) */

// Generic Rotation Helper
void utility::rotateROI(image &src, image &tgt, int x, int y, int s, float angle) {
	float rads = angle * PI / 180.0;
	float cx = x + s / 2.0;
	float cy = y + s / 2.0;
	float cos_a = cos(-rads); // Inverse mapping
	float sin_a = sin(-rads);

	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			float u = i - cx; 
			float v = j - cy;
			// Inverse Rotate
			int src_i = (int)(u * cos_a - v * sin_a + cx);
			int src_j = (int)(u * sin_a + v * cos_a + cy);

			if (src_i >= x && src_i < x + s && src_j >= y && src_j < y + s) {
				for(int c=0; c<3; c++) tgt.setPixel(i, j, c, src.getPixel(src_i, src_j, c));
			} else {
				for(int c=0; c<3; c++) tgt.setPixel(i, j, c, 0); // Fill background
			}
		}
	}
}

/*-----------------------------------------------------------------------**/
/* HW1: Scale Up then Rotate */
void utility::scaleRotateROI(image &src, image &tgt, int x, int y, int s, float ratio, float angle) {
	float rads = angle * PI / 180.0;
	float cx = x + s / 2.0;
	float cy = y + s / 2.0;
	float cos_a = cos(-rads); 
	float sin_a = sin(-rads);

	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			float u = i - cx; 
			float v = j - cy;
			
			// 1. Inverse Rotate
			float rot_u = u * cos_a - v * sin_a;
			float rot_v = u * sin_a + v * cos_a;
			
			// 2. Inverse Scale (src = rot / ratio)
			// If ratio > 1 (zoom in), we pick pixels closer to center
			int src_i = (int)(rot_u / ratio + cx);
			int src_j = (int)(rot_v / ratio + cy);

			if (src_i >= x && src_i < x + s && src_j >= y && src_j < y + s) {
				for(int c=0; c<3; c++) tgt.setPixel(i, j, c, src.getPixel(src_i, src_j, c));
			} else {
				for(int c=0; c<3; c++) tgt.setPixel(i, j, c, 0);
			}
		}
	}
}

/*-----------------------------------------------------------------------**/
/* HW1: Add Brightness then Rotate */
void utility::addGreyRotateROI(image &src, image &tgt, int x, int y, int s, int value, float angle) {
	float rads = angle * PI / 180.0;
	float cx = x + s / 2.0;
	float cy = y + s / 2.0;
	float cos_a = cos(-rads);
	float sin_a = sin(-rads);

	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			int src_i = (int)((i - cx) * cos_a - (j - cy) * sin_a + cx);
			int src_j = (int)((i - cx) * sin_a + (j - cy) * cos_a + cy);

			if (src_i >= x && src_i < x + s && src_j >= y && src_j < y + s) {
				// Apply brightness to the fetched pixel
				int val = src.getPixel(src_i, src_j) + value;
				tgt.setPixel(i, j, checkValue(val));
			} else {
				tgt.setPixel(i, j, 0);
			}
		}
	}
}

/*-----------------------------------------------------------------------**/
/* HW1: Multiply Color then Rotate */
void utility::multColorRotateROI(image &src, image &tgt, int x, int y, int s, float value, float angle) {
	float rads = angle * PI / 180.0;
	float cx = x + s / 2.0;
	float cy = y + s / 2.0;
	float cos_a = cos(-rads);
	float sin_a = sin(-rads);

	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			int src_i = (int)((i - cx) * cos_a - (j - cy) * sin_a + cx);
			int src_j = (int)((i - cx) * sin_a + (j - cy) * cos_a + cy);

			if (src_i >= x && src_i < x + s && src_j >= y && src_j < y + s) {
				for (int c = 0; c < 3; c++) {
					int val = (int)(src.getPixel(src_i, src_j, c) * value);
					tgt.setPixel(i, j, c, checkValue(val));
				}
			} else {
				for(int c=0; c<3; c++) tgt.setPixel(i, j, c, 0);
			}
		}
	}
}

	/*-----------------------------------------------------------------------**/
/* HW1: Add Color then Rotate */
void utility::addColorRotateROI(image &src, image &tgt, int x, int y, int s, int value, float angle) {
	float rads = angle * PI / 180.0;
	float cx = x + s / 2.0;
	float cy = y + s / 2.0;
	float cos_a = cos(-rads);
	float sin_a = sin(-rads);

	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			int src_i = (int)((i - cx) * cos_a - (j - cy) * sin_a + cx);
			int src_j = (int)((i - cx) * sin_a + (j - cy) * cos_a + cy);

			if (src_i >= x && src_i < x + s && src_j >= y && src_j < y + s) {
				for (int c = 0; c < 3; c++) {
					int val = src.getPixel(src_i, src_j, c) + value;
					tgt.setPixel(i, j, c, checkValue(val));
				}
			} else {
				for(int c=0; c<3; c++) tgt.setPixel(i, j, c, 0);
			}
		}
	}
}


/* Scale ROI (Zoom) without changing image size */
void utility::scaleROI(image &src, image &tgt, int x, int y, int s, float ratio){
	float cx = x + s / 2.0;
	float cy = y + s / 2.0;

	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			// Inverse mapping: find which pixel (i,j) maps to
			int src_i = (int)((i - cx) / ratio + cx);
			int src_j = (int)((j - cy) / ratio + cy);

			if (src_i >= x && src_i < x + s && src_j >= y && src_j < y + s) {
				for(int c=0; c<3; c++) 
                    tgt.setPixel(i, j, c, src.getPixel(src_i, src_j, c));
			} else {
				// Fill background (black) for zoomed out areas
				for(int c=0; c<3; c++) tgt.setPixel(i, j, c, 0); 
			}
		}
	}
}
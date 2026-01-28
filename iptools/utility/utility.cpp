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

/* Standard Add Grey - modified for ROI [Req 2b] */
void utility::addGreyROI(image &src, image &tgt, int x, int y, int s, int value) {
	// Iterate only within ROI boundaries
	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			// Check bounds just in case, though iptool should handle it
			if(src.isInbounds(i, j)) {
				tgt.setPixel(i, j, checkValue(src.getPixel(i, j) + value));
			}
		}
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

void binarizeROI(image &src, image &tgt, int x, int y, int s, int threshold){
	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			if(src.isInbounds(i, j)) {
				if (src.getPixel(i, j) < threshold)
					tgt.setPixel(i, j, MINRGB);
				else
					tgt.setPixel(i, j, MAXRGB);
			}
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

void scaleROI(image &src, image &tgt, int x, int y, int s, float ratio){
	// Center of ROI
	float cx = x + s / 2.0;
	float cy = y + s / 2.0;

	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			// Inverse Mapping: Calculate where pixel (i,j) comes from
			float src_i = (i - cx) / ratio + cx;
			float src_j = (j - cy) / ratio + cy;

			// Nearest Neighbor
			int nn_i = (int)src_i;
			int nn_j = (int)src_j;

			if (nn_i >= x && nn_i < x + s && nn_j >= y && nn_j < y + s) {
				tgt.setPixel(i, j, src.getPixel(nn_i, nn_j));
			} else {
				// Out of bounds (zoomed out), set to black or defined color
				tgt.setPixel(i, j, 0); 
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
void utility::binarizeROI(image &src, image &tgt, int x, int y, int s,
                          int threshold) {
  // Note: tgt should already be a copy of src from the main loop
  for (int i = x; i < x + s; i++) {
    for (int j = y; j < y + s; j++) {
      if (src.getPixel(i, j) < threshold)
        tgt.setPixel(i, j, MINRGB);
      else
        tgt.setPixel(i, j, MAXRGB);
    }
  }
}

void utility::rotateROI(image &src, image &tgt, int x, int y, int s,
                        int angle) {
  float rads = angle * PI / 180.0;
	float cx = x + s / 2.0;
	float cy = y + s / 2.0;
	float cos_a = cos(-rads); // Inverse mapping requires negative angle
	float sin_a = sin(-rads);

	// Create a temporary copy to avoid reading overwritten pixels if modifying in-place
	// (Though iptool sends a fresh copy of src, so src is safe to read)

	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			// Inverse mapping coordinates relative to center
			float u = i - cx;
			float v = j - cy;

			// Rotate backwards
			float src_u = u * cos_a - v * sin_a;
			float src_v = u * sin_a + v * cos_a;

			int src_i = (int)(src_u + cx);
			int src_j = (int)(src_v + cy);

			// Check if source pixel is within the ROI
			if (src_i >= x && src_i < x + s && src_j >= y && src_j < y + s) {
				// Copy all channels (supports Color and Gray)
				for(int c=0; c<3; c++) {
					tgt.setPixel(i, j, c, src.getPixel(src_i, src_j, c));
				}
			} else {
				// Fill empty corners with black [Req 4b - attempt]
				for(int c=0; c<3; c++) tgt.setPixel(i, j, c, 0);
			}
		}
	}
}

/*-----------------------------------------------------------------------**/
/* Scale and Rotate [Req 3b] */
void utility::scaleRotate(image &src, image &tgt, int x, int y, int s, float ratio, float angle) {
	float rads = angle * PI / 180.0;
	float cx = x + s / 2.0;
	float cy = y + s / 2.0;
	float cos_a = cos(-rads);
	float sin_a = sin(-rads);

	for (int i = x; i < x + s; i++) {
		for (int j = y; j < y + s; j++) {
			float u = i - cx;
			float v = j - cy;

			// Inverse Rotate
			float rot_u = u * cos_a - v * sin_a;
			float rot_v = u * sin_a + v * cos_a;

			// Inverse Scale (Apply scaling to the rotated coordinates)
			float src_i = (rot_u / ratio) + cx;
			float src_j = (rot_v / ratio) + cy;

			int nn_i = (int)src_i;
			int nn_j = (int)src_j;

			if (nn_i >= x && nn_i < x + s && nn_j >= y && nn_j < y + s) {
				for(int c=0; c<3; c++) tgt.setPixel(i, j, c, src.getPixel(nn_i, nn_j, c));
			} else {
				for(int c=0; c<3; c++) tgt.setPixel(i, j, c, 0);
			}
		}
	}
}


// Color functions
static void addColorROI(image &src, image &tgt, int x, int y, int s, int ac, int angle){
	for(int i = 0; i < s; i++){
		for(int j = 0; j < s; j++){
			int src_val = src.getPixel(x + i, y + j);
			if(angle == 90)
				tgt.setPixel(x + j, y + (s - 1 - i), src_val);
			else if(angle == 180)
				tgt.setPixel(x + (s - 1 - i), y + (s - 1 - j), src_val);
			else if(angle == 270)
				tgt.setPixel(x + (s - 1 - j), y + i, src_val);
		}
	}
}
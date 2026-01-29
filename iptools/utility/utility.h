#ifndef UTILITY_H
#define UTILITY_H

#include "../image/image.h"
#include <sstream>
#include <math.h>

class utility
{
	public:
		utility();
		virtual ~utility();
		static std::string intToString(int number);
		static int checkValue(int value);
		static void addGrey(image &src, image &tgt, int value);
		static void binarize(image &src, image &tgt, int threshold);
		static void scale(image &src, image &tgt, float ratio);
		
		// hw0
		static void conditionalDecrease(image &src, image &tgt, int threshold, int value);

		// --------------------------- hw1 ---------------------------
		// Support Functions
		static bool isInsideImage(int x, int y, int s, int rows, int cols);
		static bool isROIOverlap(int x, int y, int s, int prevX, int prevY, int prevS);

		//ROI Functions
		static void addGreyROI(image &src, image &tgt, int x, int y, int s, int value);
		static void binarizeROI(image &src, image &tgt, int x, int y, int s, int threshold);
		static void scaleROI(image &src, image &tgt, int x, int y, int s, float ratio);
		
		//Augmentation (Process + Rotate)
		static void rotateROI(image &src, image &tgt, int x, int y, int s, float angle);
		static void scaleRotateROI(image &src, image &tgt, int x, int y, int s, float ratio, float angle);
		static void addGreyRotateROI(image &src, image &tgt, int x, int y, int s, int value, float angle);
		static void multColorRotateROI(image &src, image &tgt, int x, int y, int s, float value, float angle);
		static void addColorRotateROI(image &src, image &tgt, int x, int y, int s, int value, float angle);
};

#endif


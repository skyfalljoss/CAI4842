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
		
		static void conditionalDecrease(image &src, image &tgt, int threshold, int value);

		static void addGreyROI(image &src, image &tgt, int x, int y, int s, int value);
		static void binarizeROI(image &src, image &tgt, int x, int y, int s, int threshold);
		static void rotateROI(image &src, image &tgt, int x, int y, int s, int angle);
		static void scaleROI(image &src, image &tgt, int x, int y, int s, float ratio, int angle);
		static void scaleRotate(image &src, image &tgt, int x, int y, int s, float ratio, float angle);
		// Color functions
		static void addColorROI(image &src, image &tgt, int x, int y, int s, int ac, int angle);
};

#endif


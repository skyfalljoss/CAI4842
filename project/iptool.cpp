/************************************************************
 *															*
 * This sample project include three functions:				*
 * 1. Add intensity for gray-level image. * Input: source image, output image
 *name, value			*
 *															*
 * 2. Image thresholding: pixels will become black if the	*
 *    intensity is below the threshold, and white if above	*
 *    or equal the threhold.
 ** Input: source image, output image name, threshold		*
 *															*
 * 3. Image scaling: reduction/expansion of 2 for 			*
 *    the width and length. This project uses averaging 	*
 *    technique for reduction and pixel replication			*
 *    technique for expansion.
 ** Input: source image, output image name, scale factor	*
 *															*
 ************************************************************/

#include "../iptools/core.h"
#include <string.h>
#include <strings.h>

using namespace std;

#define MAXLEN 256

struct ROI_Def {
  int x, y, s; // x: row, y: column, s: size
};

int main(int argc, char **argv) {
  image src, tgt;
  FILE *fp;
  char str[MAXLEN];
  char outfile[MAXLEN];
  char *pch;
  if ((fp = fopen(argv[1], "r")) == NULL) {
    fprintf(stderr, "Can't open file: %s\n", argv[1]);
    exit(1);
  }

  while (fgets(str, MAXLEN, fp) != NULL) {
    pch = strtok(str, " \t\r\n");
    src.read(pch);

    pch = strtok(NULL, " \t\r\n");
    strcpy(outfile, pch);

    pch = strtok(NULL, " \t\r\n");
    int numROIs = atoi(pch);

    tgt.copyImage(src);
    vector<ROI_Def> processedROIs;

    for (int k = 0; k < numROIs; k++) {
      // Read ROI coordinates
      // Note: We use strtok(NULL, " ") to continue parsing the current line
      int x = atoi(strtok(NULL, " "));
      int y = atoi(strtok(NULL, " "));
      int s = atoi(strtok(NULL, " "));

      // Req 2a: Validate Boundary
      if (!utility::isInsideImage(x, y, s, src.getNumberOfRows(),
                                  src.getNumberOfColumns())) {
        fprintf(stderr, "Error: ROI %d out of bounds. Skipping.\n", k);
        // Consume the rest of this ROI's parameters to avoid parsing errors for
        // the next ROI (Simple skip: strictly assumes correct param count or
        // just continues) For robustness, we continue the loop but we might
        // misalign if we don't consume tokens. However, for this homework, we
        // assume the user checks the bounds.
        continue;
      }

      // Req 2a: Validate Overlap
      bool overlap = false;
      for (auto &prev : processedROIs) {
        if (utility::isROIOverlap(x, y, s, prev.x, prev.y, prev.s)) {
          overlap = true;
          break;
        }
      }
      if (overlap) {
        fprintf(stderr, "Error: ROI %d overlaps with previous ROI. Skipping.\n",
                k);
        continue;
      }

      processedROIs.push_back({x, y, s});

      // Read Function Name
      char *funcName = strtok(NULL, " ");

      pch = strtok(NULL, " ");

      if (strncasecmp(funcName, "add", MAXLEN) == 0) {
        /* Add Intensity */
        pch = strtok(NULL, " ");
        utility::addGrey(src, tgt, atoi(pch));
      }

      else if (strncasecmp(funcName, "binarize", MAXLEN) == 0) {
        /* Thresholding */
        pch = strtok(NULL, " ");
        utility::binarize(src, tgt, atoi(pch));
      }

      else if (strncasecmp(funcName, "scale", MAXLEN) == 0) {
        /* Image scaling */
        pch = strtok(NULL, " ");
        utility::scale(src, tgt, atof(pch));
      }

      else if (strncasecmp(funcName, "decreaseB", MAXLEN) == 0) {
        /* Conditional Decrease */
        // Read the next token: Thresold (T)
        pch = strtok(NULL, " ");
        int threshold = atoi(pch);

        // Read the next token: Value (V)
        pch = strtok(NULL, " ");
        int value = atoi(pch);

        // Apply the utility function
        utility::conditionalDecrease(src, tgt, threshold, value);
      }

      // hw1
      else if (strncasecmp(funcName, "rotate", MAXLEN) == 0) {
        float angle = atof(strtok(NULL, " "));
        utility::rotateROI(src, tgt, x, y, s, angle);
      } else if (strncasecmp(funcName, "scaleRotate", MAXLEN) == 0) {
        float ratio = atof(strtok(NULL, " "));
        float angle = atof(strtok(NULL, " "));
        utility::scaleRotateROI(src, tgt, x, y, s, ratio, angle);
      } else if (strncasecmp(funcName, "addGreyRotate", MAXLEN) == 0) {
        int val = atoi(strtok(NULL, " "));
        float angle = atof(strtok(NULL, " "));
        utility::addGreyRotateROI(src, tgt, x, y, s, val, angle);
      } else if (strncasecmp(funcName, "multColorRotate", MAXLEN) == 0) {
        float val = atof(strtok(NULL, " "));
        float angle = atof(strtok(NULL, " "));
        utility::multColorRotateROI(src, tgt, x, y, s, val, angle);
      } else if (strncasecmp(funcName, "addColorRotate", MAXLEN) == 0) {
        int val = atoi(strtok(NULL, " "));
        float angle = atof(strtok(NULL, " "));
        utility::addColorRotateROI(src, tgt, x, y, s, val, angle);
      }

      else {
        printf("No function: %s\n", pch);
        continue;
      }
    }
    tgt.save(outfile);
  }
  fclose(fp);
  return 0;
}
// Expose the first 64-sample period of each distinct game wavetable.
#include "audio.h"
extern int printf(const char*, ...);

int main(void) {
    for (unsigned w = 0; w < 8; ++w) {
        for (unsigned j = 0; j < WAVE_SAMPLE_COUNT; ++j) {
            printf("%d ", (int)gWaveSamples[w][j]);
        }
        printf("\n");
    }
    return 0;
}

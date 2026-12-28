#include "ultra64.h"
#include "audio.h"

// Keep host headers separate from the game's libc declarations.
extern int printf(const char* format, ...);

#define REPORT(type, target) \
    printf("%-18s %6u %6u  %s\n", #type, (unsigned)sizeof(type), (unsigned)(target), \
           sizeof(type) == (target) ? "same size" : "different")

int main(void) {
    printf("%-18s %6s %6s  %s\n", "Type (bytes)", "Host", "N64", "Size check");
    REPORT(s32, 4);
    REPORT(u32, 4);
    REPORT(void*, 4);
    REPORT(Portamento, 12);
    REPORT(TunedSample, 8);
    REPORT(AudioCmd, 8);
    REPORT(Acmd, 8);
    REPORT(SequencePlayer, 0x160);
    REPORT(AudioContext, 0x6450);
    printf("Field offsets (host / N64)\n");
    printf("TunedSample.tuning %u / 4\n", (unsigned)offsetof(TunedSample, tuning));
    printf("AudioCmd.data      %u / 4\n", (unsigned)offsetof(AudioCmd, data));
    printf("Awords.w1          %u / 4\n", (unsigned)offsetof(Awords, w1));
    return 0;
}

// Fixed offsets separate the sequence, two channels and two layers.
// No file-supplied opcodes or jump targets.
enum { BEND = 7, VIBRATO, GLIDE80, GLIDE160, PAN, DUET, SWITCH, TEMPO };
enum { CH0 = 32, CH1 = 80, L0 = 128, L1 = 160 };

static void emit(unsigned pos, unsigned limit, const u8* data, unsigned size) {
    if (limit > sizeof(program) || pos > limit || size > limit - pos) abort();
    for (unsigned i = 0; i < size; ++i) program[pos + i] = data[i];
}

#define WRITE_AT(pos, limit, ...) do { \
    const u8 part[] = { __VA_ARGS__ }; \
    emit(pos, limit, part, sizeof(part)); \
} while (0)
#define WAIT_LONG ASEQ_OP_DELAY, 0x88, 0, ASEQ_OP_END
#define START_LAYER ASEQ_OP_CHAN_LDLAYER, 0, L0

static void modulationProgram(unsigned test) {
    u8 bpm = test == GLIDE80 || test == TEMPO ? 80 : test == GLIDE160 ? 160 : 120;
    WRITE_AT(0, CH0, ASEQ_OP_SEQ_VOL, 127, ASEQ_OP_SEQ_TEMPO, bpm,
             ASEQ_OP_SEQ_INITCHAN, 0, 3, ASEQ_OP_SEQ_LDCHAN, 0, CH0);
    if (test == DUET) {
        WRITE_AT(10, CH0, ASEQ_OP_SEQ_LDCHAN | 1, 0, CH1, WAIT_LONG);
    } else if (test == TEMPO) {
        WRITE_AT(10, CH0, ASEQ_OP_DELAY, 0x81, 32, ASEQ_OP_SEQ_TEMPO, 160,
                 ASEQ_OP_DELAY, 0x81, 32, ASEQ_OP_SEQ_TEMPO, 120, WAIT_LONG);
    } else {
        WRITE_AT(10, CH0, WAIT_LONG);
    }
    WRITE_AT(CH0, CH1, ASEQ_OP_CHAN_INSTR, 52, ASEQ_OP_CHAN_NOSHORT);
    WRITE_AT(L0, L1, 39, 0x80, 144, 100, 0, ASEQ_OP_END);
    switch (test) {
        case BEND:
            WRITE_AT(CH0 + 3, CH1, START_LAYER, ASEQ_OP_DELAY, 32,
                     ASEQ_OP_CHAN_BEND, 32, ASEQ_OP_DELAY, 32,
                     ASEQ_OP_CHAN_BEND, -32, ASEQ_OP_DELAY, 32,
                     ASEQ_OP_CHAN_BEND, 0, WAIT_LONG);
            break;
        case VIBRATO:
            WRITE_AT(CH0 + 3, CH1, ASEQ_OP_CHAN_VIBFREQ, 12, ASEQ_OP_CHAN_VIBDEPTH, 24,
                     ASEQ_OP_CHAN_VIBDELAY, 4, START_LAYER, WAIT_LONG);
            break;
        case GLIDE80:
        case GLIDE160:
            WRITE_AT(CH0 + 3, CH1, START_LAYER, WAIT_LONG);
            WRITE_AT(L0, L1, ASEQ_OP_LAYER_PORTAMENTO, 0x82, 46, 160, 39, 96, 100, 0, ASEQ_OP_END);
            break;
        case PAN:
            WRITE_AT(CH0 + 3, CH1, ASEQ_OP_CHAN_PAN, 12, START_LAYER, ASEQ_OP_DELAY, 48,
                     ASEQ_OP_CHAN_PAN, 64, ASEQ_OP_CHAN_VOL, 78, ASEQ_OP_DELAY, 48,
                     ASEQ_OP_CHAN_PAN, 116, ASEQ_OP_CHAN_VOL, 127, WAIT_LONG);
            break;
        case DUET:
            WRITE_AT(CH0 + 3, CH1, ASEQ_OP_CHAN_PAN, 12, START_LAYER, WAIT_LONG);
            WRITE_AT(CH1, L0, ASEQ_OP_CHAN_INSTR, 52, ASEQ_OP_CHAN_NOSHORT,
                     ASEQ_OP_CHAN_TRANSPOSE, 7, ASEQ_OP_CHAN_PAN, 116,
                     ASEQ_OP_CHAN_LDLAYER, 0, L1, WAIT_LONG);
            WRITE_AT(L1, sizeof(program), ASEQ_OP_LAYER_LDELAY, 32, 39, 80, 92, 0, ASEQ_OP_END);
            break;
        case SWITCH:
            WRITE_AT(CH0 + 3, CH1, START_LAYER, ASEQ_OP_DELAY, 96,
                     ASEQ_OP_CHAN_INSTR, 53, START_LAYER, WAIT_LONG);
            WRITE_AT(L0, L1, 39, 64, 100, 0, ASEQ_OP_END);
            break;
        case TEMPO:
            WRITE_AT(CH0 + 3, CH1, START_LAYER, WAIT_LONG);
            WRITE_AT(L0, L1, ASEQ_OP_LOOP, 24, 39, 36, 90, 160, ASEQ_OP_LOOPEND, ASEQ_OP_END);
            break;
        default: abort();
    }
}
#undef WRITE_AT
#undef WAIT_LONG
#undef START_LAYER

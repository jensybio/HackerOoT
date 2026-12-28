# Original effects coverage

All ten functions in src/audio/internal/effects.c compile into the native
object on Linux x86-64. Only the function marked tested runs in 0.1.

| Function | Execution and verification |
| --- | --- |
| Audio_GetPortamentoFreqScale | Tested against fixed scale, cursor and mode expectations |
| Audio_GetVibratoPitchChange | Pending |
| Audio_GetVibratoFreqScale | Pending |
| Audio_NoteVibratoUpdate | Pending |
| Audio_NoteVibratoInit | Pending |
| Audio_NotePortamentoInit | Pending |
| Audio_AdsrInit | Pending |
| Audio_AdsrUpdate | Pending |
| Audio_SequenceChannelProcessSound | Pending |
| Audio_SequencePlayerProcessSound | Pending |

The effects test links gBendPitchOneOctaveFrequencies from the original data.c.
The commands test exercises the aClearBuffer macro independently.

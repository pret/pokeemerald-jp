#ifndef GUARD_BARD_MUSIC_H
#define GUARD_BARD_MUSIC_H

// The number of pitch tables there are for each pitch table size (see sPitchTables).
#define NUM_BARD_PITCH_TABLES_PER_SIZE 5

// JP selects a sound and volume for each character. Negative IDs control playback.
struct BardSoundTemplate
{
    s16 songId;
    s16 volume;
};

// JP stores the phoneme playback state in slots 10 through 14 of the bard task.
struct WordInfo
{
    s16 taskData[10];
    u16 volume;
    s16 pitchIndex;
    s16 pitchTableRow;
    s16 pitchTableColumn;
    s16 skipPlayback;
};

void CalcWordPitch(struct WordInfo *word, u16 wordLen, u16 pitchTableIndex);
void GetWordPhonemes(struct WordInfo *word, u8 charCode);
void GetWordSounds(struct WordInfo *word);

#endif // GUARD_BARD_MUSIC_H

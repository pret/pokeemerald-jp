#ifndef GUARD_BARD_MUSIC_H
#define GUARD_BARD_MUSIC_H

#define NUM_BARD_PITCH_TABLES_PER_SIZE 5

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
void GetWordPhonemes(struct WordInfo *word, u8 phonemeId);
void GetWordSounds(struct WordInfo *word);

#endif // GUARD_BARD_MUSIC_H

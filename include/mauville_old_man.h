#ifndef GUARD_MAUVILLE_OLD_MAN_H
#define GUARD_MAUVILLE_OLD_MAN_H

void SetMauvilleOldMan(void);
u8 GetCurrentMauvilleOldMan(void);
void SetMauvilleOldManObjEventGfx(void);
void SetMauvilleOldManLanguage(union OldMan *oldMan, u32 language1, u32 language2, u32 language3);
void SanitizeMauvilleOldManForRuby(union OldMan *oldMan);
void ResetMauvilleOldManFlag(void);

#endif // GUARD_MAUVILLE_OLD_MAN_H

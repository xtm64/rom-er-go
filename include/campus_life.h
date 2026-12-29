#ifndef GUARD_CAMPUS_LIFE_H
#define GUARD_CAMPUS_LIFE_H

#include "constants/campus_life.h"

extern u8 gCampusLifeText[];

// Specials (data/specials.inc). Inputs and outputs use VAR_0x8004/VAR_0x8005/VAR_RESULT;
// dialogue is composed into gCampusLifeText for `msgbox gCampusLifeText`.
void CampusLife_SetupMapStudents(void);
void CampusLife_IsTourDone(void);
void CampusLife_FinishTour(void);
void CampusLife_BufferName(void);
void CampusLife_IsPaigeMet(void);
void CampusLife_SetPaigeMet(void);
void CampusLife_SetSpeaker(void);
void CampusLife_BumpLine(void);
void CampusLife_IntroLine(void);
void CampusLife_Greet(void);
void CampusLife_GetHangoutType(void);
void CampusLife_Talk(void);
void CampusLife_OpenWordPicker(void);
void CampusLife_ReactToWord(void);
void CampusLife_GetWordTone(void);
void CampusLife_CheckGiftToday(void);
void CampusLife_OpenGiftBag(void);
void CampusLife_ReceiveGift(void);
void CampusLife_HangoutIntro(void);
void CampusLife_HangoutScene(void);
void CampusLife_HangoutChoice(void);
void CampusLife_Feelings(void);
void CampusLife_CompleteEvent(void);
void CampusLife_ClassDiscussion(void);
void CampusLife_ClassResponse(void);
void CampusLife_PeekClassDiscussion(void);
void CampusLife_SeatClassmates(void);
void CampusLife_TakeNarration(void);
void CampusLife_EventAfterword(void);
void CampusLife_ClassmatesLookToward(void);
void EarnestClasses_GetBadgeCount(void);
void EarnestClasses_IsPassed(void);
void EarnestClasses_MarkPassed(void);
void EarnestClasses_IsExamReady(void);

// For appearances outside Earnest State: name (gStringVar1) and overworld sprite of a student.
u16 CampusLife_GetStudentGfx(u8 student);

#endif // GUARD_CAMPUS_LIFE_H

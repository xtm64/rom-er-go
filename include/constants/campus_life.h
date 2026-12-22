#ifndef GUARD_CONSTANTS_CAMPUS_LIFE_H
#define GUARD_CONSTANTS_CAMPUS_LIFE_H

// Earnest State "Campus Life": four recurring students with fixed careers and
// personalities rolled once per save. Shared by C (src/campus_life.c) and scripts.

#define CAMPUS_STUDENT_RESEARCHER   0
#define CAMPUS_STUDENT_JOURNALIST   1
#define CAMPUS_STUDENT_NURSE        2
#define CAMPUS_STUDENT_BATTLER      3
#define CAMPUS_STUDENT_COUNT        4

// Where a map shows students (VAR_0x8004 for CampusLife_SetupMapStudents).
#define CAMPUS_LOC_NONE             0 // Graphics only, everyone hidden (campus quad, used by the tour)
#define CAMPUS_LOC_CAREER           1 // Department building; VAR_0x8005 = the student who works there
#define CAMPUS_LOC_UNION            2 // Admin building student union
#define CAMPUS_LOC_DORM             3 // Earnest dorm rooms

// Relationship status
#define CAMPUS_STATUS_ACQUAINTANCE  0
#define CAMPUS_STATUS_FRIEND        1
#define CAMPUS_STATUS_CLOSE_FRIEND  2
#define CAMPUS_STATUS_ROMANTIC      3

// Conversation tones. A tone is (axis << 1) | pole. A student "agrees" with a tone when
// bit `axis` of their personality equals `pole`.
#define CAMPUS_AXIS_SOCIAL          0 // 1 = outgoing, 0 = reserved
#define CAMPUS_AXIS_IMAGINATION     1 // 1 = imaginative, 0 = logical
#define CAMPUS_AXIS_SPONTANEITY     2 // 1 = spontaneous, 0 = planned
#define CAMPUS_AXIS_COMPETITION     3 // 1 = competitive, 0 = cooperative
#define CAMPUS_AXIS_COUNT           4

#define CAMPUS_TONE_RESERVED        0
#define CAMPUS_TONE_OUTGOING        1
#define CAMPUS_TONE_LOGICAL         2
#define CAMPUS_TONE_IMAGINATIVE     3
#define CAMPUS_TONE_PLANNED         4
#define CAMPUS_TONE_SPONTANEOUS     5
#define CAMPUS_TONE_COOPERATIVE     6
#define CAMPUS_TONE_COMPETITIVE     7
#define CAMPUS_TONE_NONE            0xFF

// Personality ids (4-bit combination of the axes above)
#define CAMPUS_PERSONALITY_TRADITIONALIST  0
#define CAMPUS_PERSONALITY_CARETAKER       1
#define CAMPUS_PERSONALITY_IDEALIST        2
#define CAMPUS_PERSONALITY_VISIONARY       3
#define CAMPUS_PERSONALITY_OBSERVER        4
#define CAMPUS_PERSONALITY_ADVENTURER      5
#define CAMPUS_PERSONALITY_DREAMER         6
#define CAMPUS_PERSONALITY_FREE_SPIRIT     7
#define CAMPUS_PERSONALITY_PERFECTIONIST   8
#define CAMPUS_PERSONALITY_ORGANIZER       9
#define CAMPUS_PERSONALITY_SCHOLAR         10
#define CAMPUS_PERSONALITY_SHOWMAN         11
#define CAMPUS_PERSONALITY_STRATEGIST      12
#define CAMPUS_PERSONALITY_MAVERICK        13
#define CAMPUS_PERSONALITY_ENIGMA          14
#define CAMPUS_PERSONALITY_INNOVATOR       15
#define CAMPUS_PERSONALITY_COUNT           16

// CampusLife_Talk results
#define CAMPUS_TALK_NORMAL          0
#define CAMPUS_TALK_WORD_PROMPT     1
#define CAMPUS_TALK_TIRED           2

// Earnest State classes (VAR_EARNEST_CLASSES bits 0-7, then the exams)
#define EARNEST_CLASS_TYPES         0
#define EARNEST_CLASS_STATUS        1
#define EARNEST_CLASS_ABILITIES     2
#define EARNEST_CLASS_STATS         3
#define EARNEST_CLASS_WEATHER       4
#define EARNEST_CLASS_ITEMS         5
#define EARNEST_CLASS_SPEED         6
#define EARNEST_CLASS_DOUBLES       7
#define EARNEST_CLASS_COUNT         8
#define EARNEST_EXAM_MIDTERM        8
#define EARNEST_EXAM_FINAL          9

// VAR_EARNEST_STATE_SCENE: scripted scene to run on the next frame of its map
#define EARNEST_SCENE_NONE          0
#define EARNEST_SCENE_GYM_GAUNTLET  1
#define EARNEST_SCENE_CAMPUS_TOUR   2

#endif // GUARD_CONSTANTS_CAMPUS_LIFE_H

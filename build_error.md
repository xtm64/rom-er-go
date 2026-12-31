python3 tools/learnset_helpers/make_tutors.py tools/learnset_helpers/build/all_tutors.json
tools/preproc/preproc -s data/event_scripts.s charmap.txt | arm-none-eabi-cpp -iquote include -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DEMERALD -std=gnu17 -I include - | tools/preproc/preproc -ie data/event_scripts.s charmap.txt | arm-none-eabi-as -mcpu=arm7tdmi -march=armv4t -meabi=5 --defsym MODERN=1 --defsym EMERALD=1 -o build/emerald/data/event_scripts.o
data/maps/IkpeeValley_RangerLodge_ARHU/scripts.inc:209: error: no mapping exists for double quote before '"ranger\" '
asm/macros/event.inc: Assembler messages:
asm/macros/event.inc:322: Warning: explicit waitstate follows implicit waitstate, ignoring
data/maps/GenevieveMtn_ForestTrail_ARHU/scripts.inc:36:  Info: macro invoked from here
make: *** [Makefile:524: build/emerald/data/event_scripts.o] Error 1
make: *** Deleting file 'build/emerald/data/event_scripts.o'
EXIT=2